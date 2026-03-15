
#include <common.h>
#include <dm.h>
#include <net.h>
#include <malloc.h>
#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <u-boot/crc.h>
#include <stdbool.h>
#include "canfd_ll.h"

#define CANFD_ETH_CANID_PC2BOARD   0x321   /* host -> board (full Ethernet) */
#define CANFD_ETH_CANID_BOARD2PC   0x322   /* board -> host (full Ethernet) */
/* Fastboot UDP "payload only" channel */
#define CANFD_FB_CANID_PC2BOARD    0x331   /* host -> board (fastboot payload) */
#define CANFD_FB_CANID_BOARD2PC    0x332   /* board -> host (fastboot payload) */
#define CANFD_MAX_PAYLOAD          64
/* Reliable fragmentation header: only the first fragment carries 12 bytes */
#define CANFD_FRAG_HDR_SIZE        12
#define CANFD_FRAG_HDR_VERSION     1
#define CANFD_FIRST_DATA_LEN       (CANFD_MAX_PAYLOAD - CANFD_FRAG_HDR_SIZE)
#define CANFD_FRAG_MAGIC           0xA5
#define CANFD_FLAG_FIRST           BIT(0)
#define CANFD_FLAG_LAST            BIT(1)

/*
 * First fragment header (big-endian):
 *  Byte0  : MAGIC
 *  Byte1  : flags (FIRST/LAST)
 *  Byte2-3: sess_id
 *  Byte4-5: total_len (bytes of full payload)
 *  Byte6  : total_frags (number of fragments)
 *  Byte7  : hdr_len (= CANFD_FRAG_HDR_SIZE)
 *  Byte8-11: crc32(0, full_payload, total_len)
 */
/* Fastboot UDP port, must match host-side gateway */
#define FASTBOOT_UDP_PORT          5554
/* Maximum fastboot UDP payload carried on the "payload-only" channel */
#define CANFD_FB_MAX_UDP_PAYLOAD   2048
/* Maximum Ethernet frame length (enough for MTU 1500 + headers) */
#define CANFD_ETH_MAX_FRAME        1600
/* Fastboot UDP internal header length (first 4 bytes) */
#define FASTBOOT_UDP_HEADER_LEN    4

/* Host/board MAC/IP addresses used by the host-side gateway */
static const u8 fb_host_mac[6]  = { 0x02, 0x00, 0x00, 0xCA, 0xFD, 0x02 };
static const u8 fb_host_ip[4]   = { 10, 106, 44, 145 }; /* 10.106.44.145 */
static const u8 fb_board_ip[4]  = { 10, 106, 44, 144 }; /* 10.106.44.144 */

struct canfd_eth_reasm {
	bool in_progress;
	u16  sess_id;
	u16  expected_len;
	u16  written;
	u8   total_frags;
	u8   received_frags;
	u32  expected_crc;
	u32  calc_crc;
	u8   buf[CANFD_ETH_MAX_FRAME];
};

struct canfd_fb_reasm {
	bool in_progress;
	u16  sess_id;
	u16  expected_len;
	u16  written;
	u8   total_frags;
	u8   received_frags;
	u32  expected_crc;
	u32  calc_crc;
};

struct canfd_eth_priv {
	struct udevice       *dev;
	bool                  started;
	bool                  can_inited;
	u16                   tx_sess_id;

	/* Full Ethernet frame reassembly (ARP / ping / others) */
	struct canfd_eth_reasm rx;

	/* Fastboot UDP "payload-only" channel reassembly */
	struct canfd_fb_reasm fb_rx;
	u8                    fb_payload_buf[CANFD_FB_MAX_UDP_PAYLOAD];
	u8                    fb_eth_buf[CANFD_ETH_MAX_FRAME];

	/* Board MAC address, from ethaddr / write_hwaddr() */
	u8                    board_mac[6];
};

static void canfd_eth_reasm_reset(struct canfd_eth_reasm *r)
{
	memset(r, 0, sizeof(*r));
}

static u8 canfd_eth_calc_total_frags(int len)
{
	if (len <= CANFD_FIRST_DATA_LEN)
		return 1;

	{
		int remaining  = len - CANFD_FIRST_DATA_LEN;
		int full_tail  = remaining / CANFD_MAX_PAYLOAD;
		int last_len   = remaining % CANFD_MAX_PAYLOAD;
		int extra_last = last_len ? 1 : 0;

		return 1 + full_tail + extra_last;
	}
}

static inline u32 canfd_crc32_calc(u32 crc, const u8 *buf, u32 len)
{
	return crc32(crc, buf, len);
}

/*
 * Fastboot UDP retransmission detection (host -> board):
 *  - Parse the first 4 bytes of fastboot UDP payload: id / flags / seq.
 *  - If (id, seq) is the same as the previous one, it is treated
 *    as a retransmission and an error is logged.
 */
static void canfd_fb_log_retx_from_host(const u8 *udp, int udp_len)
{
	static bool inited;
	static u8 last_id;
	static u16 last_seq;

	u8 id, flags;
	u16 seq;

	if (!udp || udp_len < FASTBOOT_UDP_HEADER_LEN)
		return;

	id    = udp[0];
	flags = udp[1];
	seq   = ((u16)udp[2] << 8) | udp[3];

	if (inited && seq == last_seq && id == last_id) {
		pr_err("canfd_eth: fastboot UDP RETX host->board seq=%u id=0x%02x flags=0x%02x\n",
		       seq, id, flags);
	} else {
		inited   = true;
		last_seq = seq;
		last_id  = id;
	}
}

/*
 * Fastboot UDP retransmission detection (board -> host):
 *  - Called before sending fastboot UDP payload out.
 */
static void canfd_fb_log_retx_from_board(const u8 *udp, int udp_len)
{
	static bool inited;
	static u8 last_id;
	static u16 last_seq;

	u8 id, flags;
	u16 seq;

	if (!udp || udp_len < FASTBOOT_UDP_HEADER_LEN)
		return;

	id    = udp[0];
	flags = udp[1];
	seq   = ((u16)udp[2] << 8) | udp[3];

	if (inited && seq == last_seq && id == last_id) {
		pr_err("canfd_eth: fastboot UDP RETX board->host seq=%u id=0x%02x flags=0x%02x\n",
		       seq, id, flags);
	} else {
		inited   = true;
		last_seq = seq;
		last_id  = id;
	}
}

/*
 * Process one CAN FD payload belonging to the Ethernet channel
 * (already filtered as PC -> board CANFD_ETH_CANID_PC2BOARD).
 *
 * Return values:
 *  >0      : complete Ethernet frame length, *packetp points to internal buffer
 *  -EAGAIN : not enough fragments yet, keep waiting
 *  other <0: protocol error / CRC mismatch
 */
static int canfd_eth_reasm_frame(struct canfd_eth_reasm *rx,
				 const u8 *frame, u32 len,
				 uchar **packetp)
{
	*packetp = NULL;

	if (!len)
		return -EAGAIN;

	/* No active session: expect first fragment with 12-byte header */
	if (!rx->in_progress) {
		u8 flags;
		u16 sess_id;
		u16 total_len;
		u8 total_frags;
		u8 hdr_len;
		u32 crc;
		u32 data_len;

		if (len < CANFD_FRAG_HDR_SIZE)
			return -EAGAIN;
		if (frame[0] != CANFD_FRAG_MAGIC)
			return -EAGAIN;

		flags       = frame[1];
		sess_id     = ((u16)frame[2] << 8) | frame[3];
		total_len   = ((u16)frame[4] << 8) | frame[5];
		total_frags = frame[6];
		hdr_len     = frame[7];
		crc         = ((u32)frame[8] << 24) |
			      ((u32)frame[9] << 16) |
			      ((u32)frame[10] << 8) |
			      (u32)frame[11];

		if (!(flags & CANFD_FLAG_FIRST))
			return -EAGAIN;

		if (!total_frags || !total_len ||
		    total_len > CANFD_ETH_MAX_FRAME) {
			pr_err("canfd_eth: invalid first hdr: len=%u frags=%u\n",
			       total_len, total_frags);
			return -EINVAL;
		}

		if (hdr_len != CANFD_FRAG_HDR_SIZE)
			pr_warn("canfd_eth: hdr_len=%u != %u (version mismatch?)\n",
				hdr_len, (unsigned)CANFD_FRAG_HDR_SIZE);

		pr_debug("canfd_eth: RX first frag: sess=%u total_len=%u total_frags=%u flags=0x%02x crc=0x%08x\n",
			 sess_id, total_len, total_frags, flags, crc);

		memset(rx, 0, sizeof(*rx));
		rx->in_progress    = true;
		rx->sess_id        = sess_id;
		rx->expected_len   = total_len;
		rx->total_frags    = total_frags;
		rx->received_frags = 1;
		rx->expected_crc   = crc;
		rx->calc_crc       = 0;

		data_len = len - CANFD_FRAG_HDR_SIZE;
		if (data_len > total_len)
			data_len = total_len;

		memcpy(rx->buf, frame + CANFD_FRAG_HDR_SIZE, data_len);
		rx->written = data_len;

		if (data_len)
			rx->calc_crc = canfd_crc32_calc(0, frame + CANFD_FRAG_HDR_SIZE, data_len);

		if ((flags & CANFD_FLAG_LAST) ||
		    rx->total_frags == 1 ||
		    rx->written >= rx->expected_len) {
			int out_len = rx->written;

			rx->in_progress = false;

			if (rx->calc_crc != rx->expected_crc) {
				pr_err("canfd_eth: CRC mismatch sess=%u calc=0x%08x expect=0x%08x, drop frame\n",
				       rx->sess_id, rx->calc_crc, rx->expected_crc);
				canfd_eth_reasm_reset(rx);
				return -EIO;
			}

			*packetp = rx->buf;
			return out_len;
		}

		return -EAGAIN;
	}

	/* Session is in progress: handle subsequent fragments (no header) */
	if (rx->received_frags >= rx->total_frags) {
		pr_err("canfd_eth: RX frag overflow, reset reasm\n");
		canfd_eth_reasm_reset(rx);
		return -EAGAIN;
	}

	{
		u32 remain = rx->expected_len - rx->written;
		u32 copy;

		if (!remain) {
			pr_err("canfd_eth: RX extra data after complete, reset\n");
			canfd_eth_reasm_reset(rx);
			return -EAGAIN;
		}

		copy = len;
		if (copy > remain)
			copy = remain;

		memcpy(rx->buf + rx->written, frame, copy);
		rx->written       += copy;
		rx->received_frags++;

		if (copy)
			rx->calc_crc = canfd_crc32_calc(rx->calc_crc, frame, copy);

		pr_debug("canfd_eth: RX tail frag: sess=%u frag=%u/%u written=%u/%u\n",
			 rx->sess_id, rx->received_frags, rx->total_frags,
			 rx->written, rx->expected_len);

		if (rx->received_frags >= rx->total_frags ||
		    rx->written >= rx->expected_len) {
			int out_len = rx->expected_len;

			rx->in_progress = false;

			if (rx->calc_crc != rx->expected_crc) {
				pr_err("canfd_eth: CRC mismatch sess=%u calc=0x%08x expect=0x%08x, drop frame\n",
				       rx->sess_id, rx->calc_crc, rx->expected_crc);
				canfd_eth_reasm_reset(rx);
				return -EIO;
			}

			*packetp = rx->buf;
			return out_len;
		}
	}

	return -EAGAIN;
}

/* ------------------------------------------------------------------------
 * Fastboot UDP "payload-only" reassembly (channel 0x331)
 * ------------------------------------------------------------------------ */

static void canfd_fb_reasm_reset(struct canfd_fb_reasm *r)
{
	memset(r, 0, sizeof(*r));
}

/*
 * fastboot UDP "payload-only" reassembly:
 *  - Input: single CAN FD payload fragment
 *  - Output: >0 means complete fastboot UDP payload length,
 *            -EAGAIN means more fragments are required.
 *  - out_buf: buffer that holds the reassembled UDP payload.
 */
static int canfd_fb_reasm_frame(struct canfd_fb_reasm *rx,
				const u8 *frame, u32 len,
				u8 *out_buf, int out_buf_sz)
{
	if (!len)
		return -EAGAIN;

	if (!rx->in_progress) {
		/* Expect first fragment with 12-byte header */
		u8 flags;
		u16 sess_id;
		u16 total_len;
		u8 total_frags;
		u8 hdr_len;
		u32 crc;
		u32 data_len;

		if (len < CANFD_FRAG_HDR_SIZE)
			return -EAGAIN;
		if (frame[0] != CANFD_FRAG_MAGIC)
			return -EAGAIN;

		flags       = frame[1];
		sess_id     = ((u16)frame[2] << 8) | frame[3];
		total_len   = ((u16)frame[4] << 8) | frame[5];
		total_frags = frame[6];
		hdr_len     = frame[7];
		crc         = ((u32)frame[8] << 24) |
			      ((u32)frame[9] << 16) |
			      ((u32)frame[10] << 8) |
			      (u32)frame[11];

		if (!(flags & CANFD_FLAG_FIRST))
			return -EAGAIN;

		if (!total_frags || !total_len ||
		    total_len > (u16)out_buf_sz) {
			pr_err("canfd_fb: invalid first hdr: len=%u frags=%u\n",
			       total_len, total_frags);
			return -EINVAL;
		}

		if (hdr_len != CANFD_FRAG_HDR_SIZE)
			pr_warn("canfd_fb: hdr_len=%u != %u (version mismatch?)\n",
				hdr_len, (unsigned)CANFD_FRAG_HDR_SIZE);

		pr_debug("canfd_fb: RX first frag: sess=%u total_len=%u total_frags=%u flags=0x%02x crc=0x%08x\n",
			 sess_id, total_len, total_frags, flags, crc);

		memset(rx, 0, sizeof(*rx));
		rx->in_progress    = true;
		rx->sess_id        = sess_id;
		rx->expected_len   = total_len;
		rx->total_frags    = total_frags;
		rx->received_frags = 1;
		rx->expected_crc   = crc;
		rx->calc_crc       = 0;

		data_len = len - CANFD_FRAG_HDR_SIZE;
		if (data_len > total_len)
			data_len = total_len;

		memcpy(out_buf, frame + CANFD_FRAG_HDR_SIZE, data_len);
		rx->written = data_len;

		if (data_len)
			rx->calc_crc = canfd_crc32_calc(0, frame + CANFD_FRAG_HDR_SIZE, data_len);

		if ((flags & CANFD_FLAG_LAST) ||
		    rx->total_frags == 1 ||
		    rx->written >= rx->expected_len) {
			int out_len = rx->written;

			rx->in_progress = false;

			if (rx->calc_crc != rx->expected_crc) {
				pr_err("canfd_fb: CRC mismatch sess=%u calc=0x%08x expect=0x%08x, drop payload\n",
				       rx->sess_id, rx->calc_crc, rx->expected_crc);
				canfd_fb_reasm_reset(rx);
				return -EIO;
			}

			return out_len;
		}

		return -EAGAIN;
	}

	/* Session is in progress: append subsequent fragments (no header) */
	if (rx->received_frags >= rx->total_frags) {
		pr_err("canfd_fb: RX frag overflow, reset\n");
		canfd_fb_reasm_reset(rx);
		return -EAGAIN;
	}

	{
		u32 remain = rx->expected_len - rx->written;
		u32 copy;

		if (!remain) {
			pr_err("canfd_fb: RX extra data after complete, reset\n");
			canfd_fb_reasm_reset(rx);
			return -EAGAIN;
		}

		copy = len;
		if (copy > remain)
			copy = remain;

		memcpy(out_buf + rx->written, frame, copy);
		rx->written       += copy;
		rx->received_frags++;

		if (copy)
			rx->calc_crc = canfd_crc32_calc(rx->calc_crc, frame, copy);

		pr_debug("canfd_fb: RX tail frag: sess=%u frag=%u/%u written=%u/%u\n",
			 rx->sess_id, rx->received_frags, rx->total_frags,
			 rx->written, rx->expected_len);

		if (rx->received_frags >= rx->total_frags ||
		    rx->written >= rx->expected_len) {
			int out_len = rx->expected_len;

			rx->in_progress = false;

			if (rx->calc_crc != rx->expected_crc) {
				pr_err("canfd_fb: CRC mismatch sess=%u calc=0x%08x expect=0x%08x, drop payload\n",
				       rx->sess_id, rx->calc_crc, rx->expected_crc);
				canfd_fb_reasm_reset(rx);
				return -EIO;
			}

			return out_len;
		}
	}

	return -EAGAIN;
}

/* ------------------------------------------------------------------------
 * IPv4 checksum + Ethernet/IP/UDP header forging for fastboot payload
 * ------------------------------------------------------------------------ */

static u16 canfd_ip_checksum(const u8 *buf, int len)
{
	u32 sum = 0;

	while (len > 1) {
		sum += ((u32)buf[0] << 8) | buf[1];
		buf += 2;
		len -= 2;
	}
	if (len)
		sum += ((u32)buf[0] << 8);

	while (sum >> 16)
		sum = (sum & 0xFFFF) + (sum >> 16);

	return (u16)(~sum);
}

/*
 * Build a synthetic Ethernet + IPv4 + UDP header for a fastboot UDP payload:
 *  - Ethernet: dst = board MAC, src = fb_host_mac, ethertype = 0x0800
 *  - IPv4: src = fb_host_ip, dst = fb_board_ip, protocol = UDP
 *  - UDP:  src/dst ports = FASTBOOT_UDP_PORT
 */
static int canfd_fb_build_eth_frame(struct canfd_eth_priv *priv,
				    const u8 *udp_payload, int udp_len,
				    u8 *eth_buf, int eth_buf_sz)
{
	int ip_header_len = 20;
	int udp_header_len = 8;
	int ip_total_len = ip_header_len + udp_header_len + udp_len;
	int eth_total_len = 14 + ip_total_len;
	u8 *p;
	u8 *ip;
	u8 *udp;
	u16 sum;
	u8 dst_mac[6];
	static const u8 fallback_board_mac[6] = {
		0x02, 0x00, 0x00, 0xCA, 0xFD, 0x01
	};

	if (eth_total_len > eth_buf_sz)
		return -EMSGSIZE;

	if (is_valid_ethaddr(priv->board_mac))
		memcpy(dst_mac, priv->board_mac, 6);
	else
		memcpy(dst_mac, fallback_board_mac, 6);

	p = eth_buf;

	/* Ethernet header */
	memcpy(p,      dst_mac,     6);
	memcpy(p + 6,  fb_host_mac, 6);
	p[12] = 0x08;
	p[13] = 0x00;

	/* IPv4 header */
	ip = p + 14;
	memset(ip, 0, ip_header_len);
	ip[0] = 0x45; /* Version 4, IHL=5 */
	ip[1] = 0;
	ip[2] = (ip_total_len >> 8) & 0xFF;
	ip[3] = ip_total_len & 0xFF;
	ip[4] = 0;
	ip[5] = 0;
	ip[6] = 0;
	ip[7] = 0;
	ip[8] = 64;   /* TTL */
	ip[9] = 17;   /* UDP */
	/* checksum is filled later */
	ip[10] = 0;
	ip[11] = 0;
	memcpy(ip + 12, fb_host_ip, 4);
	memcpy(ip + 16, fb_board_ip, 4);

	sum = canfd_ip_checksum(ip, ip_header_len);
	ip[10] = (sum >> 8) & 0xFF;
	ip[11] = sum & 0xFF;

	/* UDP header */
	udp = ip + ip_header_len;
	memset(udp, 0, udp_header_len);
	udp[0] = (FASTBOOT_UDP_PORT >> 8) & 0xFF;
	udp[1] = FASTBOOT_UDP_PORT & 0xFF;
	udp[2] = (FASTBOOT_UDP_PORT >> 8) & 0xFF;
	udp[3] = FASTBOOT_UDP_PORT & 0xFF;

	{
		u16 udp_total_len = udp_header_len + udp_len;
		udp[4] = (udp_total_len >> 8) & 0xFF;
		udp[5] = udp_total_len & 0xFF;
	}
	/* UDP checksum is set to 0 (optional) */
	udp[6] = 0;
	udp[7] = 0;

	/* UDP payload */
	memcpy(udp + udp_header_len, udp_payload, udp_len);

	canfd_eth_dump_hex("FB RX ETH", eth_buf, eth_total_len);

	return eth_total_len;
}

/*
 * Extract fastboot UDP payload from an Ethernet frame:
 *  - Require IPv4 + UDP
 *  - src or dst port must be FASTBOOT_UDP_PORT
 */
static bool canfd_eth_extract_fastboot_udp(const u8 *eth, int len,
					   const u8 **udp_payload,
					   int *udp_len)
{
	const u8 *ip;
	const u8 *udp;
	int ip_header_len;
	int udp_total_len;
	int udp_payload_len;
	int ip_offset = 14;
	int udp_offset;
	u16 ethertype;
	u16 src_port, dst_port;

	*udp_payload = NULL;
	*udp_len = 0;

	if (len < (14 + 20 + 8))
		return false;

	ethertype = ((u16)eth[12] << 8) | eth[13];
	if (ethertype != 0x0800)
		return false;

	ip = eth + ip_offset;
	if ((ip[0] >> 4) != 4)
		return false;

	ip_header_len = (ip[0] & 0x0F) * 4;
	if (ip_header_len < 20)
		return false;

	if (len < 14 + ip_header_len + 8)
		return false;

	if (ip[9] != 17)
		return false; /* not UDP */

	udp_offset = ip_offset + ip_header_len;
	udp = eth + udp_offset;

	src_port = ((u16)udp[0] << 8) | udp[1];
	dst_port = ((u16)udp[2] << 8) | udp[3];

	if (src_port != FASTBOOT_UDP_PORT && dst_port != FASTBOOT_UDP_PORT)
		return false;

	udp_total_len = ((u16)udp[4] << 8) | udp[5];
	if (udp_total_len < 8)
		return false;

	udp_payload_len = udp_total_len - 8;
	if (udp_offset + 8 + udp_payload_len > len) {
		/*
		 * Declared UDP length is larger than actual frame length,
		 * clamp payload length to what is available.
		 */
		udp_payload_len = len - (udp_offset + 8);
		if (udp_payload_len < 0)
			return false;
	}

	*udp_payload = udp + 8;
	*udp_len = udp_payload_len;

	canfd_eth_dump_hex("FB TX UDP", *udp_payload, *udp_len);
	return true;
}

/*
 * Send a fastboot UDP payload through the "payload-only" channel (0x332):
 *  - Fragmentation header format is identical to the Ethernet channel.
 *  - Only UDP payload is carried in CAN FD.
 *  - First fragment carries CRC32, subsequent fragments are pure data.
 */
static int canfd_fb_send_payload(struct canfd_eth_priv *priv,
				 const u8 *payload, int length)
{
	u8 first[CANFD_MAX_PAYLOAD];
	u8 tail[CANFD_MAX_PAYLOAD];
	u8 total_frags;
	u16 sess_id;
	int remaining;
	int offset;
	int copy;
	int ret;
	int frag_idx = 1;
	u32 crc;

	if (!payload || length <= 0)
		return -EINVAL;

	if (length > CANFD_FB_MAX_UDP_PAYLOAD) {
		pr_warn("canfd_fb: payload len %d > %d, truncate\n",
			length, CANFD_FB_MAX_UDP_PAYLOAD);
		length = CANFD_FB_MAX_UDP_PAYLOAD;
	}

	/* Fastboot UDP retransmission detection (board -> host) */
	canfd_fb_log_retx_from_board(payload, length);

	total_frags = canfd_eth_calc_total_frags(length);

	/* Generate a new non-zero session id */
	priv->tx_sess_id++;
	if (!priv->tx_sess_id)
		priv->tx_sess_id++;
	sess_id = priv->tx_sess_id;

	crc = canfd_crc32_calc(0, payload, length);

	memset(first, 0, sizeof(first));
	first[0] = CANFD_FRAG_MAGIC;
	first[1] = CANFD_FLAG_FIRST;
	if (total_frags == 1)
		first[1] |= CANFD_FLAG_LAST;
	first[2] = (sess_id >> 8) & 0xFF;
	first[3] = (sess_id & 0xFF);
	first[4] = (length >> 8) & 0xFF;
	first[5] = (length & 0xFF);
	first[6] = total_frags;
	first[7] = CANFD_FRAG_HDR_SIZE;
	first[8] = (u8)((crc >> 24) & 0xFF);
	first[9] = (u8)((crc >> 16) & 0xFF);
	first[10] = (u8)((crc >> 8) & 0xFF);
	first[11] = (u8)(crc & 0xFF);

	copy = (length < CANFD_FIRST_DATA_LEN) ? length : CANFD_FIRST_DATA_LEN;
	memcpy(first + CANFD_FRAG_HDR_SIZE, payload, copy);

	pr_debug("canfd_fb: TX first frag: sess=%u total_len=%d total_frags=%u copy=%d crc=0x%08x\n",
		 sess_id, length, total_frags, copy, crc);

	ret = canfd_ll_send(CANFD_FB_CANID_BOARD2PC, first,
			    CANFD_FRAG_HDR_SIZE + copy);
	if (ret) {
		pr_err("canfd_fb: TX first frag failed: %d\n", ret);
		return ret;
	}

	offset    = copy;
	remaining = length - copy;

	while (remaining > 0) {
		copy = (remaining > CANFD_MAX_PAYLOAD) ?
			CANFD_MAX_PAYLOAD : remaining;
		memcpy(tail, payload + offset, copy);

		pr_debug("canfd_fb: TX tail frag: sess=%u frag=%d/%u copy=%d remaining=%d\n",
			 sess_id, frag_idx + 1, total_frags,
			 copy, remaining - copy);

		ret = canfd_ll_send(CANFD_FB_CANID_BOARD2PC, tail, copy);
		if (ret) {
			pr_err("canfd_fb: TX tail frag failed: %d\n", ret);
			return ret;
		}

		offset    += copy;
		remaining -= copy;
		frag_idx++;
	}

	return 0;
}

/* ------------------------------------------------------------------------
 * U-Boot eth_ops implementation
 * ------------------------------------------------------------------------ */

static int canfd_eth_start(struct udevice *dev)
{
	struct canfd_eth_priv *priv = dev_get_priv(dev);
	int ret = 0;

	if (!priv->can_inited) {
		ret = canfd_ll_init();
		if (ret) {
			pr_err("canfd_eth: canfd_ll_init failed: %d\n", ret);
			return ret;
		}
		priv->can_inited = true;
	}

	canfd_eth_reasm_reset(&priv->rx);
	canfd_fb_reasm_reset(&priv->fb_rx);
	priv->tx_sess_id = 0;
	priv->started = true;

	pr_info("canfd_eth: start\n");
	return 0;
}

static void canfd_eth_stop(struct udevice *dev)
{
	struct canfd_eth_priv *priv = dev_get_priv(dev);

	priv->started = false;
	pr_info("canfd_eth: stop\n");
}

/*
 * packet: Ethernet frame start address
 * length: Ethernet frame length (including Ethernet header)
 *
 * TX path:
 *  - First try to detect fastboot UDP:
 *    * If it is fastboot UDP, only the UDP payload is sent via the
 *      fastboot "payload-only" channel (0x332).
 *    * Otherwise, the original full Ethernet fragmentation channel (0x322)
 *      is used.
 *
 * Fragmentation protocol:
 *  - First fragment carries a 12-byte header (including CRC32).
 *  - Subsequent fragments carry pure data, no additional header bytes.
 */
static int canfd_eth_send(struct udevice *dev, void *packet, int length)
{
	struct canfd_eth_priv *priv = dev_get_priv(dev);
	const u8 *data = packet;
	u8 first[CANFD_MAX_PAYLOAD];
	u8 tail[CANFD_MAX_PAYLOAD];
	u8 total_frags;
	u16 sess_id;
	int remaining;
	int offset;
	int copy;
	int ret;
	int frag_idx = 1;
	u32 crc;

	if (!priv->started)
		return -ENETDOWN;

	if (length <= 0)
		return -EINVAL;

	/* Try fastboot "payload-only" path first */
	{
		const u8 *udp_payload = NULL;
		int udp_len = 0;

		if (canfd_eth_extract_fastboot_udp(data, length,
						   &udp_payload, &udp_len) &&
		    udp_payload && udp_len > 0) {
			pr_debug("canfd_eth: fastboot UDP detected, len=%d\n",
				 udp_len);
			return canfd_fb_send_payload(priv, udp_payload, udp_len);
		}
	}

	/* Non-fastboot traffic: use the original full Ethernet channel */
	if (length > CANFD_ETH_MAX_FRAME) {
		pr_err("canfd_eth: send len %d > max %d, truncate\n",
		       length, CANFD_ETH_MAX_FRAME);
		length = CANFD_ETH_MAX_FRAME;
	}

	/* Debug dump of the outgoing Ethernet frame */
	canfd_eth_dump_hex("TX ETH", data, length);

	total_frags = canfd_eth_calc_total_frags(length);

	/* Generate a new non-zero session id */
	priv->tx_sess_id++;
	if (!priv->tx_sess_id)
		priv->tx_sess_id++;
	sess_id = priv->tx_sess_id;

	crc = canfd_crc32_calc(0, data, length);

	memset(first, 0, sizeof(first));
	first[0] = CANFD_FRAG_MAGIC;
	first[1] = CANFD_FLAG_FIRST;
	if (total_frags == 1)
		first[1] |= CANFD_FLAG_LAST;
	first[2] = (sess_id >> 8) & 0xFF;
	first[3] = (sess_id & 0xFF);
	first[4] = (length >> 8) & 0xFF;
	first[5] = (length & 0xFF);
	first[6] = total_frags;
	first[7] = CANFD_FRAG_HDR_SIZE;
	first[8] = (u8)((crc >> 24) & 0xFF);
	first[9] = (u8)((crc >> 16) & 0xFF);
	first[10] = (u8)((crc >> 8) & 0xFF);
	first[11] = (u8)(crc & 0xFF);

	/* Copy first CANFD_FIRST_DATA_LEN bytes into the first fragment */
	copy = (length < CANFD_FIRST_DATA_LEN) ? length : CANFD_FIRST_DATA_LEN;
	memcpy(first + CANFD_FRAG_HDR_SIZE, data, copy);

	pr_debug("canfd_eth: TX first frag: sess=%u total_len=%d total_frags=%u copy=%d crc=0x%08x\n",
		 sess_id, length, total_frags, copy, crc);

	ret = canfd_ll_send(CANFD_ETH_CANID_BOARD2PC, first,
			    CANFD_FRAG_HDR_SIZE + copy);
	if (ret) {
		pr_err("canfd_eth: TX first frag failed: %d\n", ret);
		return ret;
	}

	offset    = copy;
	remaining = length - copy;

	/* Tail fragments: pure data, no additional header bytes */
	while (remaining > 0) {
		copy = (remaining > CANFD_MAX_PAYLOAD) ?
			CANFD_MAX_PAYLOAD : remaining;
		memcpy(tail, data + offset, copy);

		pr_debug("canfd_eth: TX tail frag: sess=%u frag=%d/%u copy=%d remaining=%d\n",
			 sess_id, frag_idx + 1, total_frags,
			 copy, remaining - copy);

		ret = canfd_ll_send(CANFD_ETH_CANID_BOARD2PC, tail, copy);
		if (ret) {
			pr_err("canfd_eth: TX tail frag failed: %d\n", ret);
			return ret;
		}

		offset    += copy;
		remaining -= copy;
		frag_idx++;
	}

	return 0;
}

static int canfd_eth_recv(struct udevice *dev, int flags, uchar **packetp)
{
	struct canfd_eth_priv *priv = dev_get_priv(dev);
	u32 can_id;
	u8 buf[CANFD_MAX_PAYLOAD];
	u32 len_out = 0;
	int ret;
	int out_len;

	*packetp = NULL;

	if (!priv->started)
		return -ENETDOWN;

	/*
	 * canfd_ll_recv():
	 *  - returns 0 if a frame was received
	 *  - returns -ETIMEDOUT if no frame is currently available
	 * Here we map -ETIMEDOUT to -EAGAIN for the U-Boot net stack.
	 */
	ret = canfd_ll_recv(&can_id, buf, sizeof(buf), &len_out);
	if (ret)
		return -EAGAIN;

	if (!len_out)
		return -EAGAIN;

	/*
	 * Fastboot "payload-only" channel:
	 *  - Reassemble the UDP payload.
	 *  - Build a synthetic Ethernet + IPv4 + UDP frame.
	 *  - Feed that frame into the U-Boot net stack.
	 */
	if (can_id == CANFD_FB_CANID_PC2BOARD) {
		int fb_len;
		int eth_len;

		pr_debug("canfd_eth: RX FB can_id=0x%x len=%u\n",
			 can_id, len_out);

		fb_len = canfd_fb_reasm_frame(&priv->fb_rx,
					      buf, len_out,
					      priv->fb_payload_buf,
					      sizeof(priv->fb_payload_buf));
		if (fb_len < 0)
			return -EAGAIN;

		if (fb_len == 0)
			return -EAGAIN;

		/* Fastboot UDP retransmission detection (host -> board) */
		canfd_fb_log_retx_from_host(priv->fb_payload_buf, fb_len);

		eth_len = canfd_fb_build_eth_frame(priv,
						   priv->fb_payload_buf, fb_len,
						   priv->fb_eth_buf,
						   sizeof(priv->fb_eth_buf));
		if (eth_len < 0)
			return -EAGAIN;

		*packetp = priv->fb_eth_buf;

		canfd_eth_dump_hex("RX FB ETH", *packetp, eth_len);

		if (eth_len >= 14) {
			const u8 *eth = *packetp;

			pr_debug("canfd_eth: RX FB ETH len=%d dst=%pM src=%pM type=0x%02x%02x\n",
				 eth_len, eth, eth + 6, eth[12], eth[13]);
		}

		return eth_len;
	}

	/*
	 * Full Ethernet fragmentation channel:
	 *  - Continues to carry ARP / ping / other normal Ethernet frames.
	 */
	if (can_id != CANFD_ETH_CANID_PC2BOARD) {
		/* Frames for other applications are ignored here */
		return -EAGAIN;
	}

	pr_debug("canfd_eth: RX can_id=0x%x len=%u\n", can_id, len_out);

	out_len = canfd_eth_reasm_frame(&priv->rx, buf, len_out, packetp);
	if (out_len < 0)
		return -EAGAIN;

	if (!*packetp)
		return -EAGAIN;

	/* Debug dump of the reassembled Ethernet frame */
	canfd_eth_dump_hex("RX ETH", *packetp, out_len);

	/* Simple Ethernet header print for quick inspection */
	if (out_len >= 14) {
		const u8 *eth = *packetp;

		pr_debug("canfd_eth: RX ETH len=%d dst=%pM src=%pM type=0x%02x%02x\n",
			 out_len, eth, eth + 6, eth[12], eth[13]);
	}

	return out_len;
}

static int canfd_eth_free_pkt(struct udevice *dev, uchar *packet, int length)
{
	/* RX uses internal buffers, nothing to free */
	return 0;
}

/*
 * MAC address handling:
 *  - Use a fixed default MAC (02:00:00:CA:FD:01) if ethaddr is invalid.
 *  - If ethaddr is set via environment, U-Boot core will fill plat->enetaddr.
 */
static int canfd_eth_write_hwaddr(struct udevice *dev)
{
	struct eth_pdata *plat = dev_get_plat(dev);
	struct canfd_eth_priv *priv = dev_get_priv(dev);
	u8 default_mac[6] = { 0x02, 0x00, 0x00, 0xCA, 0xFD, 0x01 };

	if (!is_valid_ethaddr(plat->enetaddr))
		memcpy(plat->enetaddr, default_mac, 6);

	memcpy(priv->board_mac, plat->enetaddr, 6);

	pr_info("canfd_eth: MAC %pM\n", plat->enetaddr);
	return 0;
}

static int canfd_eth_probe(struct udevice *dev)
{
	struct canfd_eth_priv *priv = dev_get_priv(dev);

	priv->dev        = dev;
	priv->started    = false;
	priv->can_inited = false;
	memset(priv->board_mac, 0, sizeof(priv->board_mac));
	canfd_eth_reasm_reset(&priv->rx);
	canfd_fb_reasm_reset(&priv->fb_rx);

	pr_info("canfd_eth: probe done\n");
	return 0;
}

/* ------------------------------------------------------------------------
 * DM registration
 * ------------------------------------------------------------------------ */

static const struct eth_ops canfd_eth_ops = {
	.start        = canfd_eth_start,
	.stop         = canfd_eth_stop,
	.send         = canfd_eth_send,
	.recv         = canfd_eth_recv,
	.free_pkt     = canfd_eth_free_pkt,
	.write_hwaddr = canfd_eth_write_hwaddr,
};

static const struct udevice_id canfd_eth_ids[] = {
	{ .compatible = "hobot,canfd-eth" },
	{ }
};

U_BOOT_DRIVER(canfd_eth) = {
	.name       = "canfd_eth",
	.id         = UCLASS_ETH,
	.of_match   = canfd_eth_ids,
	.probe      = canfd_eth_probe,
	.ops        = &canfd_eth_ops,
	.priv_auto  = sizeof(struct canfd_eth_priv),
	.plat_auto  = sizeof(struct eth_pdata),
};

    