
#ifndef VRTE_FLATCFG_EXPORT_H
#define VRTE_FLATCFG_EXPORT_H

#ifdef VRTE_FLATCFG_STATIC_DEFINE
#  define VRTE_FLATCFG_EXPORT
#  define VRTE_FLATCFG_NO_EXPORT
#else
#  ifndef VRTE_FLATCFG_EXPORT
#    ifdef vrte_flatcfg_lib_EXPORTS
        /* We are building this library */
#      define VRTE_FLATCFG_EXPORT __attribute__((visibility("default")))
#    else
        /* We are using this library */
#      define VRTE_FLATCFG_EXPORT __attribute__((visibility("default")))
#    endif
#  endif

#  ifndef VRTE_FLATCFG_NO_EXPORT
#    define VRTE_FLATCFG_NO_EXPORT __attribute__((visibility("hidden")))
#  endif
#endif

#ifndef VRTE_FLATCFG_DEPRECATED
#  define VRTE_FLATCFG_DEPRECATED __attribute__ ((__deprecated__))
#endif

#ifndef VRTE_FLATCFG_DEPRECATED_EXPORT
#  define VRTE_FLATCFG_DEPRECATED_EXPORT VRTE_FLATCFG_EXPORT VRTE_FLATCFG_DEPRECATED
#endif

#ifndef VRTE_FLATCFG_DEPRECATED_NO_EXPORT
#  define VRTE_FLATCFG_DEPRECATED_NO_EXPORT VRTE_FLATCFG_NO_EXPORT VRTE_FLATCFG_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef VRTE_FLATCFG_NO_DEPRECATED
#    define VRTE_FLATCFG_NO_DEPRECATED
#  endif
#endif

#endif /* VRTE_FLATCFG_EXPORT_H */
