/*
 * Copyright (c) 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include <atomic.h>
#include <fcntl.h>
#include <sys/slog2.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <hw/dma.h>
#include "j6e-pdma.h"
#include "slogf.h"

static const uint16_t table_crc16[256U] =
{
	0x0000U, 0x1021U, 0x2042U, 0x3063U, 0x4084U, 0x50A5U, 0x60C6U, 0x70E7U, 0x8108U, 0x9129U, 0xA14AU, 0xB16BU,
	0xC18CU, 0xD1ADU, 0xE1CEU, 0xF1EFU, 0x1231U, 0x0210U, 0x3273U, 0x2252U, 0x52B5U, 0x4294U, 0x72F7U, 0x62D6U,
	0x9339U, 0x8318U, 0xB37BU, 0xA35AU, 0xD3BDU, 0xC39CU, 0xF3FFU, 0xE3DEU, 0x2462U, 0x3443U, 0x0420U, 0x1401U,
	0x64E6U, 0x74C7U, 0x44A4U, 0x5485U, 0xA56AU, 0xB54BU, 0x8528U, 0x9509U, 0xE5EEU, 0xF5CFU, 0xC5ACU, 0xD58DU,
	0x3653U, 0x2672U, 0x1611U, 0x0630U, 0x76D7U, 0x66F6U, 0x5695U, 0x46B4U, 0xB75BU, 0xA77AU, 0x9719U, 0x8738U,
	0xF7DFU, 0xE7FEU, 0xD79DU, 0xC7BCU, 0x48C4U, 0x58E5U, 0x6886U, 0x78A7U, 0x0840U, 0x1861U, 0x2802U, 0x3823U,
	0xC9CCU, 0xD9EDU, 0xE98EU, 0xF9AFU, 0x8948U, 0x9969U, 0xA90AU, 0xB92BU, 0x5AF5U, 0x4AD4U, 0x7AB7U, 0x6A96U,
	0x1A71U, 0x0A50U, 0x3A33U, 0x2A12U, 0xDBFDU, 0xCBDCU, 0xFBBFU, 0xEB9EU, 0x9B79U, 0x8B58U, 0xBB3BU, 0xAB1AU,
	0x6CA6U, 0x7C87U, 0x4CE4U, 0x5CC5U, 0x2C22U, 0x3C03U, 0x0C60U, 0x1C41U, 0xEDAEU, 0xFD8FU, 0xCDECU, 0xDDCDU,
	0xAD2AU, 0xBD0BU, 0x8D68U, 0x9D49U, 0x7E97U, 0x6EB6U, 0x5ED5U, 0x4EF4U, 0x3E13U, 0x2E32U, 0x1E51U, 0x0E70U,
	0xFF9FU, 0xEFBEU, 0xDFDDU, 0xCFFCU, 0xBF1BU, 0xAF3AU, 0x9F59U, 0x8F78U, 0x9188U, 0x81A9U, 0xB1CAU, 0xA1EBU,
	0xD10CU, 0xC12DU, 0xF14EU, 0xE16FU, 0x1080U, 0x00A1U, 0x30C2U, 0x20E3U, 0x5004U, 0x4025U, 0x7046U, 0x6067U,
	0x83B9U, 0x9398U, 0xA3FBU, 0xB3DAU, 0xC33DU, 0xD31CU, 0xE37FU, 0xF35EU, 0x02B1U, 0x1290U, 0x22F3U, 0x32D2U,
	0x4235U, 0x5214U, 0x6277U, 0x7256U, 0xB5EAU, 0xA5CBU, 0x95A8U, 0x8589U, 0xF56EU, 0xE54FU, 0xD52CU, 0xC50DU,
	0x34E2U, 0x24C3U, 0x14A0U, 0x0481U, 0x7466U, 0x6447U, 0x5424U, 0x4405U, 0xA7DBU, 0xB7FAU, 0x8799U, 0x97B8U,
	0xE75FU, 0xF77EU, 0xC71DU, 0xD73CU, 0x26D3U, 0x36F2U, 0x0691U, 0x16B0U, 0x6657U, 0x7676U, 0x4615U, 0x5634U,
	0xD94CU, 0xC96DU, 0xF90EU, 0xE92FU, 0x99C8U, 0x89E9U, 0xB98AU, 0xA9ABU, 0x5844U, 0x4865U, 0x7806U, 0x6827U,
	0x18C0U, 0x08E1U, 0x3882U, 0x28A3U, 0xCB7DU, 0xDB5CU, 0xEB3FU, 0xFB1EU, 0x8BF9U, 0x9BD8U, 0xABBBU, 0xBB9AU,
	0x4A75U, 0x5A54U, 0x6A37U, 0x7A16U, 0x0AF1U, 0x1AD0U, 0x2AB3U, 0x3A92U, 0xFD2EU, 0xED0FU, 0xDD6CU, 0xCD4DU,
	0xBDAAU, 0xAD8BU, 0x9DE8U, 0x8DC9U, 0x7C26U, 0x6C07U, 0x5C64U, 0x4C45U, 0x3CA2U, 0x2C83U, 0x1CE0U, 0x0CC1U,
	0xEF1FU, 0xFF3EU, 0xCF5DU, 0xDF7CU, 0xAF9BU, 0xBFBAU, 0x8FD9U, 0x9FF8U, 0x6E17U, 0x7E36U, 0x4E55U, 0x5E74U,
	0x2E93U, 0x3EB2U, 0x0ED1U, 0x1EF0U
};

uint16_t hb_pdma_chan_crc_axi(uint64_t addr, uint32_t burst_length, uint32_t block_ts)
{
	uint16_t crc_data = 0;
	uint32_t tr_cnt;
	uint32_t trans_index;
	uint64_t addr_tmp;
	uint32_t burst_bit_val;
	uint32_t data_item;
	uint16_t inputval;
	uint8_t * data_ptr;
	int32_t len_idx;

	if (burst_length > 3u) {
		dwc_dma_slogf(SLOG2_ERROR, "%s-%d: burst_length(%d) err\n", __func__, __LINE__, burst_length);
		return 0;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	burst_bit_val = BIT(burst_length);
	data_item = block_ts + 1u;

	tr_cnt =(data_item % (burst_bit_val * (uint32_t)8u) == (uint32_t)0) ? (data_item / (burst_bit_val * (uint32_t)8u)) : (data_item / (burst_bit_val * (uint32_t)8u) + (uint32_t)1);

	for (trans_index = 0u; trans_index < tr_cnt; trans_index++)
	{
		addr_tmp = addr + (uint64_t)trans_index * (uint64_t)burst_bit_val * (uint64_t)8;
		data_ptr = (uint8_t *)(&addr_tmp);
		for (len_idx = 7; len_idx >= 0; len_idx--)
		{
			inputval = (uint16_t)data_ptr[len_idx];
			crc_data ^= (inputval << 8U);
			crc_data = (crc_data << 8U) ^ table_crc16[crc_data >> 8U];
		}
	}

	return crc_data;
}

uint16_t hb_pdma_chan_crc_apb(uint64_t addr, uint32_t addr_fix, uint32_t apb_vld, uint32_t block_ts)
{
	uint16_t crc_data = 0;
	uint32_t tr_cnt;
	uint32_t trans_index;
	uint64_t addr_tmp;
	uint32_t data_item;
	uint32_t addr_step;
	uint8_t * data_ptr;
	uint16_t inputval;
	int32_t len_idx;

	addr_step = apb_vld + 1u;
	data_item = block_ts + 1u;

	tr_cnt =(data_item % addr_step == (uint32_t)0) ? (data_item / addr_step) : (data_item / addr_step + (uint32_t)1);

	for (trans_index = 0u; trans_index < tr_cnt; trans_index++)
	{
		if (addr_fix)
		{
			addr_tmp = addr;
		}
		else
		{
			addr_tmp = addr + (uint64_t)trans_index * (uint64_t)addr_step;
		}
		data_ptr = (uint8_t *)(&addr_tmp);
		for (len_idx = 7; len_idx >= 0; len_idx--)
		{
			inputval = (uint16_t)data_ptr[len_idx];
			crc_data ^= (inputval << 8U);
			crc_data = (crc_data << 8U) ^ table_crc16[crc_data >> 8U];
		}
	}

	return crc_data;
}


/**
 * Hobot Peripheral dma driver disable all interrupt function's
 * @param[in] j6e_chan hobot dma channel handle
 * @return None
 *//*
inline void j6e_pdma_chan_irq_disable_all(struct j6e_pdmac_chan * const j6e_chan)
{
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_INTERRUPT_EN, 0x0);
}
*/
/**
 * Hobot Peripheral dma driver set which interrupt function is enabled
 * @param[in] j6e_chan hobot dma channel handle
 * @param[in] irq_mask interrupt status status
 * @return None
 */
void j6e_pdma_chan_irq_enable_mask(struct j6e_pdmac_chan * const j6e_chan, uint32_t irq_mask)
{
	if (j6e_chan->fifo_timeout > 0u) {
		irq_mask |= PDMA_INT_TIME_OUT;
	}
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_INTERRUPT_EN, irq_mask);
}

/**
 * Hobot Peripheral dma driver clear interrupt status's bit
 * @param[in] j6e_chan hobot dma channel handle
 * @param[in] irq_mask bit mask to clean
 * @return None
 */
void j6e_pdma_chan_irq_clear(struct j6e_pdmac_chan *const j6e_chan, uint32_t irq_mask)
{
	uint32_t val = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((irq_mask & PDMA_INT_ALL_ERR) != 0) {
		val = PDMA_CLR_ALL_ERR;
	}
	irq_mask &= (PDMA_INT_BLK_DONE | PDMA_INT_ALL_BLK_DONE | PDMA_INT_TIME_OUT);
	val |= irq_mask;
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_INTERRUPT_CLR, val);
}

/**
 * Hobot Peripheral dma driver abort channel with readback check
 * @param[in] j6e_chan hobot dma channel handle
 * @return 0 for success, < 0 for failure
 */
int32_t j6e_pdma_chan_abort(struct j6e_pdmac_chan * const j6e_chan)
{
	int32_t ret = 0;
	uint32_t cfg0 = 0;
	uint32_t ctrl = 0;
	int32_t timeout = PDMA_DISABLE_TIMEOUT_CNT;
	uint32_t ex_status = 0;
	ctrl = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CTRL);
	ctrl &= ~(CTL_SH_OR_LLI_VLID);
	//ctrl.bits.shdreg_or_lli_vlid = 0;
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CTRL, ctrl);
	/**< disable chan */
	cfg0 = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CFG0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((cfg0 & CFG0_CH_EN) != 0) {
		cfg0 |= CFG0_CH_DISABLE;
		cfg0 &= ~(CFG0_CH_EN);
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, cfg0);
		do {
			cfg0 = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CFG0);
			ex_status = j6e_dmac_chan_ioread32(j6e_chan, PDMA_INTERRUPT_STATUS);
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			ex_status = ex_status & (uint32_t)PDMA_INT_SEC_ERR;
			if (((cfg0 & CFG0_CH_EN ) == 0u) && (ex_status == 0u)) break;
			delay((uint32_t)PDMA_DISABLE_TIMEOUT_UNIT);
		} while (--timeout > 0);
		if (timeout <= 0) {
			dwc_dma_slogf(SLOG2_ERROR, "BUG: chan_abort wait abort done timeout");
			ret = -1;
		}
	}
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, 0x0);
	return ret;
}

/**
 * Hobot Peripheral dma driver disable channel without readback check
 *
 * @param[in] j6e_chan hobot dma channel handle
 *
 * @return 0 for success, < 0 for failure
 */
int32_t j6e_pdma_chan_disable(struct j6e_pdmac_chan * const j6e_chan)
{
	int32_t ret = 0;
	uint32_t ctrl = 0;
	uint32_t cfg0 = 0;
	int32_t timeout = PDMA_DISABLE_TIMEOUT_CNT;
	ctrl = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CTRL);
	ctrl &= ~(CTL_SH_OR_LLI_VLID);
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CTRL, ctrl);
	cfg0 |= CFG0_CH_DISABLE;
	cfg0 &= ~(CFG0_CH_EN);
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, cfg0);
	cfg0 = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CFG0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((cfg0 & CFG0_CH_EN) != 0) {
		cfg0 |= CFG0_CH_DISABLE;
		cfg0 &= ~(CFG0_CH_EN);
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, cfg0);
		do {	//wait last axi rw done
			cfg0 = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CFG0);
			if((cfg0 & CFG0_CH_EN) == 0u) break;
			delay((uint32_t)PDMA_DISABLE_TIMEOUT_UNIT);
		} while (--timeout > 0) ;
		if (timeout <= 0) {
			dwc_dma_slogf(SLOG2_ERROR, "BUG: chan_disable wait abort done timeout");
			ret = -1;
		}
	}
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, 0x0);
	return ret;
}

/**
 * Hobot Peripheral dma driver enable channel without readback check
 * @param[in] j6e_chan hobot dma channel handle
 * @return void
 */
void j6e_pdma_chan_enable(struct j6e_pdmac_chan *const j6e_chan)
{
	uint32_t ctrl = 0;
	ctrl = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CTRL);
	ctrl |= CTL_SH_OR_LLI_VLID;
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CTRL, ctrl);
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, 1);
}

void j6e_pdma_chan_set_fifo_timeout(struct j6e_pdmac_chan *const j6e_chan,int32_t timeout)
{
	uint32_t val = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	val = (timeout / PDMA_TIME_BASE & 0x3FF) | RX_FLOWCTRL_EN;
	j6e_dmac_chan_iowrite32(j6e_chan,PDMA_CHX_FLOWCTRL_CNT,val);
}

/**
 * Hobot Peripheral dma driver check whether dma channel is enabled
 * It always means one transmission is working
 * @param[in] j6e_chan hobot dma channel handle
 * @return true for enabled, false for disabled
 */
bool j6e_pdma_chan_is_hw_enable(const struct j6e_pdmac_chan *const j6e_chan)
{
	uint32_t cfg0 = 0;
	cfg0 = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CFG0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((cfg0 & CFG0_CH_EN) != 0) {
		return true;
	}
	else {
		return false;
	}
}

/**
 * Hobot Peripheral dma driver set
 * @param[in] params hobot dma channel transfer parameters
 * @param[out] ch_ctrl ch_ctrl vallue
 * @return 0
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t j6e_pdma_chan_set_ctrl(const struct hobot_xfer_params * const params, uint32_t * const ch_ctrl)
{
	uint32_t maxburst = 0;
	maxburst = params->bus_max_burst;
	if ((maxburst > 4u) || (maxburst == 0u)) {
		dwc_dma_slogf(SLOG2_ERROR, "invalid cfg: maxburst=%u, set to default 1 Byte", maxburst);
		maxburst = 1u;
	}
	*ch_ctrl &= ~(CTL_BLOCK_TS_MASK << CTL_BLOCK_TS_SHIFT);
	*ch_ctrl |= (((uint32_t)(params->block_ts - 1UL)) & CTL_BLOCK_TS_MASK) << CTL_BLOCK_TS_SHIFT;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((params->status & HOBOT_DMAC_LLI_LAST) != 0) {
		*ch_ctrl |= CTL_SH_OR_LLI_LAST;
	}
	else {
		*ch_ctrl &= ~(CTL_SH_OR_LLI_LAST);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((params->status & HOBOT_DMAC_LLI_BLKTFR) != 0) {
		*ch_ctrl |= CTL_INT_COMPLETE_BLOCK;
	}
	else {
		*ch_ctrl &= ~(CTL_INT_COMPLETE_BLOCK);
	}
	*ch_ctrl &= ~(CTL_SH_OR_LLI_VLID);
	*ch_ctrl &= ~(CTL_AXI_BURST_LEN_MASK);
	*ch_ctrl |= (maxburst - 1U) & CTL_AXI_BURST_LEN_MASK;
	return 0;
}
#if 0

static void dump_j6e_pdmac_chan(struct j6e_pdmac_chan *j6e_chan)
{

   dwc_dma_slogf(SLOG2_INFO, "\ndmac_chan dump:--------------------------------------------\n");
   dwc_dma_slogf(SLOG2_INFO, "id = %x\n",j6e_chan->id);
   dwc_dma_slogf(SLOG2_INFO, "tx = %x\n",j6e_chan->tx);
   dwc_dma_slogf(SLOG2_INFO, "handshake = %x\n",j6e_chan->handshake);
   dwc_dma_slogf(SLOG2_INFO, "mode = %x\n",j6e_chan->mode);
   dwc_dma_slogf(SLOG2_INFO, "direction= %x\n",j6e_chan->direction);
   dwc_dma_slogf(SLOG2_INFO, "priority = %x\n",j6e_chan->priority);
   dwc_dma_slogf(SLOG2_INFO, "fifo_timeout = %x\n",j6e_chan->fifo_timeout);

}
static void dump_hobot_xfer_params(struct hobot_xfer_params *params)
{
	dwc_dma_slogf(SLOG2_INFO, "\nhobot_xfer_params dump:--------------------------\n");
	dwc_dma_slogf(SLOG2_INFO, "dir = %x\n",params->dir);
	dwc_dma_slogf(SLOG2_INFO, "sar = %lx\n",params->sar);
	dwc_dma_slogf(SLOG2_INFO, "dar = %lx\n",params->dar);
	dwc_dma_slogf(SLOG2_INFO, "block_ts = %lx\n",params->block_ts);
	dwc_dma_slogf(SLOG2_INFO, "dst_master = %x\n",params->dst_master);
	dwc_dma_slogf(SLOG2_INFO, "src_master = %x\n",params->src_master);
	dwc_dma_slogf(SLOG2_INFO, "dst_msize = %x\n",params->dst_msize);
	dwc_dma_slogf(SLOG2_INFO, "src_msize = %x\n",params->src_msize);
	dwc_dma_slogf(SLOG2_INFO, "dst_width = %x\n",params->dst_width);
	dwc_dma_slogf(SLOG2_INFO, "src_width = %x\n",params->src_width);
	dwc_dma_slogf(SLOG2_INFO, "dst_inc = %x\n",params->dst_inc);
	dwc_dma_slogf(SLOG2_INFO, "src_inc = %x\n",params->src_inc);
	dwc_dma_slogf(SLOG2_INFO, "xfer_status = %x\n",params->xfer_status);
	dwc_dma_slogf(SLOG2_INFO, "status = %x\n",params->status);
	dwc_dma_slogf(SLOG2_INFO, "bus_max_burst = %x\n",params->bus_max_burst);
	dwc_dma_slogf(SLOG2_INFO, "lli_vddr = %p\n",params->lli_vddr);
	dwc_dma_slogf(SLOG2_INFO, "lli_paddr = %lx\n",params->lli_paddr);
	dwc_dma_slogf(SLOG2_INFO, "llp = %lx\n",params->llp);
}
#endif

/**
 * Hobot Peripheral dma driver start one transmission
 * @param[in] j6e_chan hobot dma channel handle
 * @param[in] handshake device handshake number, useless for DMA_MEM_TO_MEM
 * @param[in] params hobot dma channel transfer parameters
 * @return 0 for success, < 0 for failure
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t j6e_pdma_chan_block_xfer_prepare(struct j6e_pdmac_chan *const j6e_chan, const uint32_t handshake, const struct hobot_xfer_params * const params)
{
	uint64_t addr = 0;
	uint64_t mem = 0;
	uint32_t width = 0;
	uint32_t ch_cfg1;
	uint32_t ch_ctrl;
	uint32_t mem_addr_hi = 0;
	uint32_t ack_cnt = 0;
	uint32_t tx = 0u;
	uint16_t dev_crc = 0;
	uint16_t mem_crc = 0;
	ch_cfg1 = 0;
	ch_ctrl = 0;
	if (j6e_pdma_chan_is_hw_enable(j6e_chan)) {
		dwc_dma_slogf(SLOG2_ERROR, "WARNING: chan %u is non-idle! during block xfer start", j6e_chan->id);
		return 0;
	}
	if (j6e_chan->direction == (uint32_t)DMA_DEV_TO_MEM) {
		width = params->src_width;
		addr = params->sar & 0xffffffffULL; // FIFO for range 32bit
		ack_cnt = params->src_msize;
		mem = params->dar & 0xffffffffffULL; // memory for range 40bit
		tx = 0u;
	} else if (j6e_chan->direction == (uint32_t)DMA_MEM_TO_DEV) {
		width = params->dst_width;
		addr = params->dar & 0xffffffffULL;
		ack_cnt = params->dst_msize;
		mem = params->sar & 0xffffffffffULL;
		tx = 1u;
	} else {
		dwc_dma_slogf(SLOG2_ERROR, "BUG: direction %u not support", j6e_chan->direction);
		return -EINVAL;
	}
	if ((width > 4u) || (width == 0u)) {
		dwc_dma_slogf(SLOG2_ERROR, "invalid cfg: width = %u", width);
		return -EINVAL;
	}
	j6e_pdma_chan_set_ctrl(params, &ch_ctrl);
	ch_cfg1 |= (((width - 1u) & 0x3u) << CFG1_APB_VALID_BYTE_SHIFT);
	ch_cfg1 |= PDMA_TYPE_LLI;
	if (ack_cnt > 1u) {
		ch_cfg1 = (1u << CFG1_ACK_EN_SHIFT);
	}
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG2, handshake * 2048U); // will be setted by mcu
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG3, handshake * 2048U + 2040U); // will be setted by mcu
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG1, ch_cfg1);
	mem_crc = j6e_pdma_chan_crc_axi(mem, ch_ctrl & CTL_AXI_BURST_LEN_MASK, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK);
	dev_crc = j6e_pdma_chan_crc_apb(addr, true, (ch_cfg1 >> CFG1_APB_VALID_BYTE_SHIFT) & CFG1_APB_VALID_BYTE_MASK, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK);
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_LLP_LO, (uint32_t)(params->lli_paddr & 0xFFFFFFFFULL));
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_LLP_HI, (uint32_t)(((params->lli_paddr >> 16) >> 16) & 0xFFULL));
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_DEV_AR(tx == 1u), (uint32_t)(addr & 0xFFFFFFFFULL));
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_DEV_AR_CRC(tx == 1u), dev_crc);
	if (j6e_chan->mode == (uint32_t)LLI) {
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_MEM_AR_HI(tx == 1u), 0);
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_MEM_AR_LO(tx == 1u), 0);
	} else {
		mem_addr_hi = (uint32_t)(((mem >> 16) >> 16) & 0xFFULL);
		mem_addr_hi |= ((uint32_t)mem_crc << 16) & 0xFFFF0000U;
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_MEM_AR_HI(tx == 1u), mem_addr_hi);
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_MEM_AR_LO(tx == 1u), (uint32_t)(mem & 0xFFFFFFFFULL));
	}
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CTRL, ch_ctrl);
	return 0;
}

/**
 * Hobot Peripheral dma driver dump lli
 * @param[in] j6e_chan hobot dma channel handle
 * @param[out] lli lli virtual address
 * @return
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void j6e_pdma_dump_lli(struct j6e_pdmac_chan *j6e_chan, void * lli_addr)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_pdma_lli *lli = (struct hobot_pdma_lli *)lli_addr;
	dwc_dma_slogf(SLOG2_INFO,"MEM: 0x%x:%08x LLP: 0x%x:%08x CTL: 0x%x RX: 0x%x", lli->mem_adr_hi,
		lli->mem_adr_lo, lli->llp_hi, lli->llp_lo, lli->ch_ctrl, lli->rx_bytes);
}

/**
 * Hobot Peripheral dma driver set lli
 * @param[in] j6e_chan hobot dma channel handle
 * @param[in] params hobot dma channel transfer parameters
 * @param[out] lli lli virtual address
 * @return
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
 void j6e_pdma_set_lli(const struct j6e_pdmac_chan *const j6e_chan,const  struct hobot_xfer_params * const params, void * const lli_addr)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_pdma_lli *lli = lli_addr;
	uint32_t ch_ctrl = 0;
	j6e_pdma_chan_set_ctrl(params, &ch_ctrl);
	lli->crc = 0;
	if (j6e_chan->direction == (uint32_t)DMA_MEM_TO_DEV) {
		lli->mem_adr_lo = (uint32_t)(params->sar & 0xffffffffULL);
		lli->mem_adr_hi = (uint32_t)(((uint64_t)(params->sar >> 16ULL) >> 16ULL) & 0xffULL);
		lli->crc |= (uint32_t)j6e_pdma_chan_crc_axi(params->sar, ch_ctrl & CTL_AXI_BURST_LEN_MASK, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK);
		lli->crc |= (uint32_t)(j6e_pdma_chan_crc_apb(params->dar, true, params->dst_width - 1u, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK)) << 16;
	} else {
		lli->mem_adr_lo = (uint32_t)(params->dar & 0xffffffffULL);
		lli->mem_adr_hi = (uint32_t)(((uint64_t)(params->dar >> 16ULL) >> 16ULL) & 0xffULL);
		lli->crc |= (uint32_t)j6e_pdma_chan_crc_apb(params->sar, true, params->src_width - 1u, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		lli->crc |= (uint32_t)(j6e_pdma_chan_crc_axi(params->dar, ch_ctrl & CTL_AXI_BURST_LEN_MASK, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK)<<16);
	}
	lli->ch_ctrl = ch_ctrl;
}
