#ifndef BYTE_ORDER_H
#define BYTE_ORDER_H

/*****************************************************************************/
/* Macroes                                                                   */
/*****************************************************************************/

/*
 * Casts are necessary for constants, because we never know how for sure
 * how U/UL/ULL map to u16, u32. At least not in a portable way.
 */
 /* Macros to swap byte order */
#define constant_swab16(x) ((u16)(      \
    (((u16)(x) & (u16)0x00FFU) << 8) |  \
    (((u16)(x) & (u16)0xFF00U) >> 8)))

#define constant_swab32(x) ((u32)(              \
    (((u32)(x) & (u32)0x000000FFUL) << 24) |    \
    (((u32)(x) & (u32)0x0000FF00UL) <<  8) |    \
    (((u32)(x) & (u32)0x00FF0000UL) >>  8) |    \
    (((u32)(x) & (u32)0xFF000000UL) >> 24)))

#define constant_swahw32(x) ((u32)(             \
    (((u32)(x) & (u32)0x0000FFFFUL) << 16) |    \
    (((u32)(x) & (u32)0xFFFF0000UL) >> 16)))

#define constant_swahb32(x) ((u32)(             \
    (((u32)(x) & (u32)0x00FF00FFUL) << 8) |     \
    (((u32)(x) & (u32)0xFF00FF00UL) >> 8)))

#define constant_swab64(x) \
    ((u64)( \
        (u64)(((u64)(x) & (u64)0x00000000000000ffULL) << 56) | \
        (u64)(((u64)(x) & (u64)0x000000000000ff00ULL) << 40) | \
        (u64)(((u64)(x) & (u64)0x0000000000ff0000ULL) << 24) | \
        (u64)(((u64)(x) & (u64)0x00000000ff000000ULL) <<  8) | \
            (u64)(((u64)(x) & (u64)0x000000ff00000000ULL) >>  8) | \
        (u64)(((u64)(x) & (u64)0x0000ff0000000000ULL) >> 24) | \
        (u64)(((u64)(x) & (u64)0x00ff000000000000ULL) >> 40) | \
        (u64)(((u64)(x) & (u64)0xff00000000000000ULL) >> 56) ))
        
/* Macros to Get/Set possibly-unaligned little/big-endian integral values.   */
#define GET_LE_16BITS(p) \
    ((u16)((u16)(*((const u8 *)(p) + 1)) << 8 | \
             (u16)(*((const u8 *)(p) + 0))))

#define GET_LE_32BITS(p) \
    ((u32)((u32)(*((const u8 *)(p) + 3)) << 24 | \
             (u32)(*((const u8 *)(p) + 2)) << 16 | \
             (u32)(*((const u8 *)(p) + 1)) << 8  | \
             (u32)(*((const u8 *)(p) + 0))))

#define GET_LE_24BITS(p) \
    ((u32)((u32)(*((const u8 *)(p) + 2)) << 16 | \
             (u32)(*((const u8 *)(p) + 1)) << 8  | \
             (u32)(*((const u8 *)(p) + 0))))

#define GET_BE_16BITS(p) \
    ((u16)((u16)(*((const u8 *)(p) + 0)) << 8 | \
             (u16)(*((const u8 *)(p) + 1))))

#define GET_BE_32BITS(p) \
    ((u32)((u32)(*((const u8 *)(p) + 0)) << 24 | \
             (u32)(*((const u8 *)(p) + 1)) << 16 | \
             (u32)(*((const u8 *)(p) + 2)) << 8  | \
             (u32)(*((const u8 *)(p) + 3))))

#define GET_BE_24BITS(p) \
    ((u32)((u32)(*((const u8 *)(p) + 0)) << 16 | \
             (u32)(*((const u8 *)(p) + 1)) << 8  | \
             (u32)(*((const u8 *)(p) + 2))))

#define PUT_BE_16BITS(p, v) \
    do { \
        (p)[0] = (u8)((((u16)(v)) >> 8) & 0xFF);\
        (p)[1] = (u8)((((u16)(v)) >> 0) & 0xFF);\
    } while (0)

#define PUT_BE_24BITS(p, v) \
    do { \
        (p)[0] = (u8)((((u32)(v)) >> 16) & 0xFF);\
        (p)[1] = (u8)((((u32)(v)) >> 8) & 0xFF);\
        (p)[2] = (u8)((((u32)(v)) >> 0) & 0xFF);\
    } while (0)

#define PUT_BE_32BITS(p, v) \
    do { \
        (p)[0] = (u8)((((u32)(v)) >> 24) & 0xFF);\
        (p)[1] = (u8)((((u32)(v)) >> 16) & 0xFF);\
        (p)[2] = (u8)((((u32)(v)) >> 8) & 0xFF);\
        (p)[3] = (u8)((((u32)(v)) >> 0) & 0xFF);\
    } while (0)

#define PUT_LE_16BITS(p, v) \
    do { \
        (p)[0] = (u8)((((u16)(v)) >> 0) & 0xFF);\
        (p)[1] = (u8)((((u16)(v)) >> 8) & 0xFF);\
    } while (0)

#define PUT_LE_24BITS(p, v) \
    do { \
        (p)[0] = (u8)((((u32)(v)) >> 0) & 0xFF);\
        (p)[1] = (u8)((((u32)(v)) >> 8) & 0xFF);\
        (p)[2] = (u8)((((u32)(v)) >> 16) & 0xFF);\
    } while (0)

#define PUT_LE_32BITS(p, v) \
    do { \
        (p)[0] = (u8)((((u32)(v)) >> 0) & 0xFF);\
        (p)[1] = (u8)((((u32)(v)) >> 8) & 0xFF);\
        (p)[2] = (u8)((((u32)(v)) >> 16) & 0xFF);\
        (p)[3] = (u8)((((u32)(v)) >> 24) & 0xFF);\
    } while (0)

/*****************************************************************************/
/* Inline Functions                                                          */
/*****************************************************************************/

#ifdef CONFIG_LITTLE_ENDIAN
#define cpu_to_be64(val)                constant_swab64(val)
#define cpu_to_be32(val)                constant_swab32(val)
#define cpu_to_be16(val)                constant_swab16(val)
#define be32_to_cpu(val)                constant_swab32(val)
#define be16_to_cpu(val)                constant_swab16(val)

#define cpu_to_le64(val)                (val)
#define cpu_to_le32(val)                (val)
#define cpu_to_le16(val)                (val)
#define le32_to_cpu(val)                (val)
#define le16_to_cpu(val)                (val)

#else /* CONFIG_LITTLE_ENDIAN */
#define cpu_to_be64(val)                (val)
#define cpu_to_be32(val)                (val)
#define cpu_to_be16(val)                (val)
#define be32_to_cpu(val)                (val)
#define be16_to_cpu(val)                (val)

#define cpu_to_le64(val)                constant_swab64(val)
#define cpu_to_le32(val)                constant_swab32(val)
#define cpu_to_le16(val)                constant_swab16(val)
#define le32_to_cpu(val)                constant_swab32(val)
#define le16_to_cpu(val)                constant_swab16(val)
#endif /* CONFIG_LITTLE_ENDIAN */
#endif /* BYTE_ORDER_H */

