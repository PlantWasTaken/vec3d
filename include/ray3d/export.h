#ifndef RAY3D_EXPORT_H
#define RAY3D_EXPORT_H

#if defined(_WIN32) || defined(__CYGWIN__)

    #ifdef RAY_BUILD
        #define RAY3D_EXPORT __declspec(dllexport)
    #else
        #define RAY3D_EXPORT __declspec(dllimport)
    #endif

#else

    #if defined(RAY_BUILD)
        #define RAY3D_EXPORT __attribute__((visibility("default")))
    #else
        #define RAY3D_EXPORT
    #endif

#endif

#endif