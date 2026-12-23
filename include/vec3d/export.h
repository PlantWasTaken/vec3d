#ifdef _WIN32
    #if defined(VEC3D_STATIC)
        #define VEC3D_EXPORT
    #elif defined(VEC3D_BUILD)
        #define VEC3D_EXPORT __declspec(dllexport)
    #else
        #define VEC3D_EXPORT __declspec(dllimport)
    #endif
#else
    #define VEC3D_EXPORT
#endif