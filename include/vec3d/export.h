#ifndef VEC3D_EXPORT_H
#define VEC3D_EXPORT_H

#if defined(_WIN32) || defined(__CYGWIN__)

    #ifdef VEC3D_BUILD
        #define VEC3D_EXPORT __declspec(dllexport)
    #else
        #define VEC3D_EXPORT __declspec(dllimport)
    #endif

#else

    #if defined(VEC3D_BUILD)
        #define VEC3D_EXPORT __attribute__((visibility("default")))
    #else
        #define VEC3D_EXPORT
    #endif

#endif

#endif