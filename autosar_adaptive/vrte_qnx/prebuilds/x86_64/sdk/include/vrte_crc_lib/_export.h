
#ifndef VRTE_CRC_EXPORT_H
#define VRTE_CRC_EXPORT_H

#ifdef VRTE_CRC_STATIC_DEFINE
#  define VRTE_CRC_EXPORT
#  define VRTE_CRC_NO_EXPORT
#else
#  ifndef VRTE_CRC_EXPORT
#    ifdef vrte_crc_lib_EXPORTS
        /* We are building this library */
#      define VRTE_CRC_EXPORT __attribute__((visibility("default")))
#    else
        /* We are using this library */
#      define VRTE_CRC_EXPORT __attribute__((visibility("default")))
#    endif
#  endif

#  ifndef VRTE_CRC_NO_EXPORT
#    define VRTE_CRC_NO_EXPORT __attribute__((visibility("hidden")))
#  endif
#endif

#ifndef VRTE_CRC_DEPRECATED
#  define VRTE_CRC_DEPRECATED __attribute__ ((__deprecated__))
#endif

#ifndef VRTE_CRC_DEPRECATED_EXPORT
#  define VRTE_CRC_DEPRECATED_EXPORT VRTE_CRC_EXPORT VRTE_CRC_DEPRECATED
#endif

#ifndef VRTE_CRC_DEPRECATED_NO_EXPORT
#  define VRTE_CRC_DEPRECATED_NO_EXPORT VRTE_CRC_NO_EXPORT VRTE_CRC_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef VRTE_CRC_NO_DEPRECATED
#    define VRTE_CRC_NO_DEPRECATED
#  endif
#endif

#endif /* VRTE_CRC_EXPORT_H */
