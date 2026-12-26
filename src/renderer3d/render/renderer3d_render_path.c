#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#if defined(_WIN32) || defined(_MSC_VER)
#include <windows.h>
typedef HANDLE renderer3d_thread;
#define RENDER_PATH_HAS_THREADS 1
#else
typedef int renderer3d_thread;
#define RENDER_PATH_HAS_THREADS 0
#endif

#include <renderer3d/render/render.h>
#include <renderer3d/path/trace.h>
#include <renderer3d/random/random.h>
#include <renderer3d/sampling/antialiasing.h>
#include <renderer3d/image/image.h>

#include <camera3d/generate_rays.h>

#define RENDER_PATH_BLOCK_WIDTH 8U
#define RENDER_PATH_TASK_BLOCKS 16U
#define RENDER_PATH_MAX_WORKERS 64U

typedef struct {
    const scene *scene;
    const camera3d *camera;
    image *output;
    color background;
    uint32_t sample_count;
    uint32_t max_depth;
    size_t total_pixels;
    size_t block_count;
} render_path_job;

typedef struct {
    render_path_job *job;
    size_t worker_index;
    size_t worker_count;
} render_path_worker_args;

static uint32_t renderer3d_render_path_default_workers(void)
{
    uint32_t worker_count = 1U;

#if RENDER_PATH_HAS_THREADS
    SYSTEM_INFO system_info;
    GetSystemInfo(&system_info);
    if (system_info.dwNumberOfProcessors > 0U) {
        worker_count = (uint32_t)system_info.dwNumberOfProcessors;
    }
#endif

    if (worker_count > RENDER_PATH_MAX_WORKERS) {
        worker_count = RENDER_PATH_MAX_WORKERS;
    }

    return worker_count;
}

static void renderer3d_render_path_block(
    const render_path_job *job,
    size_t block_index
)
{
    const size_t first = block_index * RENDER_PATH_BLOCK_WIDTH;
    size_t count = job->total_pixels - first;

    if (count > RENDER_PATH_BLOCK_WIDTH) {
        count = RENDER_PATH_BLOCK_WIDTH;
    }

    uint32_t x[RENDER_PATH_BLOCK_WIDTH];
    uint32_t y[RENDER_PATH_BLOCK_WIDTH];
    uint32_t seeds[RENDER_PATH_BLOCK_WIDTH];

    for (size_t lane = 0U; lane < RENDER_PATH_BLOCK_WIDTH; lane++) {
        size_t pixel = first + lane;

        if (lane >= count) {
            pixel = first + count - 1U;
        }

        x[lane] = (uint32_t)(pixel % job->output->width);
        y[lane] = (uint32_t)(pixel / job->output->width);
        seeds[lane] = (uint32_t)pixel + 0x9E3779B9U;
    }

    renderer3d_rngx8 rng;
    renderer3d_rng_seed_x8(&rng, seeds);

    float accumulated_r[RENDER_PATH_BLOCK_WIDTH] = {0.0f};
    float accumulated_g[RENDER_PATH_BLOCK_WIDTH] = {0.0f};
    float accumulated_b[RENDER_PATH_BLOCK_WIDTH] = {0.0f};

    for (uint32_t sample = 0U; sample < job->sample_count; sample++) {
        uint32_t sample_indices[RENDER_PATH_BLOCK_WIDTH];
        uint32_t sample_counts[RENDER_PATH_BLOCK_WIDTH];

        for (size_t lane = 0U; lane < RENDER_PATH_BLOCK_WIDTH; lane++) {
            sample_indices[lane] = sample;
            sample_counts[lane] = job->sample_count;
        }

        vec3dx8 offsets;
        antialiasing_sample_x8(sample_indices, sample_counts, &offsets);

        float sample_x[RENDER_PATH_BLOCK_WIDTH];
        float sample_y[RENDER_PATH_BLOCK_WIDTH];

        for (size_t lane = 0U; lane < RENDER_PATH_BLOCK_WIDTH; lane++) {
            sample_x[lane] = (float)x[lane] + offsets.x[lane];
            sample_y[lane] = (float)y[lane] + offsets.y[lane];
        }

        ray3dx8 rays;
        camera3d_generate_rays_sample_x8(
            job->camera,
            sample_x,
            sample_y,
            job->output->width,
            job->output->height,
            &rays
        );

        pathx8 paths = {0};
        paths.rays = rays;

        for (size_t lane = 0U; lane < RENDER_PATH_BLOCK_WIDTH; lane++) {
            paths.throughput.r[lane] = 1.0f;
            paths.throughput.g[lane] = 1.0f;
            paths.throughput.b[lane] = 1.0f;
            paths.radiance.r[lane] = 0.0f;
            paths.radiance.g[lane] = 0.0f;
            paths.radiance.b[lane] = 0.0f;
            paths.active[lane] = 1U;
        }

        renderer3d_path_trace_x8(
            job->scene,
            &paths,
            &rng,
            job->background,
            job->max_depth
        );

        for (size_t lane = 0U; lane < RENDER_PATH_BLOCK_WIDTH; lane++) {
            accumulated_r[lane] += paths.radiance.r[lane];
            accumulated_g[lane] += paths.radiance.g[lane];
            accumulated_b[lane] += paths.radiance.b[lane];
        }
    }

    const float inverse_samples = 1.0f / (float)job->sample_count;

    for (size_t lane = 0U; lane < count; lane++) {
        color pixel_color = {
            .r = accumulated_r[lane] * inverse_samples,
            .g = accumulated_g[lane] * inverse_samples,
            .b = accumulated_b[lane] * inverse_samples
        };

        image_set_pixel(job->output, x[lane], y[lane], pixel_color);
    }
}

static void *renderer3d_render_path_worker(void *argument)
{
    render_path_worker_args *worker = argument;
    render_path_job *job = worker->job;
    const size_t stride =
        worker->worker_count * RENDER_PATH_TASK_BLOCKS;
    size_t first_block =
        worker->worker_index * RENDER_PATH_TASK_BLOCKS;

    while (first_block < job->block_count) {
        size_t end_block = first_block + RENDER_PATH_TASK_BLOCKS;
        if (end_block > job->block_count) {
            end_block = job->block_count;
        }

        for (size_t block = first_block; block < end_block; block++) {
            renderer3d_render_path_block(job, block);
        }

        if (job->block_count - first_block <= stride) {
            break;
        }
        first_block += stride;
    }

    return NULL;
}

#if defined(_WIN32) || defined(_MSC_VER)
static DWORD WINAPI renderer3d_render_path_worker_windows(LPVOID argument)
{
    (void)renderer3d_render_path_worker(argument);
    return 0U;
}

static int renderer3d_render_thread_start(
    renderer3d_thread *thread,
    render_path_worker_args *worker
)
{
    *thread = CreateThread(
        NULL,
        0U,
        renderer3d_render_path_worker_windows,
        worker,
        0U,
        NULL
    );
    return *thread != NULL;
}

static void renderer3d_render_thread_join(renderer3d_thread thread)
{
    (void)WaitForSingleObject(thread, INFINITE);
    (void)CloseHandle(thread);
}
#else
static int renderer3d_render_thread_start(
    renderer3d_thread *thread,
    render_path_worker_args *worker
)
{
    (void)thread;
    (void)worker;
    return 0;
}

static void renderer3d_render_thread_join(renderer3d_thread thread)
{
    (void)thread;
}
#endif

void renderer3d_render_path_threads(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    uint32_t sample_count,
    uint32_t max_depth,
    uint32_t worker_count
)
{
    if (
        scene == NULL ||
        camera == NULL ||
        output == NULL ||
        output->pixels == NULL ||
        output->width == 0U ||
        output->height == 0U ||
        sample_count == 0U
    ) {
        return;
    }

    const size_t width = (size_t)output->width;
    const size_t height = (size_t)output->height;
    if (width > SIZE_MAX / height) {
        return;
    }

    const size_t total_pixels = width * height;
    const size_t block_count =
        total_pixels / RENDER_PATH_BLOCK_WIDTH +
        ((total_pixels % RENDER_PATH_BLOCK_WIDTH) != 0U ? 1U : 0U);
    const size_t total_tasks =
        block_count / RENDER_PATH_TASK_BLOCKS +
        ((block_count % RENDER_PATH_TASK_BLOCKS) != 0U ? 1U : 0U);

    if (worker_count == 0U) {
        worker_count = renderer3d_render_path_default_workers();
    }
    if (worker_count > RENDER_PATH_MAX_WORKERS) {
        worker_count = RENDER_PATH_MAX_WORKERS;
    }
    if ((size_t)worker_count > total_tasks) {
        worker_count = (uint32_t)total_tasks;
    }

    render_path_job job = {
        .scene = scene,
        .camera = camera,
        .output = output,
        .background = background,
        .sample_count = sample_count,
        .max_depth = max_depth,
        .total_pixels = total_pixels,
        .block_count = block_count
    };

    if (worker_count <= 1U) {
        render_path_worker_args worker = {
            .job = &job,
            .worker_index = 0U,
            .worker_count = 1U
        };
        (void)renderer3d_render_path_worker(&worker);
        return;
    }

    const size_t thread_slots = (size_t)worker_count - 1U;
    renderer3d_thread *threads =
        malloc(thread_slots * sizeof(*threads));
    render_path_worker_args *workers =
        malloc((size_t)worker_count * sizeof(*workers));

    if (threads == NULL || workers == NULL) {
        free(threads);
        free(workers);
        render_path_worker_args worker = {
            .job = &job,
            .worker_index = 0U,
            .worker_count = 1U
        };
        (void)renderer3d_render_path_worker(&worker);
        return;
    }

    size_t created_threads = 0U;
    for (size_t i = 1U; i < (size_t)worker_count; i++) {
        workers[i] = (render_path_worker_args){
            .job = &job,
            .worker_index = i,
            .worker_count = (size_t)worker_count
        };

        if (renderer3d_render_thread_start(
                &threads[created_threads],
                &workers[i]
            )) {
            created_threads++;
        } else {
            /* If a worker cannot start, finish its partition here. */
            (void)renderer3d_render_path_worker(&workers[i]);
        }
    }

    /* The calling thread also renders its own partition. */
    workers[0] = (render_path_worker_args){
        .job = &job,
        .worker_index = 0U,
        .worker_count = (size_t)worker_count
    };
    (void)renderer3d_render_path_worker(&workers[0]);

    for (size_t i = 0U; i < created_threads; i++) {
        renderer3d_render_thread_join(threads[i]);
    }

    free(workers);
    free(threads);
}

void renderer3d_render_path(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    uint32_t sample_count,
    uint32_t max_depth
)
{
    renderer3d_render_path_threads(
        scene,
        camera,
        output,
        background,
        sample_count,
        max_depth,
        0U
    );
}
