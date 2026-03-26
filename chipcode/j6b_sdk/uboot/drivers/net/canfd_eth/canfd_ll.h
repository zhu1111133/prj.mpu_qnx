#ifndef __CANFD_LL_H__
#define __CANFD_LL_H__

#include <linux/types.h>
#undef pr_info
#define pr_info printf

#ifndef BIT
#define BIT(x) (1U << (x))
#endif

int canfd_ll_init(void);
int canfd_ll_send(u16 std_id, const u8 *payload, u32 len);
int canfd_ll_recv(u32 *id, u8 *data, u32 buf_sz, u32 *len_out);
void canfd_ll_dump_send_stats(void);
/* Shared debug helper (hexdump), enabled/disabled in implementation */
void canfd_eth_dump_hex(const char *tag, const u8 *buf, int len);

#endif /* __CANFD_LL_H__ */
