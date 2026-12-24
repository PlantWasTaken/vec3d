#ifndef RAY_EXPORT_H
#define RAY_EXPORT_H

#if defined(_WIN32) || defined(__CYGWIN__)

    #ifdef RAY_BUILD
        #define RAY_EXPORT __declspec(dllexport)
    #else
        #define RAY_EXPORT __declspec(dllimport)
    #endif

#else

    #if defined(RAY_BUILD)
        #define RAY_EXPORT __attribute__((visibility("default")))
    #else
        #define RAY_EXPORT
    #endif

#endif

#endif