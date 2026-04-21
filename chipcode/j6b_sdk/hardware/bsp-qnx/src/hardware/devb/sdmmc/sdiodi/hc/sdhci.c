/*
 * $QNXLicenseC:
 * Copyright 2007, 2008, QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <unistd.h>
#include <hw/inout.h>
#include <sys/mman.h>

#include <internal.h>

#ifdef SDIO_HC_SDHCI

//#define SDHCI_DEBUG

#include <sdhci.h>

//#ifdef SDHCI_DEBUG
static int sdhci_reg_dump( sdio_hc_t *hc, const char *func, int line )
{
	sdhci_hc_t		*sdhc;
	uintptr_t		base;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= (sdhci_hc_t *)hc->cs_hdl;
	base	= sdhc->base;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: line %d", func, line );
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: HCTL_VER %x, CAP %x, CAP2 %x, MCCAP %x",
		__FUNCTION__,
		sdhci_in16( base + SDHCI_HCTL_VERSION ),
		sdhci_in32( base + SDHCI_CAP ),
		sdhci_in32( base + SDHCI_CAP2 ),
		sdhci_in32( base + SDHCI_MCCAP ) );

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: SDMA_ARG2 %x, ADMA %x, BLK %x, ARG %x, CMD %x, RSP10 %x, RSP32 %x, RSP54 %x,  RSP76 %x",
		__FUNCTION__,
		sdhci_in32( base + SDHCI_SDMA_ARG2 ),
		sdhci_in32( base + SDHCI_ADMA_ADDRL ),
		sdhci_in32( base + SDHCI_BLK ),
		sdhci_in32( base + SDHCI_ARG ),
		sdhci_in32( base + SDHCI_CMD ),
		sdhci_in32( base + SDHCI_RESP0 ),
		sdhci_in32( base + SDHCI_RESP1 ),
		sdhci_in32( base + SDHCI_RESP2 ),
		sdhci_in32( base + SDHCI_RESP3 ) );

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: PSTATE %x, HCTL %x, HCTL2 %x, SYSCTL %x, STAT %x, IE %x, ISE %x, AC12 %x, ADMAES %x ADMASAL %x",
		__FUNCTION__,
		sdhci_in32( base + SDHCI_PSTATE ),
		sdhci_in32( base + SDHCI_HCTL ),
		sdhci_in16( base + SDHCI_HCTL2 ),
		sdhci_in32( base + SDHCI_SYSCTL ),
		sdhci_in32( base + SDHCI_IS ),
		sdhci_in32( base + SDHCI_IE ),
		sdhci_in32( base + SDHCI_ISE ),
		sdhci_in32( base + SDHCI_AC12 ),
		sdhci_in32( base + SDHCI_ADMA_ES ),
		sdhci_in32( base + SDHCI_ADMA_ADDRL ) );

	return( EOK );
}
//#endif

static int sdhci_waitmask( sdio_hc_t * const hc, const uint32_t reg, const uint32_t mask, const uint32_t val, const uint32_t usec )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		cnt;
	int				stat;
	uint32_t		rval;
	uint32_t		iter;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	stat	= ETIMEDOUT;
	rval	= 0;

		// fast poll for 1ms - 1us intervals
	for( cnt = min( usec, 1000U ); cnt; cnt-- ) {
		rval = sdhci_in32( base + reg );
		if( ( rval & mask ) == val ) {
			stat = EOK;
			break;
		}
		nanospin_ns( 1000L );
	}

	if( ( usec > 1000U ) && ( stat != 0) ) {
		iter	= usec / 1000U;
		for( cnt = iter; cnt; cnt-- ) {
			rval = sdhci_in32( base + reg );
			if( ( rval & mask ) == val ) {
				stat = EOK;
				break;
			}
			delay( 1 );
		}
	}

#ifdef SDHCI_DEBUG
	if( !cnt ) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: reg %x, mask %x, val %x, rval %x", __FUNCTION__, reg, mask, val, sdhci_in32( base + reg ) );
	}
#endif

	return( stat );
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int sdhci_reset( sdio_hc_t * const hc, const uint32_t rst )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		sctl;
	int				status;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  rst %x", __FUNCTION__, rst );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;

	sctl	= sdhci_in32( base + SDHCI_SYSCTL );

	// wait up to 100 ms for reset to complete
	sdhci_out32( base + SDHCI_SYSCTL, sctl | rst );
#ifdef SDIO_HC_SC1810X
	/*
	 * Clear reset bits: On Socionext SC1810A EVB board,
	 * the Reset register bits are unable to get cleared automatically.
	 * Need to manually clear them after issuing reset.
	 */
    delay( 1 );
    sdhci_out32( base + SDHCI_SYSCTL, sctl );
#endif
    status = sdhci_waitmask( hc, SDHCI_SYSCTL, rst, 0, 100000 );

	if( status ) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  timeout", __FUNCTION__ );
	}

#ifdef SDIO_HC_TEGRA
	tegra_reset_all(hc, rst);
#endif

	if( ( sdhc->flags & SF_ICE_PERSIST ) != 0U ) {
		if( rst & SDHCI_SYSCTL_SRA ) {
			/* For SDHCI cadence ip that need a 1ms delay, to ensure SD Card has been reset properly */
			delay( 1 );
			sdhci_out32( base + SDHCI_SYSCTL, SDHCI_SYSCTL_ICE) ;
			if( sdhci_waitmask( hc, SDHCI_SYSCTL, SDHCI_SYSCTL_ICS, SDHCI_SYSCTL_ICS, 20000 ) != EOK ) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  wait ics timeout......", __FUNCTION__ );
			}
		}
	}

	return( status );
}

static int sdhci_pio_xfer( sdio_hc_t * const hc, sdio_cmd_t const * const cmd )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	int				msk;
	uint32_t		len;
	uint32_t		blksz;
	uint8_t			*addr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	msk		= (( cmd->flags & SCF_DIR_IN ) != 0U ) ? SDHCI_PSTATE_BRE : SDHCI_PSTATE_BWE;

	while( ( sdhci_in32( base + SDHCI_PSTATE ) & (uint32_t)msk ) ) {
		blksz	= cmd->blksz;
		while( blksz ) {
			if( sdio_sg_nxt( hc, &addr, &len, blksz ) ) {
				break;
			}
			blksz	-= len;
			len		/= 4U;
			if( ( cmd->flags & SCF_DIR_IN ) ) {
				sdhci_in32s( addr, len, base + SDHCI_DATA );
			}
			else {
				sdhci_out32s( addr, len, base + SDHCI_DATA );
			}
		}
	}
	return( EOK );
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static int sdhci_intr_event( sdio_hc_t * const hc )
{
	sdhci_hc_t		const *sdhc;
	sdio_cmd_t		*cmd;
	uint32_t		sts;
	uint32_t		cs;
	uint32_t		idx;
	uint32_t		rsp;
	uint8_t			rbyte;
	uintptr_t		base;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	cs		= CS_CMD_INPROG;

#ifdef SDHCI_DEBUG
//	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  is 0x%x, ie 0x%x", __FUNCTION__, sdhci_in32( base + SDHCI_IS ), sdhci_in32( base + SDHCI_IE ) );
//	sdhci_reg_dump( hc, __FUNCTION__, __LINE__ );
#endif

#if !defined(__ARM__) && !defined(__aarch64__)
	if( !( sdhci_in16( base + SDHCI_SLOT_IS ) & ( 1 << hc->slot ) ) ) {
		return( EOK );
	}
#endif

	sts = sdhci_in32( base + SDHCI_IS );
#if 1
	if( ( sts & SDHCI_INTR_ERRI ) ) {			// Check of errors
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: SDMMC_INT_ERR : is 0x%x, ie 0x%x", __FUNCTION__, sdhci_in32( base + SDHCI_IS ), sdhci_in32( base + SDHCI_IE ) );
		sdhci_reg_dump( hc, __FUNCTION__, __LINE__ );
	}
	if( ( sts & SDHCI_INTR_ADMAE ) ) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  ADMA ERROR 0x%x :%x :%x", __FUNCTION__,
						sdhci_in32( base + SDHCI_ADMA_ES ), sdhci_in32( base + SDHCI_ADMA_ADDRL ), sdhci_in32(base + SDHCI_ADMA_ADDRH ) );
	}
#endif

	if( sts == 0U ) {					// shared interrupt
		return( EOK );
	}

	sts &= sdhci_in32( base + SDHCI_IE ) | SDHCI_INTR_ERRI;
	sdhci_out32( base + SDHCI_IS, sts );

	if( ( sts & ( SDHCI_INTR_CINS | SDHCI_INTR_CREM ) ) ) {
		sdio_hc_event( hc, HC_EV_CD );
	}

	if( ( sts & ( SDCHI_INTR_RETUNE ) ) ) {
		sdio_hc_event( hc, HC_EV_TUNE );
	}

	cmd = hc->wspc.cmd;
	if( cmd == NULL ) {
		return( EOK );
	}

	if( ( sts & SDHCI_INTR_ERRI ) ) {			// Check of errors
//		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: error! interrupt status 0x%x", __FUNCTION__, sts );
	sdhci_reg_dump( hc, __FUNCTION__, __LINE__ );
		if( sts & SDHCI_INTR_DTO ) {
			cs = CS_DATA_TO_ERR;
		}
		if( sts & SDHCI_INTR_DCRC ) {
			cs = CS_DATA_CRC_ERR;
		}
		if( sts & SDHCI_INTR_DEB ) {
			cs = CS_DATA_END_ERR;
		}
		if( sts & SDHCI_INTR_CTO ) {
			cs = CS_CMD_TO_ERR;
		}
		if( sts & SDHCI_INTR_CCRC ) {
			cs = CS_CMD_CRC_ERR;
		}
		if( sts & SDHCI_INTR_CEB ) {
			cs = CS_CMD_END_ERR;
		}
		if( sts & SDHCI_INTR_CIE ) {
			cs = CS_CMD_IDX_ERR;
		}
		if( sts & SDHCI_INTR_ADMAE ) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  ADMA ES 0x%x", __FUNCTION__, sdhci_in32( base + SDHCI_ADMA_ES ) );
			cs = CS_DATA_TO_ERR;
{
	sdhci_adma64_t		*adma = sdhc->adma;
	while (adma != NULL) {
		if( ( sdhc->flags & SF_V4_MODE ) ) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ADMA64_V4 attr x%x, len %x, addrlo %x addrhi %x, reserved %x", __FUNCTION__,
				adma->attr, adma->len, adma->addr_lo, adma->addr_hi, ((sdhci_v4_adma64_t *)adma)->reserved );
			if( ( adma->attr & SDHCI_ADMA2_END ) != 0U ) break;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
			adma = (sdhci_adma64_t *)( (uintptr_t)adma + sizeof( sdhci_v4_adma64_t ) );
		} else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ADAM64 attr x%x, len %x, addrlo %x addrhi %x", __FUNCTION__,
				adma->attr, adma->len, adma->addr_lo, adma->addr_hi );
			if( ( adma->attr & SDHCI_ADMA2_END ) != 0U ) break;
			adma++;
		}
	}
}
		}
		if( sts & SDHCI_INTR_ACE ) {
//			sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s:  is 0x%x, ac12 0x%x", __FUNCTION__, sdhci_in32( base + SDHCI_IS ), sdhci_in32( base + SDHCI_AC12 ) );
			cs = CS_DATA_TO_ERR;
		}
		if( cs == 0U ) {
			cs = CS_CMD_CMP_ERR;
		}
		sdhci_reset( hc, SDHCI_SYSCTL_SRD );
		sdhci_reset( hc, SDHCI_SYSCTL_SRC );
	}
	else {
		if( ( sts & SDHCI_INTR_CC ) ) {
			if( ( cmd->flags & SCF_RSP_136 ) ) {
					// CRC is not included in the response reg, left
					// shift 8 bits to match the 128 CID/CSD structure
				rbyte = 0;
				for( idx = 0; idx < 4U; idx++ ) {
					rsp				= sdhci_in32( base + SDHCI_RESP0 + idx * 4U );
					cmd->rsp[3U - idx] = (rsp << 8) + rbyte;
					rbyte			= (uint8_t)(rsp >> 24);
				}
			}
			else if( ( cmd->flags & SCF_RSP_PRESENT ) ) {
				cmd->rsp[0] = sdhci_in32( base + SDHCI_RESP0 );
			}
			else {
				// nothing
			}
			cs = CS_CMD_CMP;
		}

		if( ( sts & SDHCI_INTR_TC ) ) {
			cs = CS_CMD_CMP;
			cmd->rsp[0] = sdhci_in32( base + SDHCI_RESP0 );
		}
		else if( ( sts & SDHCI_INTR_DMA ) ) {	// restart on dma boundary
			sdhci_out32( base + SDHCI_SDMA_ARG2, sdhci_in32( base + SDHCI_SDMA_ARG2 ) );
		}
		else {
			// nothing
		}

		if( ( sts & ( SDHCI_INTR_BWR | SDHCI_INTR_BRR ) ) ) {
			if( ( cmd->opcode == SD_SEND_TUNING_BLOCK ) ||
					( cmd->opcode == MMC_SEND_TUNING_BLOCK ) ) {
				cs = CS_CMD_CMP;
			}
			else {
				cs = (uint32_t)sdhci_pio_xfer( hc, cmd );
			}
		}
	}

	if( ( sts & SDHCI_INTR_CREM ) ) {
		cs = CS_CARD_REMOVED;
	}

	if( cs != CS_CMD_INPROG ) {
		sdio_cmd_cmplt( hc, cmd, cs );
	}

	return( EOK );
}

static int sdhci_event( sdio_hc_t * const hc, sdio_event_t * const ev )
{
	int		status;

	switch( ev->code ) {
		case HC_EV_INTR:
			status = sdhci_intr_event( hc );
			InterruptUnmask( hc->cfg.irq[0], hc->hc_iid );
			break;

		default:
#ifdef BS_EVENT
			status = bs_event( hc, ev );
#else
			status = ENOTSUP;
#endif
			break;
	}

	return( status );
}

static int sdhci_adma_setup( sdio_hc_t *hc, sdio_cmd_t * const cmd )
{
	sdhci_hc_t			*sdhc;
	sdhci_adma64_t		*adma;
	sdio_sge_t			*sgp;
	uint32_t			sgc;
	uint32_t			sgi;
	uint32_t			acnt;
	uint32_t			alen;
	uint32_t			sg_count;
	uint32_t			desc_sz;
	paddr64_t			paddr;
	sdio_hc_cfg_t		*cfg;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cfg		= &hc->cfg;
	sdhc	= hc->cs_hdl;
	adma	= sdhc->adma;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ", __FUNCTION__ );
#endif

	sgc = cmd->sgc;
	sgp = cmd->sgl;

	if( ( cmd->flags & SCF_DATA_PHYS ) == 0U ) {
		sdio_vtop_sg( sgp, sdhc->sgl, (int)sgc, cmd->mhdl );
		sgp = sdhc->sgl;
	}

	desc_sz = (uint32_t)sizeof( sdhci_adma32_t );
	if( ( sdhc->flags & SF_USE_ADMA64 ) ) {
		desc_sz = (uint32_t)SDHCI_ADMA2_64_DESC_SZ( sdhc );
	}

	acnt = 0;
	for( sgi = 0; sgi < sgc; sgi++ ) {
		paddr		= sgp->sg_address + cfg->bmstr_xlat;
		sg_count	= sgp->sg_count;
		while( sg_count ) {
			alen			= min( sg_count, SDHCI_ADMA2_MAX_XFER );
			adma->attr		= SDHCI_ADMA2_VALID | SDHCI_ADMA2_TRAN;
			adma->addr_lo	= (uint32_t)paddr;
			adma->len		= (uint16_t)alen;
			if( ( sdhc->flags & SF_USE_ADMA64 ) ) {
				adma->addr_hi = (uint32_t)(paddr >> 32);
				if( ( sdhc->flags & SF_V4_MODE ) ) {
					((sdhci_v4_adma64_t *)adma)->reserved = 0; /* SBZ */
				}
			}
			sg_count	-= alen;
			paddr		+= alen;

			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
			adma = (sdhci_adma64_t *)( (uintptr_t)adma + desc_sz );
			if( ++acnt > ADMA_DESC_MAX ) {
				return( ENOTSUP );
			}
		}
		sgp++;
	}

#if 1
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	adma = (sdhci_adma64_t *)( (uintptr_t)adma - desc_sz );
	adma->attr |= SDHCI_ADMA2_END;
#else
	adma->attr = SDHCI_ADMA2_END | SDHCI_ADMA2_VALID | SDHCI_ADMA2_NOP;
	adma->addr_lo	= 0;
	adma->addr_hi	= 0;
	adma->len		= 0;
#endif

	__cpu_membarrier();

	sdhci_out32( sdhc->base + SDHCI_ADMA_ADDRL, (uint32_t)(sdhc->admap + cfg->bmstr_xlat) );
	if( ( sdhc->flags & SF_USE_ADMA64 ) ) {
		sdhci_out32( sdhc->base + SDHCI_ADMA_ADDRH, (uint32_t)((sdhc->admap + cfg->bmstr_xlat) >> 32) );
	}

	return( EOK );
}

static int sdhci_sdma_setup( sdio_hc_t * const hc, sdio_cmd_t * const cmd )
{
	sdhci_hc_t		*sdhc;
	sdio_sge_t		*sgp;
	uint32_t		sgc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ", __FUNCTION__ );
#endif

	sgc = cmd->sgc;
	sgp = cmd->sgl;

	if( ( cmd->flags & SCF_DATA_PHYS ) == 0U ) {
		sdio_vtop_sg( sgp, sdhc->sgl, (int)sgc, cmd->mhdl );
		sgp = sdhc->sgl;
	}

	sdhci_out32( sdhc->base + SDHCI_SDMA_ARG2, (uint32_t)sgp->sg_address );

	return( EOK );
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static int sdhci_xfer_setup( sdio_hc_t * const hc, sdio_cmd_t * const cmd,
								uint32_t *command, uint32_t *imask )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		hctl;
	uint16_t		hctl2;
	int				status;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc		= hc->cs_hdl;
	status		= EOK;
	base		= sdhc->base;
	hctl		= sdhci_in32( base + SDHCI_HCTL ) & ~SDHCI_HCTL_DMA_MSK;
	hctl2		= sdhci_in16( base + SDHCI_HCTL2 );
	*command	|= (( cmd->flags & SCF_DIR_IN ) != 0U) ? ( SDHCI_CMD_DP | SDHCI_CMD_DDIR ) : SDHCI_CMD_DP;
	*imask		|= SDHCI_INTR_TC | SDHCI_INTR_DTO | SDHCI_INTR_DCRC | SDHCI_INTR_DEB;

	status = sdio_sg_start( hc, cmd->sgl, cmd->sgc );

	if( ( cmd->sgc != 0U ) && (( hc->caps & HC_CAP_DMA ) != 0U) ) {
		if( ( sdhc->flags & SF_USE_ADMA ) ) {
			status = sdhci_adma_setup( hc, cmd );
			if( status == EOK ) {
				if( sdhc->flags & SF_V4_MODE ) {
					hctl	|= SDHCI_HCTL_ADMA2;
					hctl2	|= SDHCI_HCTL2_V4_MODE;
					hctl2	&= (uint16_t)~SDHCI_HCTL2_64BIT_ADDR;
					if( sdhc->flags & SF_USE_ADMA64 ) {
						hctl2 |= SDHCI_HCTL2_64BIT_ADDR;
					}
				} else {
					hctl	|= (( sdhc->flags & SF_USE_ADMA64 ) != 0U) ? SDHCI_HCTL_ADMA64 : SDHCI_HCTL_ADMA32;
				}
				*command	|= SDHCI_CMD_DE;
			}
		}
		else {
			status = sdhci_sdma_setup( hc, cmd );
			if( status == EOK ) {
				hctl		|= SDHCI_HCTL_SDMA;
				*command	|= SDHCI_CMD_DE;
			}
		}
	}

	if( (status != 0) || (( hc->caps & HC_CAP_DMA ) == 0U) ) {	// use PIO
		if( ( cmd->flags & SCF_DATA_PHYS ) ) {
			return( status );
		}
		status = EOK;
		*imask |= ((( cmd->flags & SCF_DIR_IN ) != 0U) ? SDHCI_INTR_BRR : SDHCI_INTR_BWR);
	}

	if( cmd->blks > 1U ) {
		*command |= SDHCI_CMD_MBS | SDHCI_CMD_BCE;
		if( (( hc->caps & HC_CAP_ACMD23 ) != 0U) && (( cmd->flags & SCF_SBC ) != 0U) ) {
			*command |= SDHCI_CMD_ACMD23;
			sdhci_out32( base + SDHCI_SDMA_ARG2, cmd->blks );
		}
		else if( ( hc->caps & HC_CAP_ACMD12 ) != 0U) {
			*command |= SDHCI_CMD_ACMD12;
		}
		else {
			// nothing
		}
	}

	sdhci_out32( base + SDHCI_HCTL, hctl );

	if( ( ( sdhc->flags & SF_V4_MODE ) != 0U ) && ( ( sdhc->flags & SF_USE_SDMA ) == 0U ) ) {
		sdhci_out16( base + SDHCI_HCTL2, hctl2 );
		sdhci_out32( base + SDHCI_32BIT_BLK_CNT, cmd->blks );
		if( ( sdhc->flags & SF_USE_BLKCNT16 ) == 0U ) {
			sdhci_out32( base + SDHCI_BLK, cmd->blksz );
		}
		else {
			sdhci_out32( base + SDHCI_BLK, cmd->blksz | SDHCI_BLK_SDMA_BOUNDARY_512K |
				( cmd->blks << SDHCI_BLK_BLKCNT_SHIFT ) );
		}
	}
    else {
		*imask |= SDHCI_INTR_DMA;
		sdhci_out32( base + SDHCI_BLK, cmd->blksz | SDHCI_BLK_SDMA_BOUNDARY_512K |
				( cmd->blks << SDHCI_BLK_BLKCNT_SHIFT ) );
	}

	return( status );
}

static int sdhci_cmd( sdio_hc_t * const hc, sdio_cmd_t * const cmd )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		pmask;
	uint32_t		imask;
	int				status;
	uint32_t		command;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	imask	= SDHCI_INTR_DFLTS;

#ifndef BS_GPIO_INS_RMV
	if( (( hc->caps & HC_CAP_SLOT_TYPE_EMBEDDED ) == 0U) ) {
		imask	|= SDHCI_INTR_CINS | SDHCI_INTR_CREM;
	}
#endif

	pmask	= SDHCI_PSTATE_CMDI;
	command	= cmd->opcode << 24;

	sdhci_out32( base + SDHCI_IS, SDHCI_INTR_CLR_MSK );	// Clear Status

	if( cmd->opcode == MMC_STOP_TRANSMISSION ) {
		command |= SDHCI_CMD_TYPE_CMD12;
	}

	if( ( cmd->flags & SCF_DATA_MSK ) ) {
		pmask |= SDHCI_PSTATE_DATI;
		status = sdhci_xfer_setup( hc, cmd, &command, &imask );
		if( status != EOK ) {
			return( status );
		}
	}
	else {
		imask |= SDHCI_INTR_CC;						// Enable command complete intr
	}

	if( ( cmd->flags & SCF_RSP_PRESENT ) ) {
		if( ( cmd->flags & SCF_RSP_136 ) ) {
			command |= SDHCI_CMD_RSP_TYPE_136;
		}
		else if( ( cmd->flags & SCF_RSP_BUSY ) ) {	// Response with busy check
			command |= SDHCI_CMD_RSP_TYPE_48b;
		}
		else {
			command |= SDHCI_CMD_RSP_TYPE_48;
		}

		if( ( cmd->flags & SCF_RSP_OPCODE ) ) {		// Index check
			command |= SDHCI_CMD_CICE;
		}

		if( ( cmd->flags & SCF_RSP_CRC ) ) {		// CRC check
			command |= SDHCI_CMD_CCCE;
		}
	}

	status = sdhci_waitmask( hc, SDHCI_PSTATE, pmask, 0, 100000 );
	if( status ) {
		return( status );
	}

	sdhci_out32( base + SDHCI_IE,  imask );
	sdhci_out32( base + SDHCI_ARG, cmd->arg );
	sdhci_out32( base + SDHCI_CMD, command );

	return( EOK );
}

static int sdhci_abort( sdio_hc_t * const hc, sdio_cmd_t * const cmd )
{
	return( EOK );
}

static int sdhci_pwr( sdio_hc_t * const hc, const uint32_t vdd )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		hctl;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: vdd 0x%x", __FUNCTION__, vdd );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;

		// disable interrupts
	sdhci_out32( base + SDHCI_IE, 0 );

	if( (hc->vdd == 0U) || (vdd == 0U) ) {			// reset core
		sdhci_reset( hc, SDHCI_SYSCTL_SRC );
		sdhci_reset( hc, SDHCI_SYSCTL_SRD );
		sdhci_reset( hc, SDHCI_SYSCTL_SRA );
		sdhci_out32( base + SDHCI_ISE, SDHCI_INTR_ALL );
	}

	if( vdd ) {
		hctl = sdhci_in32( base + SDHCI_HCTL ) & ~SDHCI_HCTL_SDVS_MSK;
		switch( vdd ) {
			case OCR_VDD_17_195:
				hctl |= SDHCI_HCTL_SDVS1V8;
				break;

			case OCR_VDD_30_31:
			case OCR_VDD_29_30:
				hctl |= SDHCI_HCTL_SDVS3V0;
				break;

			case OCR_VDD_33_34:
			case OCR_VDD_32_33:
				hctl |= SDHCI_HCTL_SDVS3V3;
				break;

			default:
				return( EINVAL );
		}

		sdhci_out32( base + SDHCI_HCTL, hctl );
		sdhci_out32( base + SDHCI_HCTL, hctl | SDHCI_HCTL_SDBP );
		sdhci_waitmask( hc, SDHCI_HCTL, SDHCI_HCTL_SDBP, SDHCI_HCTL_SDBP, 10000 );
//		delay( 10 );
	}
	else {
		sdhci_out32( base + SDHCI_HCTL, 0 );
	}

#ifndef BS_GPIO_INS_RMV
	if( ( hc->caps & HC_CAP_SLOT_TYPE_EMBEDDED ) == 0U ) {
		sdhci_out32( base + SDHCI_IE, SDHCI_INTR_CINS | SDHCI_INTR_CREM );
	}
#endif

	hc->vdd = vdd;

	return( EOK );
}

static int sdhci_bus_mode( sdio_hc_t *hc, const uint32_t bus_mode )
{
#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: bus_mode %d", __FUNCTION__, bus_mode );
#endif

	hc->bus_mode = bus_mode;

	return( EOK );
}

static int sdhci_bus_width( sdio_hc_t *hc, const uint32_t width )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint8_t		hctl;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: width %d", __FUNCTION__, width );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	hctl	= sdhci_in8( base + SDHCI_HCTL ) & (uint8_t)~SDHCI_HCTL_DTW4;
	hctl	&= ~( ( hc->version != 0U ) ? SDHCI_HCTL_BW8 : SDHCI_HCTL_MMC8 );

	switch( width ) {
		case BUS_WIDTH_8:
			hctl |= ( ( hc->version != 0U ) ? SDHCI_HCTL_BW8 : SDHCI_HCTL_MMC8 );
			break;

		case BUS_WIDTH_4:
			hctl |= SDHCI_HCTL_DTW4;
			break;

		case BUS_WIDTH_1:
		default:
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
	}

	sdhci_out8( base + SDHCI_HCTL, hctl );

	hc->bus_width = width;

	return( EOK );
}

static int sdhci_clk( sdio_hc_t *hc, const uint32_t clk_in )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		sctl;
	uint32_t		clkd;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: clk_in %d", __FUNCTION__, clk_in );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	clkd	= 0;
	sctl	= sdhci_in32( base + SDHCI_SYSCTL );

	if ( ( sdhc->flags & SF_ICE_PERSIST ) != 0U ) {
		// stop clock except for ICE
		sctl &= ~(SDHCI_SYSCTL_CEN | SDHCI_SYSCTL_DTO_MSK |
			SDHCI_SYSCTL_CGS_PROG | SDHCI_SYSCTL_SDCLKFS_MSK);
	} else {
		// stop clock
		sctl &= ~(SDHCI_SYSCTL_ICE | SDHCI_SYSCTL_CEN | SDHCI_SYSCTL_DTO_MSK |
			SDHCI_SYSCTL_CGS_PROG | SDHCI_SYSCTL_SDCLKFS_MSK);
	}

	sctl |= SDHCI_SYSCTL_DTO_MAX;
	sdhci_out32( base + SDHCI_SYSCTL, sctl | SDHCI_SYSCTL_SRC | SDHCI_SYSCTL_SRD );

	if( hc->version >= SDHCI_SPEC_VER_3 ) {
		if( sdhc->clk_mul ) {
			if( ( sdhci_in16( base + SDHCI_HCTL2 ) & SDHCI_HCTL2_PRESET_VAL ) == 0U ) {
				for( clkd = 1; clkd < 1024U; clkd++ ) {
					if( ( hc->clk_max / clkd ) <= clk_in ) {
						break;
					}
				}
				sctl |= SDHCI_SYSCTL_CGS_PROG;
				clkd--;
			}
		}
		else {
				// 10 bit Divided Clock Mode
			for( clkd = 2; clkd < SDHCI_CLK_MAX_DIV_SPEC_VER_3; clkd += 2U ) {
				if( ( hc->clk_max / clkd ) <= clk_in ) {
					break;
				}
			}
			if( hc->clk_max <= clk_in ) {
				clkd = 1;
			}
			clkd >>= 1;
		}
	}
	else {
			// 8 bit Divided Clock Mode
		for( clkd = 1; clkd < SDHCI_CLK_MAX_DIV_SPEC_VER_2; clkd *= 2U ) {
			if( ( hc->clk_max / clkd ) <= clk_in ) {
				break;
			}
		}
		clkd >>= 1;
	}

		// enable internal clock
	sctl |= SDHCI_SYSCTL_CLK( clkd ) | SDHCI_SYSCTL_ICE;
	sdhci_out32( base + SDHCI_SYSCTL, sctl );

		// wait for clock to stabilize
	sdhci_waitmask( hc, SDHCI_SYSCTL, SDHCI_SYSCTL_ICS, SDHCI_SYSCTL_ICS, 10000 );

		// enable clock to the card
	sdhci_out32( base + SDHCI_SYSCTL, sctl | SDHCI_SYSCTL_CEN );

	delay(1);

	hc->clk = clk_in;

		// On some boards, the clocks may not actually have stabilized as we think they have
	usleep(1000);
	return( EOK );
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static int sdhci_timing( sdio_hc_t *hc, const uint32_t timing )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		hctl;
	uint16_t		hctl2;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: timing %d", __FUNCTION__, timing );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	hctl	= sdhci_in32( base + SDHCI_HCTL ) & ~SDHCI_HCTL_HSE;
	hctl2	= 0;

	if( hc->version >= SDHCI_SPEC_VER_3 ) {
		hctl2	= (uint16_t)(sdhci_in16( base + SDHCI_HCTL2 ) & ~SDHCI_HCTL2_MODE_MSK);
	}

	switch( timing ) {
		case TIMING_HS400:
			hctl |= SDHCI_HCTL_HSE;
			hctl2 |= SDHCI_HCTL2_MODE_HS400;
			break;

		case TIMING_HS200:
			hctl |= SDHCI_HCTL_HSE;
			hctl2 |= SDHCI_HCTL2_MODE_HS200;
			break;

		case TIMING_SDR104:
			hctl |= SDHCI_HCTL_HSE;
			hctl2 |= SDHCI_HCTL2_MODE_SDR104;
			break;

		case TIMING_SDR50:
			hctl |= SDHCI_HCTL_HSE;
			hctl2 |= SDHCI_HCTL2_MODE_SDR50;
			break;

		case TIMING_SDR25:
			hctl |= SDHCI_HCTL_HSE;
			hctl2 |= SDHCI_HCTL2_MODE_SDR25;
			break;

		case TIMING_SDR12:
			hctl |= SDHCI_HCTL_HSE;
			break;

		case TIMING_DDR50:
			hctl |= SDHCI_HCTL_HSE;
			hctl2 |= SDHCI_HCTL2_MODE_DDR50;
			break;

		case TIMING_HS:
			hctl |= SDHCI_HCTL_HSE;
			break;

		case TIMING_LS:
			break;

		default:
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
	}

	if( hc->version >= SDHCI_SPEC_VER_3 ) {
			// check for preset value enable and disble clock
		if( ( hctl2 & SDHCI_HCTL2_PRESET_VAL ) ) {
			sdhci_out32( base + SDHCI_SYSCTL, sdhci_in32( base + SDHCI_SYSCTL ) & ~SDHCI_SYSCTL_CEN );
		}

		sdhci_out32( base + SDHCI_HCTL, hctl );
		sdhci_out16( base + SDHCI_HCTL2, hctl2 );

		if( ( hctl2 & SDHCI_HCTL2_PRESET_VAL ) ) {
			sdhci_clk( hc, hc->clk );
		}
	}
	else {
		sdhci_out32( base + SDHCI_HCTL, hctl );
	}

	hc->timing = timing;

	return( EOK );
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static int sdhci_signal_voltage( sdio_hc_t *hc, const uint32_t signal_voltage )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		sctl;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: signal_voltage %d", __FUNCTION__, signal_voltage );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;

	if( hc->version < SDHCI_SPEC_VER_3 ) {
		return( EOK );
	}

	if( hc->signal_voltage == signal_voltage ) {
		if( signal_voltage == SIGNAL_VOLTAGE_3_3 ) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_INFO, 1, 1, "%s: voltage already 3.3V", __FUNCTION__ );
		}
		else if( signal_voltage == SIGNAL_VOLTAGE_1_8 ) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_INFO, 1, 1, "%s: voltage already 1.8V", __FUNCTION__ );
		}
		else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		    sdio_slogf( _SLOGC_SDIODI, _SLOG_INFO, 1, 1, "%s: voltage already: %u, return EOK", __FUNCTION__, signal_voltage );
		}
		return( EOK );
	}

	if( signal_voltage == SIGNAL_VOLTAGE_3_3 ) {
		sdhci_out16( base + SDHCI_HCTL2, (uint16_t)(sdhci_in16( base + SDHCI_HCTL2 ) & ~SDHCI_HCTL2_SIG_1_8V));
		delay( 5 );		// wait for 3.3V regulator to stabilize
		if( ( sdhci_in16( base + SDHCI_HCTL2 ) & SDHCI_HCTL2_SIG_1_8V ) ) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: switch 3.3V failure", __FUNCTION__ );
			return( EIO );
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_INFO, 1, 1, "%s: switch 3.3V OK", __FUNCTION__ );
	}
	else if( signal_voltage == SIGNAL_VOLTAGE_1_8 ) {
			// disable clock
		sctl = sdhci_in32( base + SDHCI_SYSCTL );
		sdhci_out32( base + SDHCI_SYSCTL, sctl & ~SDHCI_SYSCTL_CEN );

			// Check whether DAT[3:0] is 0000
			// The specification has a check for DAT[3:0] == 0000, but doesn't work on some platforms
//		if( !( sdhci_in32( base + SDHCI_PSTATE ) & SDHCI_PSTATE_DLSL_MSK ) || (hc->flags & HC_FLAG_DEV_MMC) ) {
			sdhci_out16( base + SDHCI_HCTL2, sdhci_in16( base + SDHCI_HCTL2 ) | SDHCI_HCTL2_SIG_1_8V );

			delay( 5 );

			if( ( sdhci_in16( base + SDHCI_HCTL2 ) & SDHCI_HCTL2_SIG_1_8V ) ) {
				sdhci_out32( base + SDHCI_SYSCTL, sctl );	// re-enable clock

				delay( 1 );
#ifdef SDIO_HC_TEGRA
				/* DAT[3:0] level doesn't change on Tegra SOC */
				hc->signal_voltage = signal_voltage;
				return( EOK );
#endif
					// If DAT[3:0] level is 1111b, then the switch succeeded
				if( ( ( sdhci_in32( base + SDHCI_PSTATE ) & SDHCI_PSTATE_DLSL_MSK ) == SDHCI_PSTATE_DLSL_MSK ) || ((hc->flags & HC_FLAG_DEV_MMC) != 0U) ) {
					hc->signal_voltage = signal_voltage;
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					sdio_slogf( _SLOGC_SDIODI, _SLOG_INFO, 1, 1, "%s: switch 1.8V OK", __FUNCTION__ );
					return( EOK );
				}
			}
//		}

			// voltage switch failed, cycle power
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: switch 1.8V failure", __FUNCTION__ );

		sdhci_out32( base + SDHCI_HCTL, sdhci_in32( base + SDHCI_HCTL ) & ~SDHCI_HCTL_SDBP );
		delay( 1 );
		sdhci_out32( base + SDHCI_HCTL, sdhci_in32( base + SDHCI_HCTL ) | SDHCI_HCTL_SDBP );
		return( EIO );
	}
	else {
		// nothing
	}

	hc->signal_voltage = signal_voltage;

	return( EOK );
}

static int sdhci_drv_type( sdio_hc_t *hc, const uint32_t type )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint16_t		hctl2;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: type %d", __FUNCTION__, type );
#endif

	if( hc->version < SDHCI_SPEC_VER_3 ) {
		return( EOK );
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	hctl2	= (uint16_t)(sdhci_in16( base + SDHCI_HCTL2 ) & ~SDHCI_HCTL2_DRV_TYPE_MSK);

	if( ( hctl2 & SDHCI_HCTL2_PRESET_VAL ) == 0U ) {
		switch( type ) {
			case DRV_TYPE_A:
				hctl2 |= SDHCI_HCTL2_DRV_TYPE_A;
				break;
			case DRV_TYPE_C:
				hctl2 |= SDHCI_HCTL2_DRV_TYPE_C;
				break;
			case DRV_TYPE_D:
				hctl2 |= SDHCI_HCTL2_DRV_TYPE_D;
				break;
			case DRV_TYPE_B:
			default:
				hctl2 |= SDHCI_HCTL2_DRV_TYPE_B;
				break;
		}

		sdhci_out16( base + SDHCI_HCTL2, hctl2 );
	}

	hc->drv_type = type;

	return( EOK );
}

static int sdhci_tune( sdio_hc_t *hc, const uint32_t op )
{
	sdhci_hc_t			const *sdhc;
	struct sdio_cmd		*cmd;
	uintptr_t			base;
	uint16_t			hctl2;
	int					tlc;
	uint8_t				*rbuf;
	uint32_t			tlen;
	int					status;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ", __FUNCTION__ );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;
	tlen	= ( hc->bus_width == BUS_WIDTH_8 ) ? 128U : 64U;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	rbuf	= alloca(tlen);

	if( hc->version < SDHCI_SPEC_VER_3 ) {
		return( EOK );
	}

	hctl2 = sdhci_in16( base + SDHCI_HCTL2 );

		// return if not HS200 or SDR104, and not SDR50 that requires tuning
	if( ( SDHCI_HCTL2_MODE( hctl2 ) != SDHCI_HCTL2_MODE_SDR104 ) &&
			( SDHCI_HCTL2_MODE( hctl2 ) != SDHCI_HCTL2_MODE_HS200 ) &&
		    ( ( SDHCI_HCTL2_MODE( hctl2 ) == SDHCI_HCTL2_MODE_SDR50 ) &&
		    (( sdhc->flags & SF_TUNE_SDR50 ) == 0U) ) ) {
		return( EOK );
	}

	cmd = sdio_alloc_cmd( );
	if( cmd == NULL ) {
		return( ENOMEM );
	}

	hctl2 |= SDHCI_HCTL2_EXEC_TUNING;

	sdhci_out16( base + SDHCI_HCTL2, hctl2 );

	for( tlc = SDHCI_TUNING_RETRIES; tlc; tlc-- ) {
		cmd->status = CS_CMD_INPROG;
		sdio_setup_cmd( cmd, SCF_CTYPE_ADTC | SCF_RSP_R1, op, 0 );
		sdio_setup_cmd_io( cmd, SCF_DIR_IN, 1, tlen, NULL, 0, NULL );

		status = sdio_issue_cmd( &hc->device, cmd, SDHCI_TUNING_TIMEOUT );
		if( status ) {
			break;
		}

		sdhci_in32s( rbuf, tlen >> 2, base + SDHCI_DATA );

		hctl2 = sdhci_in16( base + SDHCI_HCTL2 );
		if( ( hctl2 & SDHCI_HCTL2_EXEC_TUNING ) == 0U ) {
			break;
		}
	}

	if( ( status != EOK ) || ( ( hctl2 & SDHCI_HCTL2_EXEC_TUNING ) != 0U ) ) {
		hctl2 &= (uint16_t)(~( SDHCI_HCTL2_TUNED_CLK | SDHCI_HCTL2_EXEC_TUNING ));
		sdhci_out16( base + SDHCI_HCTL2, hctl2 );
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, hc->cfg.verbosity, 0, "%s: tuning failure (%d 0x%x)", __FUNCTION__, status, hctl2 );
		status = EIO;
	}

	sdio_free_cmd( cmd );

	return( status );
}

static int sdhci_preset( sdio_hc_t * const hc, const uint32_t enable )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint16_t		hctl2;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ", __FUNCTION__ );
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base	= sdhc->base;

	if( hc->version < SDHCI_SPEC_VER_3 ) {
		return( EOK );
	}

	hctl2	= (uint16_t)(sdhci_in16( base + SDHCI_HCTL2 ) & ~SDHCI_HCTL2_PRESET_VAL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	hctl2	|= ( ( enable == SDIO_TRUE ) ? SDHCI_HCTL2_PRESET_VAL : 0U );
	sdhci_out16( base + SDHCI_HCTL2, hctl2 );

	return( EOK );
}

static int sdhci_cd( sdio_hc_t * const hc )
{
	sdhci_hc_t		const *sdhc;
	uintptr_t		base;
	uint32_t		pstate;
	uint32_t		cstate;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	base  	= sdhc->base;

	if( ( hc->caps & HC_CAP_SLOT_TYPE_EMBEDDED ) ) {
		return( (int)CD_INS );
	}

	cstate	= CD_RMV;
	pstate	= sdhci_in32( base + SDHCI_PSTATE );

	if( ( pstate & SDHCI_PSTATE_CI ) ) {
		if( sdhci_waitmask( hc, SDHCI_PSTATE, SDHCI_CARD_STABLE, SDHCI_CARD_STABLE, 100000 ) == EOK ) {
			cstate  |= CD_INS;
			if( ( pstate & SDHCI_PSTATE_WP ) == 0U ) {
				cstate  |= CD_WP;
			}
		}
	}

	return( (int)cstate );
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int sdhci_dinit( sdio_hc_t * const hc )
{
	sdhci_hc_t	*sdhc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;

	if( sdhc == NULL ) {
		return EOK;
	}

	if( sdhc->base ) {
		sdhci_pwr( hc, 0 );
		sdhci_reset( hc, SDHCI_SYSCTL_SRA );
		if( hc->hc_iid != -1 ) {
			InterruptDetach( hc->hc_iid );
		}
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		munmap_device_memory( (void *)sdhc->base, (size_t)hc->cfg.base_addr_size[0] );
	}

	if( sdhc->adma != NULL ) {
		size_t desc_sz = sizeof( sdhci_adma32_t );

		if( ( sdhc->flags & SF_USE_ADMA64 ) != 0U ) {
			desc_sz = SDHCI_ADMA2_64_DESC_SZ( sdhc );
		}

		sdio_free( sdhc->adma, desc_sz * ADMA_DESC_MAX );
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free( sdhc );

	return( EOK );
}

static int sdhci_hs_args( sdio_hc_t *hc )
{
	sdio_hc_cfg_t	*cfg;
	sdhci_hc_t		*sdhc;
	int				opt;
	int				status;
	char			*value;
	char			*options;
	static char		*opts[] = {
#define SDHCI_OPT_DIS_64BIT		0
		"noadma64",
#define SDHCI_OPT_HS400ES		1
		"hs400es",
#define SDHCI_OPT_HS400			2
		"hs400",
#define SDHCI_OPT_HS200			3
		"hs200",
#define SDHCI_OPT_V4_MODE		4
		"v4",
#define SDHCI_OPT_ICE_PERSIST	5
		"ice_preserve",
#define SDHCI_OPT_BLKCNT16		6
		"blkcnt16",
#define SDHCI_OPT_SDMA			7
		"sdma",
		NULL
	};

	cfg		= &hc->cfg;
	options	= cfg->hsoptions;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	sdhc	= hc->cs_hdl;
	status	= EOK;

	while( ( options != NULL ) && ( *options != '\0' ) && ( status == EOK ) ) {
		opt = sdio_hc_getsubopt( &options, opts, &value );
		if( opt == -1 ) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, hc->cfg.verbosity, 0, "%s: Invalid HS option %s", __FUNCTION__, value );
			status = EINVAL;
			break;
		}

		switch( opt ) {
			case SDHCI_OPT_DIS_64BIT:
				sdhc->flags |= SF_DIS_64BIT;
				break;
			case SDHCI_OPT_HS400ES:
				hc->caps	|= HC_CAP_HS400ES;
				break;
			case SDHCI_OPT_HS400:
				hc->caps	|= HC_CAP_HS400;
				break;
			case SDHCI_OPT_HS200:
				hc->caps	|= HC_CAP_HS200;
				break;
			case SDHCI_OPT_V4_MODE:
				sdhc->flags	|= SF_V4_MODE;
				break;
			case SDHCI_OPT_ICE_PERSIST:
				sdhc->flags	|= SF_ICE_PERSIST;
				break;
			case SDHCI_OPT_BLKCNT16:
				sdhc->flags	|= SF_USE_BLKCNT16;
				break;
			case SDHCI_OPT_SDMA:
				sdhc->flags	|= SF_USE_SDMA;
				break;
			default:
				//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
				break;
		}
#if 1
		sdhc->flags	|= SF_USE_BLKCNT16;
#endif
	}

	return ( status );
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
int sdhci_init( sdio_hc_t *hc )
{
	sdio_hc_cfg_t		*cfg;
	sdhci_hc_t			*sdhc;
	uint32_t			cap;
	uint32_t			cap2;
	uint32_t			mccap;
	uint32_t			cur;
	uintptr_t			base;
	struct sigevent		event;
	uint8_t				desc_sz;
	int					status;

#ifdef SDHCI_DEBUG
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ", __FUNCTION__ );
#endif

	hc->hc_iid			= -1;
	cfg					= &hc->cfg;

//	memcpy( &hc->entry, &sdhci_hc_entry, sizeof( sdio_hc_entry_t ) );
	hc->entry			= (sdio_hc_entry_t) {	.nentries			= SDIO_HC_ENTRY_NFUNCS,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.dinit				= sdhci_dinit,
												.pm					= NULL,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.cmd				= sdhci_cmd,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.abort				= sdhci_abort,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.event				= sdhci_event,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.cd					= sdhci_cd,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.pwr				= sdhci_pwr,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.clk				= sdhci_clk,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.bus_mode			= sdhci_bus_mode,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.bus_width			= sdhci_bus_width,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.timing				= sdhci_timing,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.signal_voltage		= sdhci_signal_voltage,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.drv_type			= sdhci_drv_type,
												.driver_strength	= NULL,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.tune				= sdhci_tune,
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
												.preset				= sdhci_preset
											};

	if( cfg->base_addr[0] == 0U ) {
		return( ENODEV );
	}

	if( cfg->base_addr_size[0] == 0 ) {
		cfg->base_addr_size[0] = SDHCI_SIZE;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	sdhc = calloc( 1, sizeof( sdhci_hc_t ) );
	if( sdhc == NULL ) {
		return( ENOMEM );
	}

    hc->cs_hdl = sdhc;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	base = (uintptr_t)mmap_device_memory( NULL, (size_t)cfg->base_addr_size[0],
			PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED, cfg->base_addr[0] );
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_04
	if( base == (uintptr_t)MAP_FAILED ) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: SDHCI base mmap_device_memory (0x%" PRIx64 "x) %s", __FUNCTION__, cfg->base_addr[0], strerror( errno ) );
		sdhci_dinit( hc );
		return( errno );
	}

	sdhc->base = base;

	status = sdhci_hs_args( hc );			// Parse host specific options
	if( status != EOK ) {
		sdhci_dinit( hc );
		return( status );
	}

	if( hc->version == 0U ) {
		hc->version = (unsigned int)(sdhci_in16( base + SDHCI_HCTL_VERSION )) & SDHCI_SPEC_VER_MSK;
	}

	cap			= sdhci_in32( base + SDHCI_CAP );
	cap2		= ( hc->version >= SDHCI_SPEC_VER_3 ) ? sdhci_in32( base + SDHCI_CAP2 ) : 0U;
	mccap		= sdhci_in32( base + SDHCI_MCCAP );

	hc->clk_max = SDHCI_CAP_BASE_CLK( cap, hc->version );
	hc->clk_min	= hc->clk_max / SDHCI_CLK_MAX_DIV_SPEC_VER_2;

	if( hc->version >= SDHCI_SPEC_VER_3 ) {
		hc->clk_min	= hc->clk_max / SDHCI_CLK_MAX_DIV_SPEC_VER_3;
		hc->caps |= HC_CAP_BW8;
		sdhc->clk_mul = SDHCI_CAP_CLK_MULT( cap2 );
		if( sdhc->clk_mul ) {
			hc->clk_min	= ( hc->clk_max * sdhc->clk_mul ) / 1024U;
			hc->clk_max	= hc->clk_max * sdhc->clk_mul;
		}
	}

	hc->caps	|= HC_CAP_BSY | HC_CAP_BW4 | HC_CAP_CD_WP;
	hc->caps	|= HC_CAP_ACMD12 | HC_CAP_200MA | HC_CAP_DRV_TYPE_B;

	if( ( hc->caps & HC_CAP_SLOT_TYPE_EMBEDDED ) == 0U ) {
		hc->caps |= HC_CAP_CD_INTR;
	}

	if( ( cap & SDHCI_CAP_HS ) ) {
		hc->caps |= HC_CAP_HS;
	}

	if( ( cap & SDHCI_CAP_DMA ) ) {
		hc->caps |= HC_CAP_DMA;
	}

//	if( ( cap2 & SDHCI_CAP_HS200 ) ) {
//		hc->caps	|= HC_CAP_HS200;
//	}

	if( ( cap2 & SDHCI_CAP_SDR104 ) ) {
		hc->caps	|= HC_CAP_SDR104;
	}

	if( ( cap2 & SDHCI_CAP_SDR50 ) ) {
		hc->caps	|= HC_CAP_SDR50 | HC_CAP_SDR25 | HC_CAP_SDR12;
	}

	if( ( cap2 & SDHCI_CAP_DDR50 ) ) {
		hc->caps	|= HC_CAP_DDR50;
	}

	if( ( cap2 & SDHCI_CAP_TUNE_SDR50 ) ) {
		sdhc->flags |= SF_TUNE_SDR50;
	}

	if( ( cap2 & SDHCI_CAP_DRIVE_TYPE_A ) ) {
		hc->caps	|= HC_CAP_DRV_TYPE_A;
	}

	if( ( cap2 & SDHCI_CAP_DRIVE_TYPE_C ) ) {
		hc->caps	|= HC_CAP_DRV_TYPE_C;
	}

	if( ( cap2 & SDHCI_CAP_DRIVE_TYPE_D ) ) {
		hc->caps	|= HC_CAP_DRV_TYPE_D;
	}

	if( ( cap & SDHCI_CAP_S18 ) ) {
		hc->ocr			= OCR_VDD_17_195;
		cur				= SDHCI_MCCAP_180( mccap ) * SDHCI_MCCAP_MULT;

		if( cur >= 150U ) {
			hc->caps	|= HC_CAP_XPC_3_0V;
		}

		if( cur >= 800U ) {
			hc->caps 	|= HC_CAP_800MA;
		}
		else if( cur >= 600U ) {
			hc->caps 	|= HC_CAP_600MA;
		}
		else if( cur >= 400U ) {
			hc->caps 	|= HC_CAP_400MA;
		}
		else {
			hc->caps 	|= HC_CAP_200MA;
		}
	}

	if( ( cap & SDHCI_CAP_S30 ) ) {
		hc->ocr			= OCR_VDD_30_31 | OCR_VDD_29_30;
		if( ( SDHCI_MCCAP_300( mccap ) * SDHCI_MCCAP_MULT ) > 150U ) {
			hc->caps	|= HC_CAP_XPC_3_0V;
		}
	}

	if( ( cap & SDHCI_CAP_S33 ) ) {
		hc->ocr			= OCR_VDD_32_33 | OCR_VDD_33_34;
		if( ( SDHCI_MCCAP_330( mccap ) * SDHCI_MCCAP_MULT ) > 150U ) {
			hc->caps	|= HC_CAP_XPC_3_3V;
		}
	}

	if( SDHCI_CAP_TIMER_COUNT( cap2 ) ) {
    	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        //coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
		hc->tuning_count = 1U << ( SDHCI_CAP_TIMER_COUNT( cap2 ) - 1U );
	}

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	sdhc->tuning_mode = SDHCI_CAP_TUNING_MODE( cap2 );

	hc->caps		|= HC_CAP_SV_3_3V;
	if( hc->version >= SDHCI_SPEC_VER_3 ) {
		hc->caps	|= HC_CAP_SV_1_8V;
	}

		// clear v4 mode flag on unsupported versions ie < 4
	if( hc->version < SDHCI_SPEC_VER_4 ) {
		sdhc->flags &= ~SF_V4_MODE;
	}

	if( ( cap & SDHCI_CAP_DMA ) ) {
		if( ( hc->version >= SDHCI_SPEC_VER_2 ) && ( ( sdhc->flags & SF_USE_SDMA ) ) == 0U ) {
			desc_sz		= (uint8_t)(sizeof( sdhci_adma32_t ));
			if( hc->version >= SDHCI_SPEC_VER_3 ) {
				if( (( cap & SDHCI_CAP_64BIT_ADDR ) != 0U) && (( sdhc->flags & SF_DIS_64BIT ) == 0U) ) {
					sdhc->flags	|= SF_USE_ADMA64;
					hc->caps	|= HC_CAP_DMA64;
					desc_sz		= (uint8_t)(SDHCI_ADMA2_64_DESC_SZ( sdhc ));
				}
				hc->caps	|= HC_CAP_ACMD23;
			}
			hc->cfg.sg_max	= ADMA_DESC_MAX;

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			sdhc->adma = sdio_alloc( (size_t)desc_sz * ADMA_DESC_MAX );
			if( sdhc->adma == NULL ) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: ADMA mmap %s", __FUNCTION__, strerror( errno ) );
				sdhci_dinit( hc );
				return( errno );
			}
			sdhc->flags		|= SF_USE_ADMA;
			sdhc->admap		= sdio_vtop( sdhc->adma );
			if( hc->version >= SDHCI_SPEC_VER_3 ) {
				hc->caps	|= HC_CAP_ACMD23;
			}
		}
		else {
			hc->cfg.sg_max	= 1;
			sdhc->flags		|= SF_USE_SDMA;
		}
	}

	hc->caps	&= cfg->caps;		// reconcile command line options

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	SIGEV_PULSE_INIT( &event, hc->hc_coid, (short)hc->priority, HC_EV_INTR, NULL );
	hc->hc_iid = InterruptAttachEvent( cfg->irq[0], &event, _NTO_INTR_FLAGS_TRK_MSK );
	if( hc->hc_iid == -1 ) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		sdio_slogf( _SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: InterrruptAttachEvent (irq 0x%x) - %s", __FUNCTION__, cfg->irq[0], strerror( errno ) );
		sdhci_dinit( hc );
		return( errno );
	}

	sdhci_pwr( hc, 0 );

	return( EOK );
}

#endif
