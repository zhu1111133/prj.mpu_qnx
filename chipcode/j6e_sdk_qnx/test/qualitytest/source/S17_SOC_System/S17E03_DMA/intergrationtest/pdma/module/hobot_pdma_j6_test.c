/* Copyright (c) 2020, Horizon Robotics, Inc. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/slab.h>
#include <linux/dma-mapping.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/completion.h>
#include <linux/dmaengine.h>
#include <sound/pcm_params.h>
#include <sound/soc.h>
#include <sound/dmaengine_pcm.h>
#include "include/hb_pdma_interface.h"

#define I2S_CTRL        (0x00u)
#define I2S_CTRL_FDX    (0x04u)
#define I2S_SRES        (0x08u)
#define I2S_SRES_FDR    (0x0cu)
#define I2S_SRATE       (0x10u)
#define I2S_STAT        (0x14u)
#define FIFO_LEVEL      (0x18u)
#define FIFO_AEMPTY     (0x1cu)
#define FIFO_AFULL      (0x20u)
#define FIFO_LEVEL_FDR  (0x24u)
#define FIFO_AEMPTY_FDR (0x28u)
#define FIFO_AFULL_FDR  (0x2cu)
#define TDM_CTRL        (0x30u)
#define TDM_FD_DIR      (0x34u)
#define I2S_FIFO        (0x40u)

#define PDMA_TEST_BUF_SIZE (128 * 1024)
#define PDMA_TEST_PEROID_CNT (8)
#define PDMA_TEST_BUF_SIZE_BLOCK (2048)
#define __WORDWIDTH (2)
#define __SAMPLE_RATE (1465)
// #define __CHAN_NUM (8)
#define __CHAN_NUM (2)


#define TIMEOUT_COUNT (7)
#define TIMEOUT_BROKEN_MS (100)
#define TIMEOUT_RUNNING_MS (1000)

enum {
	NORMAL_TEST = 0,
	TIMEOUT_TEST = 1,
	TIMEOUT_TEST2 = 2,
};


struct pdma_pcm_test {
	struct device *dev;
	struct dma_chan *pcm0rx_chan;
	struct dma_chan *pcm0tx_chan;
	struct dma_chan *pcm1rx_chan;
	struct dma_chan *pcm1tx_chan;
	void *pcm0_reg;
	dma_addr_t pcm0_phy;
	void *pcm1_reg;
	dma_addr_t pcm1_phy;
	void *rx_buf;
	dma_addr_t rx_phy;
	void *tx_buf;
	dma_addr_t tx_phy;
	struct dma_async_tx_descriptor *rx_desc;
	struct dma_async_tx_descriptor *tx_desc;
	int32_t rx_done;
	int32_t tx_done;
};

static struct pdma_pcm_test g_pdma_pcm = {
	.dev = NULL,
	.pcm0rx_chan = NULL,
	.pcm0tx_chan = NULL,
	.pcm1rx_chan = NULL,
	.pcm1tx_chan = NULL,
	.pcm0_reg = NULL,
	.pcm0_phy = 0,
	.pcm1_reg = NULL,
	.pcm1_phy = 0,
	.rx_buf = NULL,
	.rx_phy = 0,
	.tx_buf = NULL,
	.tx_phy = 0,
	.rx_desc = NULL,
	.tx_desc = NULL,
	.rx_done = 0,
	.tx_done = 0,
};

struct pdma_timeout_test_buf {
	void *buf;
	uint32_t size;
	void *ptr;
	uint64_t trans;
	int32_t tx_count;
	int32_t rx_count;
} g_timeout_buf;

static int32_t g_rx_cnt = 100;
static int32_t g_tx_cnt = 100;
static int32_t g_test_mode = NORMAL_TEST;

static void verify_data(uint8_t* val_t, uint8_t *ref_t, int32_t begin, int32_t end);

static void show_pcm_reg(void* reg)
{
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, I2S_CTRL, readl(reg + I2S_CTRL));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, I2S_CTRL_FDX, readl(reg + I2S_CTRL_FDX));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, I2S_SRES, readl(reg + I2S_SRES));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, I2S_SRES_FDR, readl(reg + I2S_SRES_FDR));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, I2S_SRATE, readl(reg + I2S_SRATE));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, FIFO_LEVEL, readl(reg + FIFO_LEVEL));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, FIFO_AEMPTY, readl(reg + FIFO_AEMPTY));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, FIFO_AFULL, readl(reg + FIFO_AFULL));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, FIFO_LEVEL_FDR, readl(reg + FIFO_LEVEL_FDR));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, FIFO_AEMPTY_FDR, readl(reg + FIFO_AEMPTY_FDR));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, FIFO_AFULL_FDR, readl(reg + FIFO_AFULL_FDR));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, TDM_CTRL, readl(reg + TDM_CTRL));
	pr_info("%s REG(0x%x) == 0x%x\n", __FUNCTION__, TDM_FD_DIR, readl(reg + TDM_FD_DIR));
}

static void prepare_i2s_base(void *reg)
{
	writel(0x18,			reg + I2S_CTRL);
	writel(0x00,			reg + I2S_CTRL_FDX);
	writel(__WORDWIDTH * 8 - 1,	reg + I2S_SRES); // 16bit
	writel(__WORDWIDTH * 8 - 1,	reg + I2S_SRES_FDR); // 16bit
	writel(256,				reg + I2S_SRATE); // 12M / 64 == 187.5K
}

// TDMA 8

static void prepare_i2s(void *rx_reg, void *tx_reg)
{
	prepare_i2s_base(rx_reg);
	writel(0,				rx_reg + FIFO_AEMPTY);
	writel(24,				rx_reg + FIFO_AFULL);
	writel(0,				rx_reg + FIFO_AEMPTY_FDR);
	writel(24,				rx_reg + FIFO_AFULL_FDR);
#if (__CHAN_NUM == 8)
	writel(0xff000f,		rx_reg + TDM_CTRL); // TDM8
	writel(0xff0000,		rx_reg + TDM_FD_DIR); //TDM8
#else
	writel(0x0,				rx_reg + TDM_CTRL);
	writel(0x0,				rx_reg + TDM_FD_DIR);
#endif
	// writel(0x6014058,		rx_reg + I2S_CTRL);

	prepare_i2s_base(tx_reg);
	writel(0,				tx_reg + FIFO_AEMPTY);
	writel(24,				tx_reg + FIFO_AFULL);
	writel(0,				tx_reg + FIFO_AEMPTY_FDR);
	writel(24,				tx_reg + FIFO_AFULL_FDR);
#if (__CHAN_NUM == 8)
	writel(0xff000f,		tx_reg + TDM_CTRL); // TDM8
	writel(0xff0000,		tx_reg + TDM_FD_DIR); //TDM8
#else
	writel(0x0,				tx_reg + TDM_CTRL);
	writel(0x0,				tx_reg + TDM_FD_DIR);
#endif
	// writel(0x601405e,		tx_reg + I2S_CTRL);

#if (__CHAN_NUM == 8)
	pr_err("%s PCM0 reg TDM8\n", __FUNCTION__);
	show_pcm_reg(rx_reg);
	pr_err("%s PCM1 reg TDM8\n", __FUNCTION__);
	show_pcm_reg(tx_reg);
#else
	pr_err("%s PCM0 reg I2S\n", __FUNCTION__);
	show_pcm_reg(rx_reg);
	pr_err("%s PCM1 reg I2S\n", __FUNCTION__);
	show_pcm_reg(tx_reg);
#endif
}

static void enable_i2s(void *rx_reg, void *tx_reg)
{
#if (__CHAN_NUM == 8)
	if (rx_reg)
		writel(0x6014059,		rx_reg + I2S_CTRL);
	if (tx_reg)
		writel(0x601405f,		tx_reg + I2S_CTRL);
#else
	if (rx_reg)
		writel(0x601c059,		rx_reg + I2S_CTRL);
	if (tx_reg)
		writel(0x601c05f,		tx_reg + I2S_CTRL);
#endif
}

static void disable_i2s(void *rx_reg, void *tx_reg)
{
#if (__CHAN_NUM == 8)
	if (rx_reg)
		writel(0x6014058,	rx_reg + I2S_CTRL);
	if (tx_reg)
		writel(0x601405e,	tx_reg + I2S_CTRL);
#else
	if (rx_reg)
		writel(0x601c058,	rx_reg + I2S_CTRL);
	if (tx_reg)
		writel(0x601c05e,	tx_reg + I2S_CTRL);
#endif
}

static void reset_i2s_fifo(void *rx_reg, void *tx_reg)
{
	uint32_t val;
	if (rx_reg) {
		val = readl(rx_reg + I2S_CTRL);
		val &= ~((uint32_t)0x10);
		writel(val,	rx_reg + I2S_CTRL);
	}

	if (tx_reg) {
		val = readl(tx_reg + I2S_CTRL);
		val &= ~((uint32_t)0x10);
		writel(val,	tx_reg + I2S_CTRL);
	}
}

static void transfer_data(void)
{
	int32_t num, i, size;
	struct hobot_pdma_desc_info desc_info[100];
	uint8_t mask[100];
	void *lli_buf;

	if (g_pdma_pcm.rx_desc == NULL)
		return;

	num = hobot_pdma_get_desc_num(g_pdma_pcm.rx_desc);
	hobot_pdma_get_desc_list(g_pdma_pcm.rx_desc, desc_info, num);
	memset(mask, 0, sizeof(uint8_t) * 100);
	for (i = 0; i < num; i++) {
		if ((desc_info[i].xfer_bytes != 0) && (desc_info[i].xfer_bytes <= desc_info[i].data_size)) {
			pr_debug("%s lli[%d] mem_addr(0x%llx), data_size(%d), xfer_bytes(%d)\n", __FUNCTION__, i,
				desc_info[i].mem_addr, desc_info[i].data_size, desc_info[i].xfer_bytes);
			mask[i] = 1;
			// lli_buf = ioremap(desc_info[i].mem_addr, desc_info[i].xfer_bytes);
			// if (lli_buf == NULL) {
			// 	pr_err("%s ioremap failed\n", __FUNCTION__);
			// 	return;
			// }
			lli_buf = g_pdma_pcm.rx_buf + (desc_info[i].mem_addr - g_pdma_pcm.rx_phy);
			if (g_timeout_buf.ptr) {
				pr_err("desc_info[%d].xfer_bytes = 0x%x", i, desc_info[i].xfer_bytes);
				if (g_timeout_buf.ptr + desc_info[i].xfer_bytes > g_timeout_buf.buf + g_timeout_buf.size) {
					size = g_timeout_buf.buf + g_timeout_buf.size - g_timeout_buf.ptr;
					memcpy(g_timeout_buf.ptr, lli_buf, size);
					memcpy(g_timeout_buf.buf, lli_buf + size, desc_info[i].xfer_bytes - size);
					// pr_err("memcpy 0x%llx => 0x%llx, 0x%x", lli_buf, g_timeout_buf.ptr, size);
					// pr_err("memcpy 0x%llx => 0x%llx, 0x%x", lli_buf + size, g_timeout_buf.buf, desc_info[i].xfer_bytes - size);
					g_timeout_buf.ptr = g_timeout_buf.buf + desc_info[i].xfer_bytes - size;
				} else {
					memcpy(g_timeout_buf.ptr, lli_buf, desc_info[i].xfer_bytes);
					// pr_err("memcpy 0x%llx => 0x%llx, 0x%x", lli_buf, g_timeout_buf.ptr, desc_info[i].xfer_bytes);
					// for (j = 0; j < 10; j++)
					// 	pr_err("lli_buf[%d] = 0x%x\n", j, ((uint8_t *)lli_buf)[j]);
					g_timeout_buf.ptr += desc_info[i].xfer_bytes;
				}
				pr_debug("%s g_timeout_buf.ptr = 0x%llx:0x%llx, xfer_bytes = %u\n", __FUNCTION__,
						 (uint64_t)g_timeout_buf.ptr, (uint64_t)g_timeout_buf.buf, desc_info[i].xfer_bytes);
			}
			g_timeout_buf.trans += desc_info[i].xfer_bytes;
			// iounmap(lli_buf);
			lli_buf = NULL;
		}
	}

	hobot_pdma_clean_xfer_bytes(g_pdma_pcm.rx_desc, mask, num);
}

static void pdma_rx_complete(void *arg)/*PRQA S ALL*/ /*dma's API*/
{
	g_rx_cnt++;
	if (g_test_mode == TIMEOUT_TEST || g_test_mode == TIMEOUT_TEST2) {
		transfer_data();
	}
	if (g_rx_cnt >= 50) {
		pr_err("%s\n", __FUNCTION__);
		g_rx_cnt = 0;
	}
	g_pdma_pcm.rx_done = 1;
	g_timeout_buf.rx_count ++;
	pr_err("%s count = %d\n", __FUNCTION__, g_timeout_buf.rx_count);
}

static void pdma_tx_complete(void *arg)/*PRQA S ALL*/ /*dma's API*/
{
	g_tx_cnt++;
	if (g_tx_cnt >= 50) {
		pr_err("%s\n", __FUNCTION__);
		g_tx_cnt = 0;
	}
	g_pdma_pcm.tx_done = 1;
	g_timeout_buf.tx_count ++;
	pr_err("%s count = %d\n", __FUNCTION__, g_timeout_buf.tx_count);
}

static void verify_data(uint8_t* val_t, uint8_t *ref_t, int32_t begin, int32_t end)
{
	int32_t count = 0, tolerate = 32, j;
	uint8_t *val = NULL, *ref = NULL;
	for (j = begin; j < end; j++) {
		val = val_t + j;
		ref = ref_t + j;
		if ((*val) != (*ref)) {
			count++;
			pr_err("%s data[%d] tx[0x%x] != rx[0x%x]\n", __FUNCTION__, j, (*val), (*ref));
		}

		if (count > tolerate)
			break;
	}
	if (j >= end)
		pr_err("%s pdma pcm verify succeed, delay is %d\n", __FUNCTION__, count);
}

static int32_t request_all_chan(void)
{
	g_pdma_pcm.pcm0rx_chan = dma_request_slave_channel(g_pdma_pcm.dev, "pcm0rx");
	if (g_pdma_pcm.pcm0rx_chan == NULL) {
		pr_err("BUG: %s dma_request_slave_channel pcm0rx failed\n", __FUNCTION__);
		return -1;
	}
	g_pdma_pcm.pcm0tx_chan = dma_request_slave_channel(g_pdma_pcm.dev, "pcm0tx");
	if (g_pdma_pcm.pcm0tx_chan == NULL) {
		pr_err("BUG: %s dma_request_slave_channel pcm0tx failed\n", __FUNCTION__);
		return -1;
	}
	g_pdma_pcm.pcm1rx_chan = dma_request_slave_channel(g_pdma_pcm.dev, "pcm1rx");
	if (g_pdma_pcm.pcm1rx_chan == NULL) {
		pr_err("BUG: %s dma_request_slave_channel pcm1rx failed\n", __FUNCTION__);
		return -1;
	}
	g_pdma_pcm.pcm1tx_chan = dma_request_slave_channel(g_pdma_pcm.dev, "pcm1tx");
	if (g_pdma_pcm.pcm1tx_chan == NULL) {
		pr_err("BUG: %s dma_request_slave_channel pcm1tx failed\n", __FUNCTION__);
		return -1;
	}
	return 0;
}

static void release_all_chan(void)
{
	dmaengine_synchronize(g_pdma_pcm.pcm0rx_chan);
	dma_release_channel(g_pdma_pcm.pcm0rx_chan);
	g_pdma_pcm.pcm0rx_chan = NULL;

	dmaengine_synchronize(g_pdma_pcm.pcm0tx_chan);
	dma_release_channel(g_pdma_pcm.pcm0tx_chan);
	g_pdma_pcm.pcm0tx_chan = NULL;

	dmaengine_synchronize(g_pdma_pcm.pcm1rx_chan);
	dma_release_channel(g_pdma_pcm.pcm1rx_chan);
	g_pdma_pcm.pcm1rx_chan = NULL;

	dmaengine_synchronize(g_pdma_pcm.pcm1tx_chan);
	dma_release_channel(g_pdma_pcm.pcm1tx_chan);
	g_pdma_pcm.pcm1tx_chan = NULL;
}

static int32_t set_pdma_config_cyclic(struct dma_chan *rx_chan, struct dma_chan *tx_chan,
									  dma_addr_t dev_rx_phy, dma_addr_t dev_tx_phy,
									  dma_addr_t mem_rx_phy, dma_addr_t mem_tx_phy)
{
	int32_t ret = 0;
	struct dma_slave_config rx_conf = {0};
	struct dma_slave_config tx_conf = {0};

	if (rx_chan != NULL) {
		rx_conf.direction = DMA_DEV_TO_MEM;
		rx_conf.dst_addr = 0;
		rx_conf.src_addr = dev_rx_phy + I2S_FIFO;
		rx_conf.dst_maxburst = 1;
		rx_conf.dst_addr_width = 2; // 2 Bytes
		rx_conf.device_fc = (bool)false;
		rx_conf.src_maxburst = 1;
		rx_conf.src_addr_width = 2; // 2 Bytes

		ret = dmaengine_slave_config(rx_chan, &rx_conf);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_slave_config rx_chan failed\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.rx_desc = dmaengine_prep_dma_cyclic(rx_chan,
						mem_rx_phy,
						PDMA_TEST_BUF_SIZE,
						PDMA_TEST_BUF_SIZE / PDMA_TEST_PEROID_CNT,
						DMA_DEV_TO_MEM,
						(uint64_t)(DMA_PREP_INTERRUPT) | (uint64_t)(DMA_CTRL_ACK));
		if (g_pdma_pcm.rx_desc == NULL) {
			pr_err("BUG: %s rx_desc cannot prepare slave dma\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.rx_desc->callback = pdma_rx_complete;
		g_pdma_pcm.rx_desc->callback_param = NULL;/*PRQA S ALL*/ /*qac-9.7.0-0311*/
		ret = dmaengine_submit(g_pdma_pcm.rx_desc);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_submit rx_desc failed\n", __FUNCTION__);
			return -1;
		}
	}

	if (tx_chan != NULL) {
		tx_conf.direction = DMA_MEM_TO_DEV;
		tx_conf.dst_addr = dev_tx_phy + I2S_FIFO;
		tx_conf.src_addr = 0;
		tx_conf.dst_maxburst = 1;
		tx_conf.dst_addr_width = 2; // 2 Bytes
		tx_conf.device_fc = (bool)false;
		tx_conf.src_maxburst = 1;
		tx_conf.src_addr_width = 2; // 2 Bytes

		ret = dmaengine_slave_config(tx_chan, &tx_conf);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_slave_config tx_chan failed\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.tx_desc = dmaengine_prep_dma_cyclic(tx_chan,
						mem_tx_phy,
						PDMA_TEST_BUF_SIZE,
						PDMA_TEST_BUF_SIZE / PDMA_TEST_PEROID_CNT,
						DMA_MEM_TO_DEV,
						(uint64_t)(DMA_PREP_INTERRUPT) | (uint64_t)(DMA_CTRL_ACK));
		if (g_pdma_pcm.tx_desc == NULL) {
			pr_err("BUG: %s tx_desc cannot prepare slave dma\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.tx_desc->callback = pdma_tx_complete;
		g_pdma_pcm.tx_desc->callback_param = NULL;/*PRQA S ALL*/ /*qac-9.7.0-0311*/
		ret = dmaengine_submit(g_pdma_pcm.tx_desc);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_submit tx_desc failed\n", __FUNCTION__);
			return -1;
		}
	}
	return 0;
}

static int32_t set_pdma_config_sg(struct dma_chan *rx_chan, struct dma_chan *tx_chan,
								  dma_addr_t dev_rx_phy, dma_addr_t dev_tx_phy,
									  dma_addr_t mem_rx_phy, dma_addr_t mem_tx_phy)
{
	int32_t ret = 0;
	struct dma_slave_config rx_conf = {0};
	struct dma_slave_config tx_conf = {0};
	struct sg_table sg;
	struct scatterlist *sgl;
	uint32_t nents = PDMA_TEST_PEROID_CNT;
	int32_t i;

	if (sg_alloc_table(&sg, nents, GFP_KERNEL)) {
		pr_err("BUG: %s sg_alloc_table failed\n", __FUNCTION__);
		return -1;
	}

	if (rx_chan != NULL) {
		rx_conf.direction = DMA_DEV_TO_MEM;
		rx_conf.dst_addr = 0;
		rx_conf.src_addr = dev_rx_phy + I2S_FIFO;
		rx_conf.dst_maxburst = 1;
		rx_conf.dst_addr_width = 2; // 2 Bytes
		rx_conf.device_fc = (bool)false;
		rx_conf.src_maxburst = 1;
		rx_conf.src_addr_width = 2; // 2 Bytes

		ret = dmaengine_slave_config(rx_chan, &rx_conf);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_slave_config rx_chan failed\n", __FUNCTION__);
			goto err_sg_free;
		}

		for_each_sg(sg.sgl, sgl, nents, i) {
			sg_dma_address(sgl) = mem_rx_phy + PDMA_TEST_BUF_SIZE * i / nents;
			sg_dma_len(sgl) = PDMA_TEST_BUF_SIZE / nents;
		}
		g_pdma_pcm.rx_desc = dmaengine_prep_slave_sg(rx_chan,
						sg.sgl,
						nents,
						DMA_DEV_TO_MEM,
						(uint64_t)(DMA_PREP_INTERRUPT) | (uint64_t)(DMA_CTRL_ACK));
		if (g_pdma_pcm.rx_desc == NULL) {
			pr_err("BUG: %s rx_desc cannot prepare slave dma\n", __FUNCTION__);
			goto err_sg_free;
		}
		g_pdma_pcm.rx_desc->callback = pdma_rx_complete;
		g_pdma_pcm.rx_desc->callback_param = NULL;/*PRQA S ALL*/ /*qac-9.7.0-0311*/
		ret = dmaengine_submit(g_pdma_pcm.rx_desc);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_submit rx_desc failed\n", __FUNCTION__);
			goto err_sg_free;
		}
	}

	if (tx_chan != NULL) {
		tx_conf.direction = DMA_MEM_TO_DEV;
		tx_conf.dst_addr = dev_tx_phy + I2S_FIFO;
		tx_conf.src_addr = 0;
		tx_conf.dst_maxburst = 1;
		tx_conf.dst_addr_width = 2; // 2 Bytes
		tx_conf.device_fc = (bool)false;
		tx_conf.src_maxburst = 1;
		tx_conf.src_addr_width = 2; // 2 Bytes

		ret = dmaengine_slave_config(tx_chan, &tx_conf);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_slave_config tx_chan failed\n", __FUNCTION__);
			goto err_sg_free;
		}

		for_each_sg(sg.sgl, sgl, nents, i) {
			sg_dma_address(sgl) = mem_tx_phy + PDMA_TEST_BUF_SIZE * i / nents;
			sg_dma_len(sgl) = PDMA_TEST_BUF_SIZE / nents;
		}
		g_pdma_pcm.tx_desc = dmaengine_prep_slave_sg(tx_chan,
						sg.sgl,
						nents,
						DMA_MEM_TO_DEV,
						(uint64_t)(DMA_PREP_INTERRUPT) | (uint64_t)(DMA_CTRL_ACK));
		if (g_pdma_pcm.tx_desc == NULL) {
			pr_err("BUG: %s tx_desc cannot prepare slave dma\n", __FUNCTION__);
			goto err_sg_free;
		}
		g_pdma_pcm.tx_desc->callback = pdma_tx_complete;
		g_pdma_pcm.tx_desc->callback_param = NULL;/*PRQA S ALL*/ /*qac-9.7.0-0311*/
		ret = dmaengine_submit(g_pdma_pcm.tx_desc);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_submit tx_desc failed\n", __FUNCTION__);
			goto err_sg_free;
		}
	}
err_sg_free:
	sg_free_table(&sg);
	return ret;
}

static int32_t set_pdma_config_single(struct dma_chan *rx_chan, struct dma_chan *tx_chan,
									  dma_addr_t dev_rx_phy, dma_addr_t dev_tx_phy,
									  dma_addr_t mem_rx_phy, dma_addr_t mem_tx_phy)
{
	int32_t ret = 0;
	struct dma_slave_config rx_conf = {0};
	struct dma_slave_config tx_conf = {0};

	if (rx_chan != NULL) {
		rx_conf.direction = DMA_DEV_TO_MEM;
		rx_conf.dst_addr = 0;
		rx_conf.src_addr = dev_rx_phy + I2S_FIFO;
		rx_conf.dst_maxburst = 1;
		rx_conf.dst_addr_width = 2; // 2 Bytes
		rx_conf.device_fc = (bool)false;
		rx_conf.src_maxburst = 1;
		rx_conf.src_addr_width = 2; // 2 Bytes

		ret = dmaengine_slave_config(rx_chan, &rx_conf);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_slave_config rx_chan failed\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.rx_desc = dmaengine_prep_slave_single(rx_chan,
						mem_rx_phy,
						PDMA_TEST_BUF_SIZE_BLOCK,
						DMA_DEV_TO_MEM,
						(uint64_t)(DMA_PREP_INTERRUPT) | (uint64_t)(DMA_CTRL_ACK));
		if (g_pdma_pcm.rx_desc == NULL) {
			pr_err("BUG: %s rx_desc cannot prepare slave dma\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.rx_desc->callback = pdma_rx_complete;
		g_pdma_pcm.rx_desc->callback_param = NULL;/*PRQA S ALL*/ /*qac-9.7.0-0311*/
		ret = dmaengine_submit(g_pdma_pcm.rx_desc);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_submit rx_desc failed\n", __FUNCTION__);
			return -1;
		}
	}

	if (tx_chan != NULL) {
		tx_conf.direction = DMA_MEM_TO_DEV;
		tx_conf.dst_addr = dev_tx_phy + I2S_FIFO;
		tx_conf.src_addr = 0;
		tx_conf.dst_maxburst = 1;
		tx_conf.dst_addr_width = 2; // 2 Bytes
		tx_conf.device_fc = (bool)false;
		tx_conf.src_maxburst = 1;
		tx_conf.src_addr_width = 2; // 2 Bytes

		ret = dmaengine_slave_config(tx_chan, &tx_conf);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_slave_config tx_chan failed\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.tx_desc = dmaengine_prep_slave_single(tx_chan,
						mem_tx_phy,
						PDMA_TEST_BUF_SIZE_BLOCK,
						DMA_MEM_TO_DEV,
						(uint64_t)(DMA_PREP_INTERRUPT) | (uint64_t)(DMA_CTRL_ACK));
		if (g_pdma_pcm.tx_desc == NULL) {
			pr_err("BUG: %s tx_desc cannot prepare slave dma\n", __FUNCTION__);
			return -1;
		}
		g_pdma_pcm.tx_desc->callback = pdma_tx_complete;
		g_pdma_pcm.tx_desc->callback_param = NULL;/*PRQA S ALL*/ /*qac-9.7.0-0311*/
		ret = dmaengine_submit(g_pdma_pcm.tx_desc);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_submit tx_desc failed\n", __FUNCTION__);
			return -1;
		}
	}
	return 0;
}

static void terminate_pdma(struct dma_chan *rx_chan, struct dma_chan *tx_chan)
{
	int32_t ret = 0;
	if (rx_chan != NULL) {
		ret = dmaengine_terminate_async(rx_chan);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_terminate_async rx_chan failed\n", __FUNCTION__);
		}
		g_pdma_pcm.rx_desc = NULL;
	}

	if (tx_chan != NULL) {
		ret = dmaengine_terminate_async(tx_chan);
		if (ret < 0) {
			pr_err("BUG: %s dmaengine_terminate_async tx_chan failed\n", __FUNCTION__);
		}
		g_pdma_pcm.tx_desc = NULL;
	}
}

static void prepare_test_buffer(void)
{
#if 0
	int32_t i = 0;
	uint16_t *val = NULL;
	uint32_t t = 0x13a235c4;
	memset(g_pdma_pcm.rx_buf, 0x55, PDMA_TEST_BUF_SIZE);
	memset(g_timeout_buf.buf, 0x55, PDMA_TEST_BUF_SIZE);
	for (i = 0; i < PDMA_TEST_BUF_SIZE / __WORDWIDTH; i++) {
		val = g_pdma_pcm.tx_buf + i * __WORDWIDTH;
		t = (t * 1481765933 + 1) % 0xFFFFFFFF;
		*val = (uint32_t)(t >> 16);
	}
#else
	int32_t i = 0, count = 0;
	uint16_t *val = NULL;
	memset(g_pdma_pcm.rx_buf, 0x55, PDMA_TEST_BUF_SIZE);
	for (i = 0; i < PDMA_TEST_BUF_SIZE / 2; i++) {
		val = g_pdma_pcm.tx_buf + i * 2;
		*val = (uint16_t)(count & 0xffff);
		count ++;
	}
#endif
}

static int32_t prep_tx_multi(uint32_t cnt)
{
	int i = 0;
	int32_t ret;
	for (i = 0; i < cnt; i++) {
		ret = set_pdma_config_single(NULL, g_pdma_pcm.pcm1tx_chan,
							0, g_pdma_pcm.pcm1_phy,
							0, g_pdma_pcm.tx_phy + i * PDMA_TEST_BUF_SIZE_BLOCK);
		if (ret) {
			pr_err("%s set_pdma_config_single ret = %d\n", __FUNCTION__, ret);
			return ret;
		}
	}
	return 0;
}

static void start_all_trans(void)
{
	prepare_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
	disable_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
	reset_i2s_fifo(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
	dma_async_issue_pending(g_pdma_pcm.pcm0rx_chan);
	dma_async_issue_pending(g_pdma_pcm.pcm1tx_chan);
	enable_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
}

static void cyclic_test(void)
{
	int32_t ret;
	uint32_t wait = 0;
	ret = set_pdma_config_cyclic(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan,
									g_pdma_pcm.pcm0_phy, g_pdma_pcm.pcm1_phy,
									g_pdma_pcm.rx_phy, g_pdma_pcm.tx_phy);
	if (ret) {
		pr_err("%s set_pdma_config_cyclic ret = %d\n", __FUNCTION__, ret);
		return;
	}

	start_all_trans();

	prepare_test_buffer();
	wait = PDMA_TEST_BUF_SIZE * 1000 / __SAMPLE_RATE / __WORDWIDTH / __CHAN_NUM;
	pr_info("%s wait %u ms\n", __FUNCTION__, wait);
	msleep(wait + 10);

	verify_data(g_pdma_pcm.tx_buf, g_pdma_pcm.rx_buf, 0, PDMA_TEST_BUF_SIZE);

	terminate_pdma(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan);
	disable_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
}

static void scatter_gather_test(void)
{
	int32_t ret;
	uint32_t wait = 0, j = 0;
	ret = set_pdma_config_sg(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan,
							  g_pdma_pcm.pcm0_phy, g_pdma_pcm.pcm1_phy,
							  g_pdma_pcm.rx_phy, g_pdma_pcm.tx_phy);
	if (ret) {
		pr_err("%s set_pdma_config_sg ret = %d\n", __FUNCTION__, ret);
		return;
	}
	prepare_test_buffer();
	wait = PDMA_TEST_BUF_SIZE * 1000 / __SAMPLE_RATE / __WORDWIDTH / __CHAN_NUM;
	pr_info("%s change order %u\n", __FUNCTION__, wait);
	g_pdma_pcm.rx_done = 0;
	start_all_trans();
	pr_info("%s wait %u ms\n", __FUNCTION__, wait);
	for (j = 0; j < 10; j++) {
		if (g_pdma_pcm.rx_done == 1)
			break;
		msleep(wait + 10);
	}
	if (j >= 10)
		pr_err("%s test timeout\n", __FUNCTION__);

	verify_data(g_pdma_pcm.tx_buf, g_pdma_pcm.rx_buf, 0, PDMA_TEST_BUF_SIZE);
	terminate_pdma(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan);
	disable_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
}

static void single_test(void)
{
	int32_t ret;
	uint32_t wait = 0, j = 0;
	ret = set_pdma_config_single(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan,
							  g_pdma_pcm.pcm0_phy, g_pdma_pcm.pcm1_phy,
							  g_pdma_pcm.rx_phy, g_pdma_pcm.tx_phy);
	pr_info("%s set_pdma_config_single ret = %d\n", __FUNCTION__, ret);
	if (ret) {
		return;
	}
	prepare_test_buffer();
	wait = PDMA_TEST_BUF_SIZE_BLOCK * 1000 / __SAMPLE_RATE / __WORDWIDTH / __CHAN_NUM;
	pr_info("%s change order %u\n", __FUNCTION__, wait);
	g_pdma_pcm.rx_done = 0;
	start_all_trans();
	pr_info("%s wait %u ms\n", __FUNCTION__, wait);
	for (j = 0; j < 10; j++) {
		if (g_pdma_pcm.rx_done == 1)
			break;
		msleep(wait + 10);
	}
	if (j >= 10)
		pr_err("%s test timeout\n", __FUNCTION__);

	verify_data(g_pdma_pcm.tx_buf, g_pdma_pcm.rx_buf, 0, PDMA_TEST_BUF_SIZE_BLOCK);
	terminate_pdma(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan);
	disable_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);
}


static void timeout_test(void)
{
	uint32_t i = 0;
	uint64_t end, start;
	int32_t tx_num = 1, rx_num;
	int32_t ret;
	int32_t timeout = 0;
	prepare_test_buffer();

	ret = set_pdma_config_cyclic(g_pdma_pcm.pcm0rx_chan, NULL,
							g_pdma_pcm.pcm0_phy, 0,
							g_pdma_pcm.rx_phy, 0);
	if (ret) {
		pr_err("%s set_pdma_config_single ret = %d\n", __FUNCTION__, ret);
		return;
	}

	ret = prep_tx_multi(tx_num);
	if (ret) {
		pr_err("%s prep_tx_multi failed\n", __FUNCTION__);
		return;
	}

	rx_num = (tx_num * PDMA_TEST_BUF_SIZE_BLOCK) / (PDMA_TEST_BUF_SIZE / PDMA_TEST_PEROID_CNT);

	hobot_pdma_set_fifo_timeout(g_pdma_pcm.pcm0rx_chan, 50000);
	g_timeout_buf.buf = kzalloc(PDMA_TEST_BUF_SIZE, GFP_KERNEL);
	g_timeout_buf.ptr = g_timeout_buf.buf;
	g_timeout_buf.size = PDMA_TEST_BUF_SIZE;
	g_timeout_buf.trans = 0;
	g_timeout_buf.tx_count = 0;
	g_timeout_buf.rx_count = 0;
	memset(g_timeout_buf.buf, 0x55, PDMA_TEST_BUF_SIZE);
	g_test_mode = TIMEOUT_TEST;
	start_all_trans();
	for (i = 0; i < TIMEOUT_COUNT; i++) {
		timeout = 0;
		while(g_timeout_buf.tx_count < tx_num && timeout < 1000) {
			timeout ++;
			msleep(1);
		}
		if (timeout >= 1000) {
			pr_err("%s wait tx_count timeout %d\n", __FUNCTION__, g_timeout_buf.tx_count);
			goto err;
		}
		disable_i2s(NULL, g_pdma_pcm.pcm1_reg);
		reset_i2s_fifo(NULL, g_pdma_pcm.pcm1_reg);
		msleep(TIMEOUT_BROKEN_MS);
		pr_err("%s after wait\n", __FUNCTION__);
		timeout = 0;
		while(g_timeout_buf.rx_count < (rx_num + 1) && timeout < 1000) {
			timeout ++;
			msleep(1);
		}
		if (timeout >= 1000) {
			pr_err("%s wait rx_count timeout %d\n", __FUNCTION__, g_timeout_buf.rx_count);
			goto err;
		}
		pr_info("%s trans = %lld\n", __FUNCTION__, g_timeout_buf.trans);
		start = 0;
		end = (g_timeout_buf.trans / PDMA_TEST_BUF_SIZE_BLOCK) * PDMA_TEST_BUF_SIZE_BLOCK;
		if (end > PDMA_TEST_BUF_SIZE)
			end = PDMA_TEST_BUF_SIZE;
		verify_data(g_pdma_pcm.tx_buf - start, g_timeout_buf.buf, start, end);
		g_timeout_buf.trans = 0;
		g_timeout_buf.tx_count = 0;
		g_timeout_buf.rx_count = 0;
		msleep(10);
		prep_tx_multi(tx_num);
		dma_async_issue_pending(g_pdma_pcm.pcm1tx_chan);
		enable_i2s(NULL, g_pdma_pcm.pcm1_reg);
	}
err:
	terminate_pdma(g_pdma_pcm.pcm0rx_chan, g_pdma_pcm.pcm1tx_chan);
	disable_i2s(g_pdma_pcm.pcm0_reg, g_pdma_pcm.pcm1_reg);

	g_test_mode = NORMAL_TEST;
	kfree(g_timeout_buf.buf);
	g_timeout_buf.buf = NULL;
	g_timeout_buf.ptr = NULL;
}

static ssize_t store_test_cmd(struct device *dev,/*PRQA S ALL*/
	struct device_attribute *attr, const char *buf, size_t count)/*PRQA S ALL*/
{
	uint32_t cmd = 0;
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &cmd);
	if (ret) {
		pr_info("%s Invalid Injection. %d\n", __FUNCTION__, ret);
		return -1;
	}
	if (cmd == 0) {
		ret = request_all_chan();
		pr_info("%s request_all_chan ret = %d\n", __FUNCTION__, ret);
		if (ret) {
			return ret;
		}
	} else if (cmd == 1) {
		release_all_chan();
		pr_info("%s release_all_chan\n", __FUNCTION__);
	} else if (cmd == 2) {
		single_test();
	} else if (cmd == 3) {
		scatter_gather_test();
	} else if (cmd == 4) { // single verify
		cyclic_test();
	} else if (cmd == 5) { //timeout test
		timeout_test();
	} else {
		pr_err("%s Not right command of %d\n", __FUNCTION__, cmd);
	}
	return count;
}

static ssize_t show_test_cmd(struct device *dev,/*PRQA S ALL*/
	struct device_attribute *attr, char *buf)/*PRQA S ALL*/
{
	pr_info("%s dump pcm0\n", __FUNCTION__);
	show_pcm_reg(g_pdma_pcm.pcm0_reg);
	pr_info("%s dump pcm1\n", __FUNCTION__);
	show_pcm_reg(g_pdma_pcm.pcm1_reg);
	return 0;
}
static DEVICE_ATTR(test_cmd, 0644, show_test_cmd, store_test_cmd); /*PRQA S ALL*/

static int32_t set_pinmux(struct platform_device *pdev)
{
	void* pin_func;

	pin_func = devm_ioremap(&pdev->dev, 0x39ff5000, 0x100);
	if (IS_ERR(pin_func)) {
		pr_err("BUG: %s Failed to ioremap pin_func regs!\n", __FUNCTION__);
		return PTR_ERR(pin_func);
	}

	writel(0x1, pin_func + 0x9c);
	writel(0x1, pin_func + 0xa0);
	writel(0x1, pin_func + 0xdc);
	writel(0x1, pin_func + 0xe4);
	writel(0x1, pin_func + 0xe8);
	writel(0x0, pin_func + 0xec);
	writel(0x0, pin_func + 0xf0);
	writel(0x0, pin_func + 0xf4);
	writel(0x0, pin_func + 0xf8);
	writel(0x0, pin_func + 0xfc);

	iounmap(pin_func);
	return 0;
}

static int32_t pdma_probe(struct platform_device *pdev)
{
	int32_t ret;
	struct resource *res;
	

	g_pdma_pcm.dev = &pdev->dev;
	ret = dma_coerce_mask_and_coherent(&pdev->dev, (uint64_t)DMA_BIT_MASK(32));
	if (ret != 0) {
		pr_err("BUG: %s dma_coerce_mask_and_coherent failed %d\n", __FUNCTION__, ret);
		return ret;
	}

	ret = set_pinmux(pdev);
	if (ret)
		return ret;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		pr_err("BUG: %s  Failed to get mem resource0!\n", __FUNCTION__);
		return -ENOENT;
	}
	g_pdma_pcm.pcm0_reg = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(g_pdma_pcm.pcm0_reg)) {
		pr_err("BUG: %s Failed to ioremap pcm0 regs!\n", __FUNCTION__);
		return PTR_ERR(g_pdma_pcm.pcm0_reg);
	}
	g_pdma_pcm.pcm0_phy = res->start;
	pr_info("%s pcm0 reg: 0x%llx ==> 0x%llx\n", __FUNCTION__, g_pdma_pcm.pcm0_phy, (uint64_t)g_pdma_pcm.pcm0_reg);
	res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	if (res == NULL) {
		pr_err("BUG: %s  Failed to get mem resource1!\n", __FUNCTION__);
		return -ENOENT;
	}
	g_pdma_pcm.pcm1_reg = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(g_pdma_pcm.pcm1_reg)) {
		pr_err("BUG: %s Failed to ioremap pcm1 regs!\n", __FUNCTION__);
		return PTR_ERR(g_pdma_pcm.pcm1_reg);
	}
	g_pdma_pcm.pcm1_phy = res->start;
	pr_info("%s pcm1 reg: 0x%llx ==> 0x%llx\n", __FUNCTION__, g_pdma_pcm.pcm1_phy, (uint64_t)g_pdma_pcm.pcm1_reg);

	ret = device_create_file(&pdev->dev, &dev_attr_test_cmd);
	if (ret != 0) {
		pr_err("BUG: %s Can not creat test kobject\n", __FUNCTION__);
		return ret;
	}

	g_pdma_pcm.rx_buf = dma_alloc_coherent(&pdev->dev, PDMA_TEST_BUF_SIZE,
						   &g_pdma_pcm.rx_phy,
						   GFP_KERNEL);
	if (g_pdma_pcm.rx_buf == NULL) {
		pr_err("BUG: %s dma_alloc_coherent rx buf failed\n", __FUNCTION__);
		return -1;
	}
	g_pdma_pcm.tx_buf = dma_alloc_coherent(&pdev->dev, PDMA_TEST_BUF_SIZE,
						   &g_pdma_pcm.tx_phy,
						   GFP_KERNEL);
	if (g_pdma_pcm.tx_buf == NULL) {
		pr_err("BUG: %s dma_alloc_coherent tx buf failed\n", __FUNCTION__);
		ret = -1;
		goto err_free_rx_buf;
	}
	pr_err("%s rx_phy = 0x%llx, tx_phy = 0x%llx\n", __FUNCTION__, g_pdma_pcm.rx_phy, g_pdma_pcm.tx_phy);

	return 0;
err_free_rx_buf:
	dma_free_coherent(&pdev->dev, PDMA_TEST_BUF_SIZE, g_pdma_pcm.rx_buf, g_pdma_pcm.rx_phy);
	return ret;
}

static int32_t pdma_remove(struct platform_device *pdev)
{
	if (g_pdma_pcm.pcm0rx_chan)
		release_all_chan();
	device_remove_file(&pdev->dev, &dev_attr_test_cmd);
	dma_free_coherent(&pdev->dev, PDMA_TEST_BUF_SIZE, g_pdma_pcm.rx_buf, g_pdma_pcm.rx_phy);
	dma_free_coherent(&pdev->dev, PDMA_TEST_BUF_SIZE, g_pdma_pcm.tx_buf, g_pdma_pcm.tx_phy);
	return 0;
}

static const struct of_device_id hobot_pdma_of_id_table[] = {
	{ .compatible = "hobot,hb-pdma-test"},
	{}
};
MODULE_DEVICE_TABLE(of, hobot_pdma_of_id_table);

static struct platform_driver pdma_driver = {
	.probe		= pdma_probe,
	.remove		= pdma_remove,
	.driver = {
		.name	= KBUILD_MODNAME,
		.of_match_table = of_match_ptr(hobot_pdma_of_id_table),
	},
};

static int32_t __init pdma_axi_damc_test_init(void)
{
	return platform_driver_register(&pdma_driver);
}
rootfs_initcall(pdma_axi_damc_test_init);

static void __exit pdma_axi_damc_test_exit(void)
{
	platform_driver_unregister(&pdma_driver);
}
module_exit(pdma_axi_damc_test_exit);


MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hobot Peripheral DMA Controller test driver");
MODULE_AUTHOR("Zhen Zhang <zhen01.zhang@hobot.cc>");
