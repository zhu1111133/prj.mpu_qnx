/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Follows implementation found in linux/virtio_byteorder.h
 */
#ifndef _LINUX_RPMSG_BYTEORDER_H
#define _LINUX_RPMSG_BYTEORDER_H
#include <types.h>
//#include <uapi/linux/rpmsg_types.h>

typedef uint16_t __bitwise __rpmsg16;
typedef uint32_t __bitwise __rpmsg32;
typedef uint64_t __bitwise __rpmsg64;
typedef uint16_t __le16;
typedef uint16_t __be16;
typedef uint32_t __le32;
typedef uint32_t __be32;
typedef uint64_t __le64;
typedef uint64_t __be64;

#define bswap_16(x) ((u16)(      \
    (((u16)(x) & (u16)0x00FFU) << 8) |  \
    (((u16)(x) & (u16)0xFF00U) >> 8)))

#define bswap_32(x) ((u32)(              \
    (((u32)(x) & (u32)0x000000FFUL) << 24) |    \
    (((u32)(x) & (u32)0x0000FF00UL) <<  8) |    \
    (((u32)(x) & (u32)0x00FF0000UL) >>  8) |    \
    (((u32)(x) & (u32)0xFF000000UL) >> 24)))

#define bswap_64(x) ((u64)( \
	(u64)(((u64)(x) & (u64)0x00000000000000ffULL) << 56) | \
	(u64)(((u64)(x) & (u64)0x000000000000ff00ULL) << 40) | \
	(u64)(((u64)(x) & (u64)0x0000000000ff0000ULL) << 24) | \
	(u64)(((u64)(x) & (u64)0x00000000ff000000ULL) <<  8) | \
	(u64)(((u64)(x) & (u64)0x000000ff00000000ULL) >>  8) | \
	(u64)(((u64)(x) & (u64)0x0000ff0000000000ULL) >> 24) | \
	(u64)(((u64)(x) & (u64)0x00ff000000000000ULL) >> 40) | \
	(u64)(((u64)(x) & (u64)0xff00000000000000ULL) >> 56) ))

#define le16_to_cpu(val) (val)
#define le32_to_cpu(val) (val)
#define le64_to_cpu(val) (val)
#define be16_to_cpu(val) bswap_16(val)
#define be32_to_cpu(val) bswap_32(val)
#define be64_to_cpu(val) bswap_64(val)

#define cpu_to_le16(val) (val)
#define cpu_to_le32(val) (val)
#define cpu_to_le64(val) (val)
#define cpu_to_be16(val) bswap_16(val)
#if !defined cpu_to_be32
#define cpu_to_be32(val) bswap_32(val)
#endif
#define cpu_to_be64(val) bswap_64(val)

static inline bool rpmsg_is_little_endian(void)
{
	return true;
}

static inline u16 __rpmsg16_to_cpu(bool little_endian, __rpmsg16 val)
{
	if (little_endian)
		return le16_to_cpu((__le16)val);
	else
		return be16_to_cpu((__be16)val);
}

static inline __rpmsg16 __cpu_to_rpmsg16(bool little_endian, u16 val)
{
	if (little_endian)
		return (__rpmsg16)cpu_to_le16(val);
	else
		return (__rpmsg16)cpu_to_be16(val);
}

static inline u32 __rpmsg32_to_cpu(bool little_endian, __rpmsg32 val)
{
	if (little_endian)
		return le32_to_cpu((__le32)val);
	else
		return be32_to_cpu((__be32)val);
}

static inline __rpmsg32 __cpu_to_rpmsg32(bool little_endian, u32 val)
{
	if (little_endian)
		return (__rpmsg32)cpu_to_le32(val);
	else
		return (__rpmsg32)cpu_to_be32(val);
}

static inline u64 __rpmsg64_to_cpu(bool little_endian, __rpmsg64 val)
{
	if (little_endian)
		return le64_to_cpu((__le64)val);
	else
		return be64_to_cpu((__be64)val);
}

static inline __rpmsg64 __cpu_to_rpmsg64(bool little_endian, u64 val)
{
	if (little_endian)
		return (__rpmsg64)cpu_to_le64(val);
	else
		return (__rpmsg64)cpu_to_be64(val);
}

#endif /* _LINUX_RPMSG_BYTEORDER_H */
