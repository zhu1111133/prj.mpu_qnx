/*
 * Copyright (c) 2023-2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */

#ifdef DWCEQOS_PTP_SUPPORT

#include <sys/cdefs.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/bus.h>

#include <sys/kernel.h>
#include <sys/lock.h>
#include <sys/malloc.h>
#include <sys/mbuf.h>
#include <sys/module.h>
#include <sys/mutex.h>
#include <sys/rman.h>
#include <sys/socket.h>
#include <sys/sockio.h>
#include <sys/taskqueue.h>
#include <net/bpf.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <net/if_dl.h>
#include <net/if_media.h>
#include <net/if_types.h>
#include <net/if_var.h>

#include <machine/bus.h>
#include <if_dwceqosvar.h>
#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>
#include <qnx/qnx_modload.h>

#include "dwceqos.h"
#include "dwceqos_if.h"
#include "dwceqos_ptp.h"

#include <netinet/udp.h>
#include <netinet/in.h>
#include <netinet/ip.h>

#include <assert.h>
#define	static_assert    _Static_assert

#include <sys/sysctl.h>

/* initialization */
static int	dwceqos_ptp_init_hw(struct dwceqos_softc *sc);
static int	dwceqos_ptp_check_timestamping_module(
		    struct dwceqos_softc *const sc);
#if 0
static void	dwceqos_config_PPS(struct dwceqos_softc const *const sc);
#endif
static void	configure_ptp_clock_params(struct dwceqos_softc *const sc);
static void	config_sub_second_increment(
		    struct dwceqos_softc const *const sc);

/* ioctl support */
static int	dwceqos_ptp_wait_on_ctrl(struct dwceqos_softc *sc,
		    int cmd, int delay_ms);

#define ACCURACY_CONFIG     2ULL
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define	CLOCK_PTP_RATE		400000000	/* 400 MHz */
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define	CLOCK_PTP_RATE		250000000	/* 250 MHz */
#endif

int
dwceqos_ptp_start(struct dwceqos_softc *sc)
{
	int status;

	status = dwceqos_ptp_init_hw(sc);
	if (status != EOK) {
		device_printf(sc->dev, "%s ERROR %d\n", __func__, status);
		return (status);
	}

	/*
	 * Note the one time PPS initialization due to TSENA
	 * note in the "GMAC Subsystem RM" Rev.2, 03/2021. Must be
	 * done before we set the time in ptp_attach()
	 */
#if 0
	dwceqos_config_PPS(sc);
#endif
	status = ptp_attach(sc->dev, &sc->ptp,
	    device_get_nameunit(sc->dev), 0xffffffff);

	return (status);
}

int
dwceqos_ptp_stop(struct dwceqos_softc *sc)
{
	if (sc->ptp != NULL) {
		ptp_detach(sc->ptp);
	}

	WRITE4(sc, MAC_TIMESTAMP_CTRL, 0);

	return (EOK);
}

static int
dwceqos_ptp_init_hw(struct dwceqos_softc *sc)
{
	uint32_t tsctrl = 0;
	uint64_t temp;

	configure_ptp_clock_params(sc);
	config_sub_second_increment(sc);

	/*
	 * TODO: Add TSIPV6ENA if we get IPV6 support
	 * TODO: Have HW timestamp ONLY v2 event messages
	 */
	tsctrl = (TSENA | TSCFUPDT | TSCTRLSSR |
	    TSVER2ENA | TSIPENA | TSIPV4ENA |
	    SNAPTYPSEL_1);

	WRITE4(sc, MAC_TIMESTAMP_CTRL, tsctrl);

	/*
	 * addend = 2^32 / freq_div_ratio.
	 * freq_div_ratio = ptp_clock_rate / require_ptp_clock_rate.
	 * our real clock rate could be 400MHz, but we can't work with this rate.
	 * Otherwize the addend would be 0xffffffff and we won't be able to increase the rate.
	 * So I'm tweaking the registers differently:
	 * we set the registers as if the clock is 200MHz, which is 2 times slower:
	 * So the addend is 2^32 / (400MHz / 200MHz)
	 */

	temp = (1ULL<<32) / ACCURACY_CONFIG;

	sc->addend = (uint32_t)temp;

	WRITE4(sc, MAC_TIMESTAMPADDEND, sc->addend);
	dwceqos_ptp_wait_on_ctrl(sc, TSADDREG, 1);

	if (dwceqos_ptp_check_timestamping_module(sc) != EOK) {
		device_printf(sc->dev,
		    "%s: timestamping is not tuned/working\n",
		    __func__);
		return (ENOTSUP);
	}

	return (EOK);
}

static int
dwceqos_ptp_check_timestamping_module(struct dwceqos_softc *const sc)
{
	struct ptp_time time1, time2;

	static uint32_t const nsectomeasure = 100000000UL;
	uint32_t delta;

	time1.sec = 0;
	time1.nsec = 0;

	/* this call does more initialization - one time in first entry */
	dwceqos_ptp_set_time(sc->dev, &time1);
	DELAY(10);
	dwceqos_ptp_get_time(sc->dev, &time1);
	DELAY(nsectomeasure/1000000UL);
	dwceqos_ptp_get_time(sc->dev, &time2);
	delta = time2.nsec - time1.nsec;

	if (delta == 0) {
		device_printf(sc->dev, "%s: Time_1: %d, Time_2:%d\n",
		    __func__, time1.nsec, time2.nsec);
		device_printf(sc->dev, "%s: check PTP Clock signal\n",
		    __func__);
		return (ENOTSUP);
	}

	if (debug_ptp != 0) {
		device_printf(sc->dev, "t1:%d t2:%d\n", time1.nsec, time2.nsec);
	}

	return (EOK);
}

#if 0
static void
dwceqos_config_PPS(struct dwceqos_softc const *const sc)
{
	uint32_t val;
	uint64_t period;

	val = READ4(sc, MAC_PPS_CONTROL);
	/* TODO: Add code to disable it. */
	val &= ~0xff; /* Nullify PPS 0, don't change other settings */

	val |= PPSEN0;
	if (sc->device_type == DEVICE_TYPE_HJ6) {
		/* for HJ6 the PPSCMD = 0000, No Command. */
		val &= ~PPSCTRL_PPSCMD_MASK;

		/*
		 * ONLY_ST: Target Time registers are programmed only for starting
		 * or stopping the PPS0 output signal generation. No interrupt is asserted.
		 * To avoid the customer board uboot reboot.
		 */
		val |= 0x3<<5;
	} else {
		/*
		 * When PPSCTRL = 0010, the PPS (2 Hz) is a sequence of One clock
		 * of 50 percent duty cycle and 537 ms period Second clock of
		 * 463 ms period (268 ms low and 195 ms high)
		 */
		val |= 0x2;

		/*
		 * target Time registers are programmed for generating the interrupt
		 * event and starting or stopping the PPS0 output signal generation
		 */
		val |= 0x2<<5;
	}

	WRITE4(sc, MAC_PPS0_TARGET_TIME_SECS, 1);
	WRITE4(sc, MAC_PPS0_TARGET_TIME_NANOS, 1);

	/*
	 * PPS Output Signal Interval
	 *  These bits store the interval between the rising edges of PPS0
	 *  signal output. The interval is stored in terms of number of units
	 *  of sub-second increment value.
	 *
	 * You need to program one value less than the required interval.
	 * For example, if the PTP reference clock is 50 MHz (period of 20ns),
	 *   and desired interval between the rising edges of PPS0 signal output
	 *   is 100 ns, (that is, 5 units of subsecond increment value),
	 *   you should program value 4 (5-1) in this register.
	 * In our case reference clock is 200, and we have 20 units of
	 *   subsecond increment
	 */
	period = 20 - 1;
	WRITE4(sc, MAC_PPS0_INTERVAL, period);

	WRITE4(sc, MAC_PPS_CONTROL, val);
}
#endif

static void
configure_ptp_clock_params(struct dwceqos_softc *sc)
{
	if (sc->ptp_clk_rate == 0) {
		sc->ptp_clk_rate = DWCEQOS_GET_CLK_FREQ(sc->dev, DWCEQOS_MAC_PTP_CLK);
		if (sc->ptp_clk_rate == 0) {
			sc->ptp_clk_rate = CLOCK_PTP_RATE;
		}
	}
	sc->ssync = ACCURACY_CONFIG * 1000000000ULL / sc->ptp_clk_rate;
}

static void
config_sub_second_increment(struct dwceqos_softc const *const sc)
{
	/* I'm counting SSINC as if the clock was DWCEQOS_MAC_PTP_CLK / ACCURACY_CONFIG. */
	uint32_t ssinc;

	ssinc = sc->ssync;

	ssinc = (ssinc << SSINC_SHIFT) & SSINC_MASK;
	WRITE4(sc, MAC_SUB_SECOND_INC, ssinc);
}

static inline int
dwceqos_ptp_wait_on_ctrl(struct dwceqos_softc *sc, int cmd, int delay_ms)
{
	/* We'll always retry 10 times */
	int retries = 10;
	uint32_t tsctrl;

	/* issue command to the mac_timestamp_ctrl reg */
	tsctrl = READ4(sc, MAC_TIMESTAMP_CTRL);
	tsctrl |= cmd;
	WRITE4(sc, MAC_TIMESTAMP_CTRL, tsctrl);

	/* give the hardware a chance to process */
	DELAY_MSEC(1);
	tsctrl = READ4(sc, MAC_TIMESTAMP_CTRL);

	/* wait for present system time initialize to complete */
	while ((tsctrl & cmd) && (--retries > 0)) {
		DELAY_MSEC(delay_ms);
		tsctrl = READ4(sc, MAC_TIMESTAMP_CTRL);
	}

	/* failed */
	if (__predict_false(retries <= 0)) {
		device_printf(sc->dev, "%s: failed (retries)\n", __func__);
		return (ETIMEDOUT);
	}

	return (EOK);
}

int
dwceqos_ptp_get_time(device_t dev, struct ptp_time *ptp_time)
{
	uint8_t idx = 0;
	uint64_t ns = 0;
	uint64_t sec0 = 0, sec1 = 0;
	struct dwceqos_softc *sc = device_get_softc(dev);

	/*The purpose of reading the time in this way is to prevent the time reading
	 * error caused by the carry of the nanosecond.
	 * E.g:
	 * First read the nanosecond value: 999999999 (the time at this moment is 10s + 999999999ns);
	 * Then read the second value: 11 (the time at this moment is 11s + 10ns);
	 * The time returned by the function is: 11s + 999999999ns;
	 */
	sec1 = READ4(sc, MAC_SYSTEM_TIME_SEC);
	do {
		sec0 = sec1;
		ns = READ4(sc, MAC_SYSTEM_TIME_NANO);
		sec1 = READ4(sc, MAC_SYSTEM_TIME_SEC);
		idx++;
	} while((sec0 != sec1) && (idx < 3));

	if (sec0 != sec1) {
		device_printf(sc->dev, "%s: error:sec0 = %lu, sec1 = %lu, ns = %lu\n",
				__func__, sec0, sec1, ns);
	}

	ptp_time->sec = sec1;
	ptp_time->nsec = ns;

	return (EOK);
}

int
dwceqos_ptp_set_time(device_t dev, struct ptp_time* ptp_time)
{
	struct dwceqos_softc *sc = device_get_softc(dev);

	/* only update the time after the first call */
	WRITE4(sc, MAC_SYSTEM_TIME_SEC_UP, ptp_time->sec);
	WRITE4(sc, MAC_SYSTEM_TIME_NANO_UP, ptp_time->nsec);

	return (dwceqos_ptp_wait_on_ctrl(sc, TSINIT, 10));
}

int
dwceqos_ptp_set_comp(device_t dev, struct ptp_comp *ptp_comp)
{
	struct dwceqos_softc *sc = device_get_softc(dev);
	uint32_t new_addend;
	uint32_t delta;
	uint64_t adjustment;

	adjustment = ((uint64_t)sc->addend) * ptp_comp->comp;
	delta = (uint32_t)(adjustment/1000000000ULL);
	if (ptp_comp->positive) {
		new_addend = sc->addend + delta;
	} else {
		new_addend = sc->addend - delta;
	}

	if (debug_ptp != 0) {
		device_printf(sc->dev, "comp: %s%d, addend_0x%x, delta_%d\n",
		    (ptp_comp->positive) ? "+" : "-",
		    ptp_comp->comp, new_addend, delta);
	}

	WRITE4(sc, MAC_TIMESTAMPADDEND, new_addend);
	return (dwceqos_ptp_wait_on_ctrl(sc, TSADDREG, 1));
}

void
dwceqos_ptp_rx(struct dwceqos_softc *sc,
    struct dwceqos_hwdesc *desc, struct mbuf *m)
{
	struct ptp_time tstmp;

	M_ASSERTPKTHDR(m);

	tstmp.nsec = desc->des0;
	tstmp.sec = desc->des1;

	ptp_rx(sc->ptp, m, &tstmp);
}

void
dwceqos_ptp_txfinish(struct dwceqos_softc *sc,
    struct dwceqos_hwdesc *desc, struct mbuf *m)
{
	struct ptp_time tstmp;

	M_ASSERTPKTHDR(m);

	/* send the tx tstmp req back up the stack */
	tstmp.nsec = desc->des0;
	tstmp.sec = desc->des1;
	
	ptp_txfinish(sc->ptp, m, &tstmp);
}

#endif /* DWCEQOS_PTP_SUPPORT */
