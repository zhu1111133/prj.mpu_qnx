#ifndef _HB_HEXDUMP_H
#define _HB_HEXDUMP_H

const char hex_asc[] = "0123456789abcdef";

#define hex_asc_lo(x)	hex_asc[((x) & 0x0f)]
#define hex_asc_hi(x)	hex_asc[((x) & 0xf0) >> 4]


static inline char *hex_byte_pack(char *buf, char byte)
{
	*buf++ = hex_asc_hi(byte);
	*buf++ = hex_asc_lo(byte);
	return buf;
}

#endif /*_HB_HEXDUMP_H*/
