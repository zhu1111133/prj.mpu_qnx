/*
 * Copyright (c) 2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */

#ifndef PTP_MOD_H
#define PTP_MOD_H

#include <io-sock/ptp.h>

/* forward decl. for ptp_if.h */
struct ptp_uhdr;

#include "ptp_if.h"

/**
 * @defgroup mtag_macros PTP MTAG macros
 *
 * @brief For use with @c ptp_tstmp_locate()
 * @{
 */
#define MTAG_PTP		1710436530
#define MTAG_PTP_TX_TSTMP	0
#define MTAG_PTP_RX_TSTMP	1
#define MTAG_PTP_TYPE_MIN	MTAG_PTP_TX_TSTMP
#define MTAG_PTP_TYPE_MAX	MTAG_PTP_RX_TSTMP

/** @internal m_tag_alloc allocates space for m_tag and the passed size */
#define MTAG_PTP_SIZE	(sizeof(struct ptp_tstmp_tag) - sizeof(struct m_tag))
/** #} */

/**
 * @brief Comparison macro to check if we need to init a TX timestamp
 */
#define PTP_TX_TIMESTAMP(_m)	(((_m)->m_flags & M_TSTMP))

/**
 * @defgroup uhdr_comparisons @c ptp_uhdr Comparison Macros
 *
 * A set of macros to compare two @c ptp_uhdr structs
 * @{
 */
#define PTP_UHDR_CMP(_cmp)		{if (!(_cmp)) { return (false); }}
#define PTP_UHDR_CMP_EQ(_member, _u1, _u0)	\
    (PTP_UHDR_CMP((_u1)->_member == (_u0)->_member))

#define PTP_UHDR_PORTNO(_u1, _u0)	\
    PTP_UHDR_CMP_EQ(sourcePortId.portNumber, _u1, _u0)
#define PTP_UHDR_SEQID(_u1, _u0)	\
    PTP_UHDR_CMP_EQ(sequenceId, _u1, _u0)
#define PTP_UHDR_MSGTYPE(_u1, _u0)	\
    PTP_UHDR_CMP_EQ(messageType, _u1, _u0)
#define PTP_UHDR_DOMAIN(_u1, _u0)	\
    PTP_UHDR_CMP_EQ(domain, _u1, _u0)
#define PTP_UHDR_CLOCKID(_u1, _u0)	\
    (PTP_UHDR_CMP(memcmp(&(_u1)->sourcePortId.clockIdentity,\
        &(_u0)->sourcePortId.clockIdentity, PTP_CLOCKID_LEN) == 0))
/** @} */

/** @internal forward decl. for ptp_*() calls */
struct ptp_ctx;
struct mbuf;
struct ifdrv;
struct inpcb;
struct bpf_d;

/**
 * @brief Identifying fields from @c ptp_hdr
 *
 * @details Derived from struct ptp_hdr in ptp.h. These are the fields used to
 * uniquely identify a ptp packet. Requires no padding for quick comparison.
 */
struct ptp_uhdr {
	struct PortIdentity sourcePortId;
	uint16_t sequenceId;
	uint8_t  messageType;
	uint8_t  domain;
};

/* Control functions */

/**
 * @brief Attach dev to use @c PTP_* fns and allocate the context struct.
 *
 * @details Stores a pointer to @c dev and allocates the ptp context. We also
 * setup the taskqueue, mutexes, and call @c PTP_WRITE_TIME().
 *
 * @param[in]  dev  A driver's @c device_t struct given on @c device_attach().
 * @param[out] ctx  Pointer to return a pointer to the @c ctx.
 * @param[in]  name Descriptive string of the device.
 * @param[in]  max  The max number of seconds the clock can hold before wrapping.
 *
 * @return EOK on success, !EOK otherwise.
 * @retval ENOMEM Unable to allocate memory for the @c ctx.
 */
int ptp_attach(device_t dev, struct ptp_ctx **ctx, const char *name, uint64_t max);

/**
 * @brief Detach and disable the device's ptp context.
 *
 * @details Drain all queues, free mutexes, and free the @c ctx. You cannot use
 * the @c ctx pointer after this.
 *
 * @param[in] ctx A pointer to the ptp @c ctx. Cannot be NULL.
 */
void ptp_detach(struct ptp_ctx *ctx);

/**
 * @brief Process @c SIOC[S/G]DRVSPEC @c ioctl()s to service @c PTP_* commands.
 *
 * @details Handles the copyin/out from the @c ifdrv command. Calls to
 * @c PTP_READ_TIME() and @c PTP_WRITE_TIME() are locked with a mutex while
 * @c PTP_WRITE_COMP() and @c PTP_READ_COMP() are not.
 *
 * @param[in]     ctx The driver's ptp @c ctx.
 * @param[in,out] ifd @c SIOC[S/G]DRVSPEC ifdrv command struct.
 *
 * @return EOK on success, !EOK otherwise.
 * @retval EINVAL @c PTP_SET_TIME nsec >= 1E9 or sec < 0.
 * @retval EOPNOTSUPP Unknown command received.
 */
int ptp_ioctl(struct ptp_ctx *ctx, struct ifdrv *ifd);


/* Layer independent operations */

/**
 * @brief Read the current @c REALTIME
 *
 * @details Use to get the @c REALTIME as calculated from the driver and
 * the upper seconds bits stored in the module. Will call @c PTP_READ_TIME().
 *
 * @param[in]  ctx      The driver's ptp @c ctx.
 * @param[out] ptp_time The current time in the ptp module.
 *
 * @return EOK on success, !EOK otherwise. Return error is based on
 * @c PTP_READ_TIME().
 */
int ptp_read_time(struct ptp_ctx *ctx, struct ptp_time *ptp_time);

/**
 * @brief Calculate @c REALTIME from the ptp timecounter and the driver time
 *
 * @details Gets the current @c REALTIME from the provided driver time. Does
 * not call @c PTP_READ_TIME().
 *
 * @param[in]     ctx      The driver's ptp @c ctx.
 * @param[in,out] ptp_time Driver's time on input and PTP time on output.
 */
void ptp_counter_to_realtime(struct ptp_ctx *ctx, struct ptp_time *ptp_time);

/**
 * @brief Return a packet's TX timestamp
 *
 * @details Used to return a TX timestamp to the requestor through its
 * associated mbuf, containing the packet that was timestamped. This mbuf @b MUST
 * be the packet header, and contain @c MTAG_PTP_TX_TSTMP in its tags.
 *
 * @param[in] ctx      The driver's ptp @c ctx.
 * @param[in] m        The mbuf containing the packet.
 * @param[in] ptp_time The timestamp returned by the driver.
 *
 * @return EOK on success, !EOK otherwise.
 */
int ptp_txfinish(struct ptp_ctx *ctx, struct mbuf *m, struct ptp_time *ptp_time);

/**
 * @brief Return a packet's RX timestamp
 *
 * @details Used to return an RX timestamp to the stack. It will add the
 * timestamp to the mbuf's @c rcv_tstmp field, and add a @c MTAG_PTP_RX_TSTMP
 * to the packet's tags.
 *
 * @param[in] ctx      The driver's ptp @c ctx.
 * @param[in] m        The mbuf containing the packet.
 * @param[in] ptp_time The timestamp returned by the driver.
 *
 * @return EOK on success, !EOK otherwise.
 * @retval ENOMEM Unable to allocate memory for the @c MTAG_PTP_RX_TSTMP tag.
 */
int ptp_rx(struct ptp_ctx *ctx, struct mbuf *m, struct ptp_time *ptp_time);

/**
 * @brief Return a pointer to a @c MTAG_PTP_* 's @c ptp_tstmp struct
 *
 * @details Searches the mbuf's tags for the given tag type, and returns a
 * pointer to the tag's @c ptp_tstmp struct.
 *
 * @param[in] m    The mbuf containing the packet.
 * @param[in] type @c MTAG_PTP_*_TSTMP @c m_tag type
 *
 * @return Pointer to @c ptp_tstmp on success, @c NULL otherwise.
 * @retval NULL Unable to find the given tag type linked with this mbuf.
 */
struct ptp_tstmp *ptp_tstmp_locate(struct mbuf *m, uint16_t type);

/**
 * @brief Return a packet's TX timestamp without associating it with an mbuf
 *
 * @details Unlink the @c MTAG_PTP_TX_TSTMP tag from the mbuf and add it to
 * a queue. To find the @c m_tag later we copy the @c ptp_uhdr attributes from
 * the ptp packet header @c ptp_hdr. This will be compared later with a call to
 * @c PTP_COMPARE_HDR() if @c ptp_txintr_finish() is used.
 *
 * @param[in] ctx  The driver's ptp @c ctx.
 * @param[in] m    The mbuf containing the packet.
 *
 * @return EOK on success, !EOK otherwise.
 * @retval EINVAL mbuf provided does not contain a ptp packet
 * @retval ENOMEM Unable to allocate space for the header
 */
int ptp_txintr(struct ptp_ctx *ctx, struct mbuf *m);

/**
 * @brief Return a packet's TX timestamp when the timestamp has been received
 *
 * @details Loop through our queue of tags and compare the header for each, and
 * when we find the same one, do the same as @c ptp_txfinish()
 *
 * @param[in] ctx      The driver's ptp @c ctx.
 * @param[in] hdr      @c ptp_uhdr filled with the data to compare
 * @param[in] ptp_time The timestamp returned by the driver.
 *
 * @return EOK on success, !EOK otherwise.
 * @retval ENOENT No tag found matching the provided header.
 * @retval ETIMEDOUT Matching tag found, but it has expired.
 */
int ptp_txintr_finish(struct ptp_ctx *ctx, struct ptp_uhdr *hdr,
    struct ptp_time *ptp_time);


/**
 * @brief Return a packet's TX timestamp when the timestamp has been received
 *
 * @details Identical to @c ptp_txintr_finish() except that we do not compare
 * the header, and instead associate the timestamp with the first available
 * tag.
 *
 * @param[in] ctx      The driver's ptp @c ctx.
 * @param[in] ptp_time The timestamp returned by the driver.
 *
 * @return EOK on success, !EOK otherwise.
 * @retval ENOENT No available tag found
 */
int ptp_txintr_finish_head(struct ptp_ctx *ctx, struct ptp_time *ptp_time);


/* Utility functions */

/**
 * @brief Returns a pointer to a ptp header in an mbuf or NULL
 *
 * @details Currently supports @b IPv4 and @b L2. Packet is assumed to be in one
 * mbuf. ie no @c m_next
 *
 * @param[in] m The mbuf containing the packet.
 *
 * @return Returns a pointer to the ptp header in an mbuf
 * @retval NULL Invalid type or length
 */
struct ptp_hdr *ptp_mbuf2hdr(struct mbuf *m);

/**
 * @brief Fill @c uhdr by coping info from @c hdr
 *
 * @details The info copied from the header will be converted to host byte order.
 *
 * @param[in]  hdr  Header returned from @c ptp_mbuf2hdr()
 * @param[out] uhdr Struct to fill with info from @c hdr
 */
void ptp_hdr2uhdr(struct ptp_hdr *hdr, struct ptp_uhdr *uhdr);


/* Layer specific operations */

/* These functions are used solely by io-sock */
int ptp_udp_tx(struct inpcb *, struct mbuf *, uint32_t *);
int ptp_ether_tx(struct bpf_d *, struct mbuf *, uint32_t *);

#endif /* PTP_MOD_H */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif