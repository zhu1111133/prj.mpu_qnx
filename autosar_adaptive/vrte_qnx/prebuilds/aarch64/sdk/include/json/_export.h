
#ifndef VRTE_JSON_EXPORT_H
#define VRTE_JSON_EXPORT_H

#ifdef VRTE_JSON_STATIC_DEFINE
#  define VRTE_JSON_EXPORT
#  define VRTE_JSON_NO_EXPORT
#else
#  ifndef VRTE_JSON_EXPORT
#    ifdef vrte_json_lib_EXPORTS
        /* We are building this library */
#      define VRTE_JSON_EXPORT __attribute__((visibility("default")))
#    else
        /* We are using this library */
#      define VRTE_JSON_EXPORT __attribute__((visibility("default")))
#    endif
#  endif

#  ifndef VRTE_JSON_NO_EXPORT
#    define VRTE_JSON_NO_EXPORT __attribute__((visibility("hidden")))
#  endif
#endif

#ifndef VRTE_JSON_DEPRECATED
#  define VRTE_JSON_DEPRECATED __attribute__ ((__deprecated__))
#endif

#ifndef VRTE_JSON_DEPRECATED_EXPORT
#  define VRTE_JSON_DEPRECATED_EXPORT VRTE_JSON_EXPORT VRTE_JSON_DEPRECATED
#endif

#ifndef VRTE_JSON_DEPRECATED_NO_EXPORT
#  define VRTE_JSON_DEPRECATED_NO_EXPORT VRTE_JSON_NO_EXPORT VRTE_JSON_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef VRTE_JSON_NO_DEPRECATED
#    define VRTE_JSON_NO_DEPRECATED
#  endif
#endif

#endif /* VRTE_JSON_EXPORT_H */
