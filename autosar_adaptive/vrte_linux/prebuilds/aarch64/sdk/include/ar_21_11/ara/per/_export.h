
#ifndef ARA_PER_EXPORT_H
#define ARA_PER_EXPORT_H

#ifdef ARA_PER_STATIC_DEFINE
#  define ARA_PER_EXPORT
#  define ARA_PER_NO_EXPORT
#else
#  ifndef ARA_PER_EXPORT
#    ifdef ara_per_lib_EXPORTS
        /* We are building this library */
#      define ARA_PER_EXPORT __attribute__((visibility("default")))
#    else
        /* We are using this library */
#      define ARA_PER_EXPORT __attribute__((visibility("default")))
#    endif
#  endif

#  ifndef ARA_PER_NO_EXPORT
#    define ARA_PER_NO_EXPORT __attribute__((visibility("hidden")))
#  endif
#endif

#ifndef ARA_PER_DEPRECATED
#  define ARA_PER_DEPRECATED __attribute__ ((__deprecated__))
#endif

#ifndef ARA_PER_DEPRECATED_EXPORT
#  define ARA_PER_DEPRECATED_EXPORT ARA_PER_EXPORT ARA_PER_DEPRECATED
#endif

#ifndef ARA_PER_DEPRECATED_NO_EXPORT
#  define ARA_PER_DEPRECATED_NO_EXPORT ARA_PER_NO_EXPORT ARA_PER_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef ARA_PER_NO_DEPRECATED
#    define ARA_PER_NO_DEPRECATED
#  endif
#endif

#endif /* ARA_PER_EXPORT_H */
