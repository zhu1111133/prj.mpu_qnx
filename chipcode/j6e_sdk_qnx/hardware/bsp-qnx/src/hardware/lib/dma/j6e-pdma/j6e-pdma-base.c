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

uint16_t calc_crc(const uint64_t addr, const bool addr_fix, const uint32_t step, const uint32_t block_ts)
{
	const uint16_t crc_poly = 0x1021;
	uint32_t tr_cnt;
	uint64_t addr_tmp;
	uint64_t i, j;
	uint16_t crc_tmp;
	uint16_t crc_data = 0;
	const uint32_t data_item = block_ts + 1;
	if ((data_item % step) == 0u) {
		tr_cnt = (data_item / step);
	}
	else {
		tr_cnt = (data_item / step + 1u);
	}
	for (i = 0ULL; i < tr_cnt; i++) {
		if (addr_fix) {
			addr_tmp = addr;
		}
		else {
			addr_tmp = addr + i * step;
		}
		for (j = 0ULL; j < 64ULL; j++) {
			crc_tmp = (uint16_t)((((crc_data >> 15) & 0x1U) ^ (uint16_t)((addr_tmp >> (63UL - j)) & 0x1UL)) & (uint16_t)0x1);
			if (crc_tmp == 0x1U) {
				crc_data = ((crc_data << 1) ^ crc_poly);
			}
			else {
				crc_data = (crc_data << 1);
			}
		}
	}
	return crc_data;
}

static uint16_t calc_crc1(const uint64_t addr_tmp, uint16_t crc_data)
{
	uint16_t crc_tmp;
	const uint16_t crc_poly = 0x1021;
	for (uint64_t j = 0UL; j < 64UL; j++) {
		crc_tmp = (uint16_t)((((crc_data >> 15) & 0x1U) ^ (uint16_t)((addr_tmp >> (63UL - j)) & 0x1UL)) & (uint16_t)0x1);
		if (crc_tmp == 0x1U) {
			crc_data = ((crc_data << 1) ^ crc_poly);
		}
		else {
			crc_data = (crc_data << 1);
		}
	}
	return crc_data;
}

static uint16_t j6e_pdma_chan_crc_axi1(const uint64_t addr, const uint32_t burst_length, const uint32_t block_ts)
{
	uint16_t crc_data = 0;
	uint32_t tr_cnt;
	uint64_t i;
	uint64_t addr_tmp;
	uint32_t bl, data_item;
	if (burst_length > 3u) {
		dwc_dma_slogf(SLOG2_ERROR,"%s-%d: burst_length(%d) err", __func__, __LINE__, burst_length);
		return 0;
	}
	bl = (uint32_t)BIT(burst_length);
	data_item = block_ts + 1u;
	if ((data_item % (bl * 8u)) == 0u) {
		tr_cnt = (data_item / (bl * 8u));
	}
	else {
		tr_cnt = (data_item / (bl * 8u) + 1u);
	}
	for (i = 0ULL; i < tr_cnt; i++) {
		addr_tmp = addr + i * bl * 8u;
		crc_data = calc_crc1(addr_tmp, crc_data);
	}
	return crc_data;
}

static uint16_t j6e_pdma_chan_crc_apb1(const uint64_t addr, const uint32_t addr_fix,const uint32_t apb_vld,const uint32_t block_ts)
{
	uint16_t crc_data = 0;
	uint32_t tr_cnt;
	uint64_t i;
	uint64_t addr_tmp;
	uint32_t data_item;
	uint32_t addr_step;
	addr_step = apb_vld + 1u;
	data_item = block_ts + 1u;
	if ((data_item % addr_step) == 0u) {
		tr_cnt = (data_item / addr_step);
	}
	else {
		tr_cnt = (data_item / addr_step + 1u);
	}
	for (i = 0ULL; i < tr_cnt; i++) {
		if(addr_fix > 0u) {
			addr_tmp = addr;
		}
		else {
			addr_tmp = addr + i * addr_step;
		}
		crc_data = calc_crc1(addr_tmp, crc_data);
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
	if ((cfg0 & CFG0_CH_EN) != 0) {
		cfg0 |= CFG0_CH_DISABLE;
		cfg0 &= ~(CFG0_CH_EN);
		j6e_dmac_chan_iowrite32(j6e_chan, PDMA_CHX_CFG0, cfg0);
		do {
			cfg0 = j6e_dmac_chan_ioread32(j6e_chan, PDMA_CHX_CFG0);
			ex_status = j6e_dmac_chan_ioread32(j6e_chan, PDMA_INTERRUPT_STATUS);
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
	if ((params->status & HOBOT_DMAC_LLI_LAST) != 0) {
		*ch_ctrl |= CTL_SH_OR_LLI_LAST;
	}
	else {
		*ch_ctrl &= ~(CTL_SH_OR_LLI_LAST);
	}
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

/**
 * Hobot Peripheral dma driver start one transmission
 * @param[in] j6e_chan hobot dma channel handle
 * @param[in] handshake device handshake number, useless for DMA_MEM_TO_MEM
 * @param[in] params hobot dma channel transfer parameters
 * @return 0 for success, < 0 for failure
 */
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
		ch_cfg1 = (((ack_cnt - 1u) & 0x3U) << CFG1_ACK_CNT_SHIFT);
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
void j6e_pdma_dump_lli(struct j6e_pdmac_chan *j6e_chan, void * lli_addr)
{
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
 void j6e_pdma_set_lli(const struct j6e_pdmac_chan *const j6e_chan,const  struct hobot_xfer_params * const params, void * const lli_addr)
{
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
		lli->crc |= (uint32_t)(j6e_pdma_chan_crc_axi(params->dar, ch_ctrl & CTL_AXI_BURST_LEN_MASK, (ch_ctrl >> CTL_BLOCK_TS_SHIFT) & CTL_BLOCK_TS_MASK)<<16);
	}
	lli->ch_ctrl = ch_ctrl;
}
