#include "osal_log_ctx.h"
#include "hobot_ptp.h"

#define MAX_INDEX 2
#define ACCURACY_CONFIG	2ULL
#define ADDEND_MAX_VAL	0x100000000ULL

static struct hobot_priv *g_priv[MAX_INDEX];

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
void ptp_clock_event(struct ptp_clock *ptp, struct ptp_clock_event *event);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static struct hsis_xpcs_resource g_hsis_res;
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct emac_resource g_emac_res[MAX_INDEX];
#endif

/**
 * @NO{S13E02C01U}
 * @ASIL{B}
 * @brief config sub second increment
 * 
 * @param [in] priv: hobot_priv struct poniter
 * @param [in] ptp_clock: ptp clock
 * 
 * @return ns: nano second
 * 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * 
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static u32 config_sub_second_increment(const struct hobot_priv *priv, u32 ptp_clock)
{
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;
	u32 value = ioreadl(ptp_ioaddr, PTP_TCR);
	u32 ns;


	if (value & PTP_TCR_TSCFUPDT)
		ns = (u32)(ACCURACY_CONFIG * PER_SEC_NS / ptp_clock);
	else
		ns = (u32)(PER_SEC_NS / ptp_clock);

	/* 0.465ns accuracy */
	if (0U == (value & PTP_TCR_TSCTRLSSR))
		ns = (ns * SZ_1000U) / SZ_465U;

	if (ns > PTP_SSIR_SSINC_MAX)
		ns = PTP_SSIR_SSINC_MAX;

	value = ns << GMAC4_PTP_SSIR_SSINC_SHIFT;
	iowritel(value, ptp_ioaddr, PTP_SSIR);
	return ns;
}

/**
 * ns_to_timespec - Convert nanoseconds to timespec64
 * @nsec:       the nanoseconds value to be converted
 *
 * Returns the timespec representation of the nsec parameter.
 */
static struct timespec ns_to_timespec(s64 nsec)
{
    struct timespec ts = { 0, 0 };
    s32 rem;

    if (likely(nsec > 0)) {
        ts.tv_sec = (time_t)div_u64_rem((u64)nsec, NSEC_PER_SEC, (u32 *)&rem);
        ts.tv_nsec = rem;
    } else if (nsec < 0) {
        /*
         * With negative times, tv_sec points to the earlier
         * second, and tv_nsec counts the nanoseconds since
         * then, so tv_nsec is always a positive number.
         */
        ts.tv_sec = -(time_t)div_u64_rem((u64)(-nsec) - 1UL, NSEC_PER_SEC, (u32 *)&rem) - 1;
        ts.tv_nsec = (long)NSEC_PER_SEC - (long)rem - 1;
    } else {
		osal_pr_info("Do nothing\n");
	}

    return ts;
}

/**
 * @NO{S13E02C01U}
 * @ASIL{B}
 * @brief config addend
 * 
 * @param [in] priv: hobot_priv struct poniter
 * @param [in] addend: addend value
 * 
 * @retval "= 0": success
 * @retval "< 0": failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * 
 * @callgraph
 * @callergraph
 * @design
 */
static s32 config_addend(const struct hobot_priv *priv, u32 addend)
{
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;
	u32 value;

	iowritel(addend, ptp_ioaddr, PTP_TAR);
	value = ioreadl(ptp_ioaddr, PTP_TCR);
	value |= (u32)PTP_TCR_TSADDREG;
	iowritel(value, ptp_ioaddr, PTP_TCR);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(10);
	if ((ioreadl(ptp_ioaddr, PTP_TCR) & PTP_TCR_TSADDREG) != 0x0U) {
		osal_pr_err("%s, timed out\n", __func__);
		return -EBUSY;
	}

	return 0;
}

/**
 * @NO{S13E02C01U}
 * @ASIL{B}
 * @brief ptp initalize system time
 * 
 * @param [in] priv: hobot_priv struct poniter
 * @param [in] sec: second value
 * @param [in] nsec: nano second value
 * 
 * @retval "= 0": success
 * @retval "< 0": failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * 
 * @callgraph
 * @callergraph
 * @design
 */
static s32 ptp_init_systime(const struct hobot_priv *priv, u32 sec, u32 nsec)
{
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;
	u32 value;


	iowritel(sec, ptp_ioaddr, PTP_STSUR);
	iowritel(nsec, ptp_ioaddr, PTP_STNSUR);

	value = ioreadl(ptp_ioaddr, PTP_TCR);
	value |= (u32)PTP_TCR_TSINIT;
	iowritel(value, ptp_ioaddr, PTP_TCR);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(10);
	if ((ioreadl(ptp_ioaddr, PTP_TCR) & PTP_TCR_TSINIT) != 0x0U) {
		osal_pr_err("%s timed out\n", __func__);
		return -EBUSY;
	}

	return 0;
}

/* code review E1: do not need to return value */
/**
 * @NO{S13E02C01U}
 * @ASIL{B}
 * @brief config hardware timesampe func
 * 
 * @param [in] priv: hobot_priv struct poniter
 * @param [in] data: data value
 * 
 * @return NA
 * 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * 
 * @callgraph
 * @callergraph
 * @design
 */
static void config_hw_tstamping(const struct hobot_priv *priv, u32 data)
{
	//iowritel(data, priv->ptp_ioaddr, PTP_TCR);
}

/**
 * @NO{S13E02C01I}
 * @brief set ptp time
 *
 * @param[in] ptp: Pointer to ptp_clock_info structure
 * @param[in] ts: Pointer to hole time.
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_ptp_set_time(struct ptp_clock_info *ptp, const struct timespec *ts)
{
	struct hobot_priv *priv;
	unsigned long flags;
	s32 ret = 0;
	if (NULL == ptp) {
		osal_pr_err("%s, ptp_clock_info is null\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = container_of(ptp, struct hobot_priv, ptp_clock_ops);

	osal_spin_lock_irqsave(&priv->ptp_lock, &flags);/*PRQA S 2996*/ /*linux macro*/
	if (ptp_init_systime(priv, (u32)ts->tv_sec, (u32)ts->tv_nsec) < 0) {
		osal_pr_err("%s, set ptp time err\n", __func__);
		ret = -EBUSY;
	}
	osal_spin_unlock_irqrestore(&priv->ptp_lock, &flags);/*PRQA S 2996*/ /*linux macro*/

	return ret;
}

/**
 * @NO{S13E02C01U}
 * @ASIL{B}
 * @brief get ptp system time
 * 
 * @param [in] hobot: dma descriptor
 * 
 * @return ns: nano second
 * 
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * 
 * @callgraph
 * @callergraph
 * @design
 */

static u64 ptp_get_systime(const struct hobot_priv *priv)
{
	u8 idx = 0u;
	u64 ns;
	u64 sec0, sec1;
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;

	/*The purpose of reading the time in this way is to prevent the time reading
	 * error caused by the carry of the nanosecond.
	 * E.g:
	 * First read the nanosecond value: 999999999 (the time at this moment is 10s + 999999999ns);
	 * Then read the second value: 11 (the time at this moment is 11s + 10ns);
	 * The time returned by the function is: 11s + 999999999ns;
	 */
	sec1 = ioreadl(ptp_ioaddr, PTP_STSR);
	do {
		sec0 = sec1;
		ns = ioreadl(ptp_ioaddr, PTP_STNSR);
		sec1 = ioreadl(ptp_ioaddr, PTP_STSR);
		idx++;
	} while((sec0 != sec1) && (idx < 3u));

	if (sec0 != sec1) {
		osal_pr_err("%s, error:sec0 = %llu, sec1 = %llu, ns = %llu\n",
				__func__, (long long unsigned int)sec0, (long long unsigned int)sec1, (long long unsigned int)ns);
	}

	ns += sec1 * PER_SEC_NS;

	return ns;
}

/**
 * @NO{S13E02C01I}
 * @brief get ptp time
 *
 * @param[in] ptp: Pointer to ptp_clock_info structure
 * @param[in] ts: Pointer to hole time.
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_ptp_get_time(struct ptp_clock_info *ptp, struct timespec *ts)
{
	struct hobot_priv *priv;
	unsigned long flags;
	u64 ns;

	if (NULL == ptp) {
		osal_pr_err("%s, ptp_clock_info is null\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = container_of(ptp, struct hobot_priv, ptp_clock_ops);

	osal_spin_lock_irqsave(&priv->ptp_lock, &flags);/*PRQA S 2996*/ /*linux macro*/
	ns = ptp_get_systime(priv);
	osal_spin_unlock_irqrestore(&priv->ptp_lock, &flags);/*PRQA S 2996*/ /*linux macro*/
	*ts = ns_to_timespec((s64)ns);
	return 0;
}

static s32 ptp_adjust_systime(const struct hobot_priv *priv, u32 sec, u32 nsec, s32 add_sub)
{
	u32 value;
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;

	if (0 != add_sub) {
		/* If the new sec value needs to be subtracted with
		 * the system time, then MAC_STSUR reg should be
		 * programmed with (2^32 – <new_sec_value>)
		 */
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sec = -sec;

		value = ioreadl(ptp_ioaddr, PTP_TCR);
		if (0U != (value & PTP_TCR_TSCTRLSSR)) {
			nsec = (PTP_DIGITAL_ROLLOVER_MODE - nsec);
		} else {
			nsec = (PTP_BINARY_ROLLOVER_MODE - nsec);
		}
	}

	iowritel(sec, ptp_ioaddr, PTP_STSUR);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	value = ((u32)add_sub << PTP_STNSUR_ADDSUB_SHIFT) | nsec;
	iowritel(value, ptp_ioaddr, PTP_STNSUR);

	value = ioreadl(ptp_ioaddr, PTP_TCR);
	value |= (u32)PTP_TCR_TSUPDT;
	iowritel(value, ptp_ioaddr, PTP_TCR);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(10);
	if ((ioreadl(ptp_ioaddr, PTP_TCR) & PTP_TCR_TSUPDT) != 0x0U) {
		osal_pr_err("%s: adjust eth timestamp timeout\n", __func__);
		return -EBUSY;
	}

	return 0;
}

/**
 * @NO{S13E02C01I}
 * @brief adjust ptp time
 *
 * @param[in] ptp: Pointer to ptp_clock_info structure
 * @param[in] delta: Desired change in nanoseconds.
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_ptp_adjust_time(struct ptp_clock_info *ptp, s64 delta)
{
	struct hobot_priv *priv;
	unsigned long flags;
	u32 sec, nsec;
	u32 quotient, reminder;
	s32 neg_adj = 0;
	s32 ret;
	s64 new_delta = delta;

	if (NULL == ptp) {
		osal_pr_err("%s, ptp_clock_info is null\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = container_of(ptp, struct hobot_priv, ptp_clock_ops);

	if (delta < 0) {
		neg_adj = 1;
		new_delta = -delta;
	}

	quotient = (u32)div_u64_rem((u64)new_delta, (u32)PER_SEC_NS, (u32 *)&reminder);
	sec = quotient;
	nsec = reminder;

	osal_spin_lock_irqsave(&priv->ptp_lock, &flags); /*PRQA S 2996*/
	ret = ptp_adjust_systime(priv, sec, nsec, neg_adj);
	osal_spin_unlock_irqrestore(&priv->ptp_lock, &flags);/*PRQA S 2996*/
	if (ret < 0) {
		osal_pr_err("adjust ptp time err\n");
	}
	return ret;
}

/**
 * @NO{S13E02C01U}
 * @brief flex pps config
 *
 * @param[in] priv: hobot_priv struct pointer
 * @param[in] index: pps index
 * @param[in] cfg: pps config info
 * @param[in] enable: is enable
 * @param[in] sub_second_inc: sub second
 * @param[in] systime_flags: systime flag for ptp config
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 ptp_flex_pps_config(const struct hobot_priv *priv, s32 index, struct pps_cfg *cfg, bool enable,
                                        u32 sub_second_inc, u32 systime_flags)
{
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        u32 tnsec = ioreadl(ptp_ioaddr, (u32)MAC_PPSx_TARGET_TIME_NSEC(index));
        u32 val = ioreadl(ptp_ioaddr, MAC_PPS_CONTROL);
        u64 period;

        if (!cfg->available) {
                osal_pr_err("pps cfg is invalid\n");
                return -EINVAL;
        }
        if (0U != (tnsec & (u32)TRGTBUSY0)) {
                osal_pr_err("pps target time register busy\n");
                return -EBUSY;
        }
        if ((0U == sub_second_inc) || (0U == systime_flags)) {
                osal_pr_err("%s:%d, input para error\n", __func__, __LINE__);
                return -EINVAL;
        }
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        val &= ~PPSx_MASK(index);
        if (!enable) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                val |= PPSCMDx(index, PPSCMD_CANCEL);
                iowritel(val, ptp_ioaddr, MAC_PPS_CONTROL);
                return 0;
        }

        if (1 <= index) {/* only support index 0 */
		osal_pr_err("%s:%d, pps index out of range\n", __func__, __LINE__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        val |= TRGTMODSELx(index, TRGTMODSEL_ONLY_ST);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        val |= PPSCMDx(index, PPSCMD_START_TRAIN);

        val |= (u32)PPSEN0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        iowritel((u32)(cfg->start.tv_sec), ptp_ioaddr, (u32)MAC_PPSx_TARGET_TIME_SEC(index));

        if (0U == (systime_flags & PTP_TCR_TSCTRLSSR)) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                cfg->start.tv_nsec = (cfg->start.tv_nsec * SZ_1000U) / SZ_465U;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        iowritel((u32)(cfg->start.tv_nsec), ptp_ioaddr, (u32)MAC_PPSx_TARGET_TIME_NSEC(index));

        period = (u64)cfg->period.tv_sec * PER_SEC_NS;
        period += (u64)cfg->period.tv_nsec;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        do_div(period, sub_second_inc);

        if (period <= 1U) {
                osal_pr_err("%s:%d, input para error\n", __func__, __LINE__);
                return -EINVAL;
        }
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        iowritel((u32)period - 1U, ptp_ioaddr, (u32)MAC_PPSx_INTERVAL(index));

        if (0 != index) {
                period >>= 1;
        } else {
                period /= 100U;// 1/100 duty cycle
        }
        if (period <= 1U) {
                osal_pr_err("%s:%d, input para error\n", __func__, __LINE__);
                return -EINVAL;
        }
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        iowritel((u32)(period - 1U), ptp_ioaddr, (u32)MAC_PPSx_WIDTH(index));
        iowritel(val, ptp_ioaddr, MAC_PPS_CONTROL);
        return 0;
}

/**
 * @NO{S13E02C01U}
 * @brief fix pps config
 *
 * @param[in] priv: hobot_priv struct pointer
 * @param[in] index: pps index
 * @param[in] cfg: pps config info
 * @param[in] enable: is enable
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static s32 ptp_fix_pps_config(const struct hobot_priv *priv, u32 index, struct pps_cfg *cfg, bool enable)
{
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;
	u32 val = ioreadl(ptp_ioaddr, MAC_PPS_CONTROL);

	if (!cfg->available) {
		osal_pr_err("pps cfg is invalid\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	val &= ~ PPSx_MASK(index);
	if (!enable) {
		iowritel(val, ptp_ioaddr, MAC_PPS_CONTROL);
		return 0;
	}
	if (1U <= index) {
		osal_pr_err("%s:%d, pps index out of range\n", __func__, __LINE__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	val |= TRGTMODSELx(index, TRGTMODSEL_ONLY_ST);
	val |= PPS_1HZ;

	iowritel(val, ptp_ioaddr, MAC_PPS_CONTROL);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[cert_str31_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_str31_02
	iowritel(0x1U, g_emac_res[priv->plat->module_index].emac_ioaddr, PTP_PPS_INVERT);
#endif
	return 0;
}

/**
 * @NO{S13E02C01U}
 * @brief Auxiliary Timestamp Trigger source config
 *
 * @param[in] priv: hobot_priv struct pointer
 * @param[in] rq: ptp clock request config info
 * @param[in] on: enable or disable
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static s32 ptp_aux_ts_trig_config(struct hobot_priv *priv,
				  struct ptp_clock_request *rq, s32 on)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	u32 val = 0, bit, mask;
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	u32 val = 0, bit;
#endif
	u32 index = rq->extts.index;
	s32 ret = 0;
	void __iomem *ptp_ioaddr = priv->ptp_ioaddr;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct regmap *regmap = priv->hsis_res->sys_reg_regmap;
#endif

	if(index >= ETH_PPS_SRC_SEL_MAX) {
		osal_pr_err("ptp_extts_request index is out of range, only support 0~15.\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_return;
	}
	/* only ATSEN0 is valued */
	bit = (u32)ATSEN0;
	val |= (u32)ATSFC;
	if (0 == on) {
		val &= ~bit;
	} else {
		val |= bit;
	}
	iowritel(val, ptp_ioaddr, MAC_AUX_CONTROL);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	/* config source sel at hsi sys reg */
	if(0 == priv->plat->module_index) {
		mask = ETH0_PPS_SRC_SEL_MASK;
		val = index;
	} else if (1 == priv->plat->module_index) {
		mask = ETH1_PPS_SRC_SEL_MASK;
		val = index << ETH1_PPS_SRC_SEL_OFFSET;
	} else {
		osal_pr_err("module_index not found, module_index:0x%x, please checkout.\n", priv->plat->module_index);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_return;
	}
	ret = regmap_write_bits(regmap, HSI_TIME_SRC_SEL, mask, val);
	osal_pr_debug("regmap update reg: 0x%x, mask: 0x%x, val: 0x%x, ret %d.\n", HSI_TIME_SRC_SEL, mask, val, ret);
	if(ret < 0) {
		osal_pr_err("regmap update 0x%x failed, mask: 0x%x, val: 0x%x, ret %d.\n", HSI_TIME_SRC_SEL, mask, val, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_return;
	}
	/* for debug */
	ret = regmap_read(regmap, HSI_TIME_SRC_SEL, &val);
	if(ret < 0) {
		osal_pr_err("regmap read from 0x%x failed, ret %d.\n", HSI_TIME_SRC_SEL, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_return;
	}
	osal_pr_debug("after regmap_write_bits, regmap_read value is 0x%x.\n", val);
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	val = index;
	//coverity[cert_str31_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_str31_02
	iowritel(val, g_emac_res[priv->plat->module_index].emac_ioaddr, PTP_TRIG_SRC_SEL);
#endif
	val = ioreadl(priv->ioaddr, GMAC_INT_EN);
	if (0 == on) {
		val &= (u32)~GMAC_INT_TS_EN;
	} else {
		val |= (u32)GMAC_INT_TS_EN;
	}
	iowritel(val, priv->ioaddr, GMAC_INT_EN);

	return 0;
err_return:
	return ret;
}

/**
 * @NO{S13E02C01I}
 * @brief enable phc pps out and phc pps in
 *
 * @param[in] ptp: Pointer to ptp_clock_info structure
 * @param[in] rq: ptp clock requeest config.
 * @param[in] on: enable flag.
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static s32 hobot_ptp_enable(struct ptp_clock_info *ptp, struct ptp_clock_request *rq, s32 on)
{
	struct hobot_priv *priv;
	struct pps_cfg *cfg;
	s32 ret = -EOPNOTSUPP;

	unsigned long flags;

	if (NULL == ptp) {
		osal_pr_err("%s, ptp_clock_info is null\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = container_of(ptp, struct hobot_priv, ptp_clock_ops);

	switch(rq->type) {
	case PTP_CLK_REQ_PEROUT:
		cfg = &priv->pps[rq->perout.index];
		cfg->start.tv_sec = rq->perout.start.sec;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cfg->start.tv_nsec = rq->perout.start.nsec;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cfg->period.tv_sec = rq->perout.period.sec;
		cfg->period.tv_nsec = rq->perout.period.nsec;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if(1U == priv->plat->pps_mode) {
			osal_spin_lock_irqsave(&priv->ptp_lock, &flags);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			ret = ptp_fix_pps_config(priv,rq->perout.index, cfg, on);
			osal_spin_unlock_irqrestore(&priv->ptp_lock, &flags);
		} else {/* pps mode=0 means flex mode, default */
			osal_spin_lock_irqsave(&priv->ptp_lock, &flags);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			ret = ptp_flex_pps_config(priv,rq->perout.index, cfg, on, priv->sub_second_inc, priv->systime_flags);/*PRQA S 4430*/
			osal_spin_unlock_irqrestore(&priv->ptp_lock, &flags);
		}
		break;
	case PTP_CLK_REQ_EXTTS:
		osal_spin_lock(&priv->aux_ts_lock);
		ret = ptp_aux_ts_trig_config(priv, rq, on);
		osal_spin_unlock(&priv->aux_ts_lock);
		break;
	default:
		osal_pr_warn("%s, rq->type %u do not support\n", __func__, rq->type);
		break;
	}

	return ret;
}

/**
 * @NO{S13E02C01I}
 * @brief adjust ptp frequency
 *
 * @param[in] ptp: Pointer to ptp_clock_info structure
 * @param[in] ppb: Desired period change in parts per billion.
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_ptp_adjust_freq(struct ptp_clock_info *ptp, s32 ppb)
{
	struct hobot_priv *priv;
	unsigned long flags;
	u32 diff, addend;
	s32 neg_adj = 0;
	u64 adj;
	s32 ret;

	if (NULL == ptp) {
		osal_pr_err("%s, ptp_clock_info is null\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = container_of(ptp, struct hobot_priv, ptp_clock_ops);

	if (ppb < 0) {
		neg_adj = 1;
		ppb =  -ppb;
	}

	addend = priv->default_addend;
	adj = addend;
	adj *= (u32)ppb;

	diff = (u32)div_u64(adj, (u32)PER_SEC_NS);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	addend = neg_adj ? (addend - diff) : (addend + diff);

	osal_spin_lock_irqsave(&priv->ptp_lock, &flags);
	ret = config_addend(priv, addend);
	osal_spin_unlock_irqrestore(&priv->ptp_lock, &flags);
	return ret;
}

static int hobot_ptp_mmap_munmap_peer(struct ptp_clock_info *ptp, struct ptp_shm *shm)
{
    struct hobot_priv *priv;

    if (NULL == ptp) {
        osal_pr_err("%s, ptp_clock_info is null\n", __func__);
        return -EINVAL;
    }
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    priv = container_of(ptp, struct hobot_priv, ptp_clock_ops);

    if (shm->is_mmap) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        shm->vaddr = mmap_peer(shm->pid, NULL, 0x1000, PROT_NOCACHE|PROT_READ,
                MAP_SHARED|MAP_PHYS,
                NOFD,
                (off_t)priv->res->start);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (shm->vaddr == MAP_FAILED) {
            osal_pr_err("Failed to mmap_peer errno=%d\n", errno);
            return -EFAULT;
        }
    } else {
        munmap_peer(shm->pid, shm->vaddr, 0x1000);
    }

    return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ptp_clock_info ptp_clock_ops = {
	.owner = THIS_MODULE,
	.name = "hobot_ptp_clock",
	.max_adj = CLOCK_62_5M,
	.n_alarm = 0,
	.n_ext_ts = PPS_MAX,
	.n_per_out = PPS_MAX,
	.n_pins = 0,
	.pps = 0,
	.adjfreq = hobot_ptp_adjust_freq,
	.adjtime = hobot_ptp_adjust_time,
	.gettime64 = hobot_ptp_get_time,
	.settime64 = hobot_ptp_set_time,
	.enable = hobot_ptp_enable,
	.mmap_munmap_peer = hobot_ptp_mmap_munmap_peer,
};

/**
 * @NO{S13E02C01U}
 * @brief register ptp function called by eth_init_ptp
 *
 * @param[in] priv: hobot_priv struct pointer
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
s32 ptp_register(struct hobot_priv *priv)
{

	s32 i;
	unsigned int pps_out_num;

	u32 hw_cap = ioreadl(priv->ioaddr, GMAC_HW_FEATURE2);
	pps_out_num = (hw_cap & GMAC_HW_FEAT_PPSOUTNUM) >> BIT_INDEX_24;

	for (i = 0; i < (s32)pps_out_num; i++) {
		if (i >= PPS_MAX)
			//coverity[DEADCODE : SUPPRESS]
			break;

		priv->pps[i].available = true;
	}

	ptp_clock_ops.n_per_out = (s32)pps_out_num;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&priv->ptp_lock);
	osal_spin_init(&priv->aux_ts_lock);

	priv->ptp_clock_ops = ptp_clock_ops;
	priv->ptp_clock = ptp_clock_register(&priv->ptp_clock_ops, priv->device);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)priv->ptp_clock)) {
		osal_pr_err("ptp_clock_register failed by hobot\n");
		priv->ptp_clock = NULL;
		return -1;
	}
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	osal_pr_debug("registered PTP clock by hobot successfully\n");
	return 0;
}

/**
 * @NO{S13E02C01U}
 * @brief init hardware timestamp function
 *
 * @param[in] priv: hobot_priv struct poniter.
 * @param[in] init_time: timespec64 struct poniter
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hw_timestamp_init(struct hobot_priv *priv, struct timespec *init_time)
{
	u32 value;
	struct timespec now;
	s32 ret;
	u32 sec_inc;

	if (NULL == init_time) {
		value = (u32)(PTP_TCR_TSENA | PTP_TCR_TSCFUPDT | PTP_TCR_TSCTRLSSR);
		priv->systime_flags = value;
	} else {
		value = priv->systime_flags;
	}
	config_hw_tstamping(priv, value);

	sec_inc = config_sub_second_increment(priv, priv->plat->clk_ptp_rate);
	priv->sub_second_inc = sec_inc;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	priv->default_addend = (u32)div_u64(ADDEND_MAX_VAL, ACCURACY_CONFIG);
	ret = config_addend(priv,  priv->default_addend);
	if (ret < 0) {
		osal_pr_err("%s, config ptp addend err\n", __func__);
		return ret;
	}
	if (NULL == init_time) {
		clock_gettime(CLOCK_REALTIME, &now);
	} else {
		now = *init_time;
	}
	ret = ptp_init_systime(priv, (u32)now.tv_sec, (u32)now.tv_nsec);
	if (ret < 0) {
		osal_pr_err("%s, init ptp time err\n", __func__);
		return ret;
	}

	return 0;
}

static irqreturn_t hobot_ptp_irq_handler(int32_t irq, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hobot_priv *priv = (struct hobot_priv *)data;
    void __iomem *ioaddr = priv->ioaddr;
    u32 intr_status = ioreadl(ioaddr, GMAC_INT_STATUS);
    u32 nanosecond = 0, second = 0;
    u32 ts_irq_state;
    u32 value;
    struct ptp_clock_event event;

    if (0U != (intr_status & (u32)TIME_STAMP_IRQ)) {
        ts_irq_state = ioreadl(ioaddr, PTP_GMAC_OFFSET + MAC_TS_STATUS);
        if ( (0U != (ts_irq_state & (ATSSTN0|ATSSTN1|ATSSTN2|ATSSTN3))) && (0U != (ts_irq_state & AUXTSTRIG)) ) {
            second = ioreadl(ioaddr, PTP_GMAC_OFFSET + MAC_AUX_TS_SECOND);
            nanosecond = ioreadl(ioaddr, PTP_GMAC_OFFSET + MAC_AUX_TS_NANOSECOND);
            if ((ts_irq_state & ATSNS) > 0U) {/*PRQA S 0478, 0636,4501,1882*/
                value = ioreadl(ioaddr, PTP_GMAC_OFFSET + MAC_AUX_CONTROL);
                value |= (u32)ATSFC;
                iowritel(value, ioaddr, PTP_GMAC_OFFSET + MAC_AUX_CONTROL);
            }
        }
        event.index = 0;
        event.timestamp = (u64)(second * PER_SEC_NS) + nanosecond;
        iofunc_notify_trigger(priv->ptp_clock->notify, 1, IOFUNC_NOTIFY_INPUT);
        ptp_clock_event(priv->ptp_clock, &event);
    }

    return IRQ_NONE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t hobot_ptp_probe(struct platform_device *pdev)
{
	s32 ret;
	struct hobot_priv *priv;
	struct plat_config_data *plat;
	struct resource *res;
	struct device_node *np = pdev->dev.of_node;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = (struct hobot_priv *)osal_malloc(sizeof(struct hobot_priv));
    if (NULL == priv) {
		osal_pr_err("Can't malloc priv mem.\n");
        return -ENODEV;
    }
	memset((void *)priv, 0, sizeof(struct hobot_priv));

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    priv->hsis_res = &g_hsis_res;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	plat = (struct plat_config_data *)osal_malloc(sizeof(struct plat_config_data));
    if (NULL == plat) {
		osal_pr_err("Can't malloc plat mem.\n");
		osal_free(priv);
        return -ENODEV;
    }
	memset((void *)plat, 0, sizeof(struct plat_config_data));
	priv->plat = plat;
	plat->module_index = of_alias_get_id(np, "ethernet");
	if (plat->module_index < MAX_INDEX && plat->module_index >= 0) {
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],  ## violation reason SYSSW_V_18.1_01
		g_priv[plat->module_index] = priv;
	}

#if 0
	plat->clk_ptp_ref = devm_clk_get(&pdev->dev, "eth_ptp_clk");
	plat->clk_ptp_rate = (u32)clk_get_rate(plat->clk_ptp_ref);
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	plat->clk_ptp_rate = 400000000; /* 400M */
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	plat->clk_ptp_rate = 250000000; /* 250M */
#endif

	ret = of_property_read_u32(np, "hobot,pps", &priv->plat->pps_mode);
	if (ret != 0) {
	    osal_pr_err("Failed to get pps mode.\n");
	    osal_free(plat);
	    osal_free(priv);
	    return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	priv->res = res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (NULL == res) {
        osal_pr_err("Can't get io mem resource.\n");
		osal_free(plat);
		osal_free(priv);
        return -ENODEV;
    }
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	priv->ioaddr = (void *)mmap_device_io(res->end - res->start, (uint64_t)res->start);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	priv->ptp_ioaddr = priv->ioaddr + PTP_GMAC_OFFSET;

	hw_timestamp_init(priv, NULL);

	priv->irq = platform_get_irq(pdev, 0);
	ret = qnx_drv_start_irqthread((uint32_t)priv->irq, "ptp", hobot_ptp_irq_handler, (void *)priv);
	if (ret) {
		osal_pr_err("Failed to register ptp irq.\n");
		osal_free(plat);
		osal_free(priv);
		return ret;
	}

	ret = ptp_register(priv);
	if (ret) {
		osal_pr_err("Failed to register ptp.\n");
		osal_free(plat);
		osal_free(priv);
	}

	return ret;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static struct regmap *syscon_node_to_regmap_byidx(struct device_node *np, uint32_t idx)
{
	struct device_node *regmap_node;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	regmap_node = of_parse_phandle(np, "regmap-reg", idx);
	if (NULL == regmap_node) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		osal_pr_err("not found regmap-reg inx %u subnode\n", idx);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return NULL;
	}

	return syscon_node_to_regmap(regmap_node);
}

/**
 * @NO{S13E02C01I}
 * @brief  Ethernet platform driver probe, include parse MAC and PHY DT, register mdio bus and network device.
 *
 * @param[in] pdev: platform_device pointer.
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 hobot_xpcs_probe(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;

	g_hsis_res.sys_reg_regmap = syscon_node_to_regmap_byidx(np, 0);

    return 0;
}
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 hobot_emac_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	uint32_t index = 0;
	struct resource *res = NULL;
	struct device_node *np = pdev->dev.of_node;

	ret = of_property_read_u32(np, "index", &index);
	if (ret) {
		osal_pr_err("Can't get emac index.\n");
		return ret;
	}

	if (index >= (uint32_t)MAX_INDEX) {
		osal_pr_err("Index too large.\n");
		return -1;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (NULL == res) {
		osal_pr_err("Can't get io mem resource.\n");
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	g_emac_res[index].emac_ioaddr = (void *)mmap_device_io(res->end - res->start, (uint64_t)res->start);
	if (IS_ERR(g_emac_res[index].emac_ioaddr)) {
		ret = (int32_t)PTR_ERR(g_emac_res[index].emac_ioaddr);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return ret;
	}

    return 0;
}
#endif

static void hobot_ptp_remove(int signum)
{
    int i;

    for (i = 0; i < MAX_INDEX; i++) {
        struct hobot_priv *priv = g_priv[i];
        //qnx_drv_stop_irqthread(priv->irq);
        qnx_drv_unregister(&priv->ptp_clock->clock.cdev);
    }

    // coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    // coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    // coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
    signal(signum, SIG_DFL);
    // coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
    raise(signum);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
int main(int argc, char **argv)
{
    struct sigaction sa;
    struct platform_device *pdev = NULL;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    pdev = qnx_drv_register_device(NULL, "hobot,j6-hsis", hobot_xpcs_probe);
    if (pdev != NULL) {
        osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
        osal_pr_err("Can not find hsis device\n");
        return -1;
    }
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
    pdev = qnx_drv_register_device(NULL, "hobot,hobot_emac", hobot_emac_probe);
    if (pdev != NULL) {
        osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
        osal_pr_err("Can not find emac device\n");
        return -1;
    }
#endif

    pdev = qnx_drv_register_device(NULL, "hobot,hobot_gmac", hobot_ptp_probe);
    if (pdev != NULL) {
        osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
        osal_pr_err("Can not find ptp device\n");
        return -1;
    }

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = hobot_ptp_remove;
    if(sigaction(SIGTERM, &sa, NULL) < 0) {
        osal_pr_err("sigaction SIGTERM failed");
        return -1;
    }

    while(1) {
        osal_msleep(1000);
    }

    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return 0;
}
