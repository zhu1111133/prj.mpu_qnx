/*
 * Copyright (c) 2024, BlackBerry Limited.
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

#include <dwc_variant.h>
#include <hw/dma.h>

/**
 *  @brief             Set up DMA TX and RX transfer.
 *  @param  spi        SPI driver handler.
 *  @param  addr       DMA address pointer.
 *
 *  @return            EOK --success otherwise fail.
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int dw_spi_setup_dma(dw_spi_t *spi, dma_addr_t *addr)
{
    dma_transfer_t      tx_tinfo = {0};
    dma_transfer_t      rx_tinfo = {0};
    dma_addr_t          dma_addr_tmp;
    int                 status;
    dw_dma_t            *const dma = &spi->dma;

    /* Set dma_addr_tmp physical addr to be SPI FIFO physical addr */
    dma_addr_tmp.paddr = (off64_t)((off64_t)spi->pbase + DW_SPI_DR);

    /* Configure TX DMA buffer address and transfer size */
    tx_tinfo.src_addrs = addr;
    tx_tinfo.dst_addrs = &dma_addr_tmp;
    tx_tinfo.xfer_unit_size = spi->dlen;
    tx_tinfo.xfer_bytes = spi->tlen;
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
    tx_tinfo.mode_flags = (dma_mode_flags)0;
    tx_tinfo.src_fragments = 1;
    tx_tinfo.dst_fragments = 1;
    tx_tinfo.src_flags = DMA_ADDR_FLAG_MEMORY;
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
    tx_tinfo.dst_flags =(dma_xfer_flags)((uint32_t)DMA_ADDR_FLAG_DEVICE | (uint32_t)DMA_ADDR_FLAG_NO_INCREMENT);
    tx_tinfo.req_id = 0;

    addr->len = spi->tlen;

    status = dma->dma_funcs.setup_xfer(dma->tx_ch_handle, &tx_tinfo);
    if (status == -1) {
        spi_slogf(_SLOG_ERROR, "%s: DMA TX setup_xfer failed!(%d)", __func__, errno);
        return errno;
    }

    /* Configure RX DMA buffer address and transfer size */
    rx_tinfo.src_addrs = &dma_addr_tmp;
    rx_tinfo.dst_addrs = addr;
    rx_tinfo.xfer_unit_size = spi->dlen;
    rx_tinfo.xfer_bytes = spi->rlen;
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
    rx_tinfo.mode_flags = (dma_mode_flags)0;
    rx_tinfo.src_fragments = 1;
    rx_tinfo.dst_fragments = 1;
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
    rx_tinfo.src_flags = (dma_xfer_flags)((uint32_t)DMA_ADDR_FLAG_DEVICE | (uint32_t)DMA_ADDR_FLAG_NO_INCREMENT);
    rx_tinfo.dst_flags = DMA_ADDR_FLAG_MEMORY;
    rx_tinfo.req_id = 0;

    addr->len = spi->rlen;

    status = dma->dma_funcs.setup_xfer(dma->rx_ch_handle, &rx_tinfo);
    if (status == -1) {
        spi_slogf(_SLOG_ERROR, "%s: DMA RX setup_xfer failed!(%d)", __func__, errno);
        return errno;
    }

    return EOK;
}

/**
 *  @brief             DMA channel release and cleanup.
 *  @param  spi        SPI driver handler.
 *
 *  @return            Void.
 */
void dw_spi_fini_dma(dw_spi_t *spi)
{
    dw_dma_t   *const dma = &spi->dma;

    if (dma->rx_ch_handle != NULL) {
        dma->dma_funcs.channel_release(dma->rx_ch_handle);
    }

    if (dma->tx_ch_handle != NULL) {
        dma->dma_funcs.channel_release(dma->tx_ch_handle);
    }

    dma->dma_funcs.fini();
}

/**
 *  @brief             DMA initialization and channel attach.
 *  @param  spi        SPI driver handler.
 *
 *  @return            EOK --success otherwise fail.
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int dw_spi_init_dma(dw_spi_t *spi)
{
    spi_bus_t   *const bus = spi->bus;
    dw_dma_t    *dma = &spi->dma;
    int         status = 0;

    dma->dma_flags =  DMA_ATTACH_EVENT_ON_COMPLETE;
    dma->rx_ch_handle = NULL;
    dma->tx_ch_handle = NULL;

    /* Get DMA functions */
    status = get_dmafuncs(&dma->dma_funcs, (int)sizeof(dma_functions_t));

    /* Init DMA */
    status = dma->dma_funcs.init(NULL);
    if (status == -1) {
        spi_slogf(_SLOG_ERROR, "%s: DMA init failed!", __func__);
        return errno;
    }

    /* Attach DMA RX channel */
    dma->rx_ch_handle = dma->dma_funcs.channel_attach(bus->dma_attach_opts,
                                                    &bus->evt, &dma->rx_channel,
                                                    DW_SPI_PRIORITY, dma->dma_flags);
    if (dma->rx_ch_handle == NULL) {
        spi_slogf(_SLOG_ERROR, "%s: RX DMA channel_attach failed!", __func__);
        dma->dma_funcs.fini();
        return errno;
    }

    /* Attach DMA TX channel */
    dma->tx_ch_handle = dma->dma_funcs.channel_attach(bus->dma_attach_opts,
                                                    NULL, &dma->tx_channel,
                                                    DW_SPI_PRIORITY, dma->dma_flags);
    if (dma->tx_ch_handle == NULL) {
        spi_slogf(_SLOG_ERROR, "%s: TX DMA channel_attach failed!", __func__);
        dma->dma_funcs.channel_release(dma->rx_ch_handle);
        dma->dma_funcs.fini();
        return errno;
    }

    spi_slogf(_SLOG_DEBUG2, "%s: Assigned DMA RX channel: %d, TX channel: %d", __func__,
                                                    dma->rx_channel, dma->tx_channel);

    return EOK;
}

/**
 *  @brief             Allocate DMA buffer.
 *  @param  hdl        SPI driver handler.
 *  @param  addr       DMA address pointer.
 *  @param  len        DMA buffer size.
 *
 *  @return            EOK --success otherwise fail.
 */
int dw_spi_dma_allocbuf(void *const hdl, dma_addr_t *addr, const uint32_t len)
{
    int          status;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    dw_spi_t     *spi = (dw_spi_t *)hdl;
    dw_dma_t     *const dma = &spi->dma;

    /* Allocate DMA buffer */
    status = dma->dma_funcs.alloc_buffer(dma->rx_ch_handle, addr, len, DMA_BUF_FLAG_NOCACHE);
    if (status == -1) {
        spi_slogf(_SLOG_ERROR, "%s: DMA alloc_buffer failed!(%s)", __func__, strerror(errno));
        return errno;
    }

    return EOK;
}

/**
 *  @brief             Free DMA buffer.
 *  @param  hdl        SPI driver handler.
 *  @param  addr       DMA address pointer.
 *
 *  @return            EOK --success otherwise fail.
 */
int dw_spi_dma_freebuf(void *const hdl, dma_addr_t *addr)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    dw_spi_t    *spi = (dw_spi_t *)hdl;
    dw_dma_t    *const dma = &spi->dma;
    int         ret = -1;

    if (dma->rx_ch_handle != NULL) {
        ret = dma->dma_funcs.xfer_abort(dma->rx_ch_handle);
        if (ret != EOK) {
            spi_slogf(_SLOG_ERROR, "%s: xfer_abort rx Failed", __func__);
        }

    }

    if (dma->tx_ch_handle != NULL) {
       ret = dma->dma_funcs.xfer_abort(dma->tx_ch_handle);
       if (ret != EOK) {
            spi_slogf(_SLOG_ERROR, "%s: xfer_abort tx Failed", __func__);
        }
    }

    dma->dma_funcs.free_buffer(dma->rx_ch_handle, addr);

    return EOK;
}

/**
 *  @brief             SPI DMA transfer function.
 *  @param hdl         SPI driver handler.
 *  @param spi_dev     SPI device structure pointer.
 *  @param addr        DMA address pointer.
 *  @param tnbytes     The number of transmit bytes.
 *  @param rnbytes     The number of receive bytes.
 *
 *  @return            EOK --success otherwise fail.
 */
int dw_spi_dmaxfer(void *const hdl, spi_dev_t *spi_dev, dma_addr_t *addr, const uint32_t tnbytes, const uint32_t rnbytes)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    dw_spi_t                *spi = (dw_spi_t *)hdl;
    const spi_cfg_t         *const cfg = &spi_dev->devinfo.cfg;
    const dw_dma_t          *const dma = &spi->dma;
    int                     status;
    const uint32_t          dma_ctrl = DW_SPI_DMA_RDMAE | DW_SPI_DMA_TDMAE;
    uint32_t                value = 0;

    spi->dma_active = true;

    /* Module busy */
    if (dw_spi_busy(spi) == true) {
        spi_slogf(_SLOG_ERROR, "%s: Controller is busy", __func__);
        return EBUSY;
    }

    /* Configure SPI device */
    status = dw_prepare_for_transfer(spi, cfg, tnbytes, rnbytes);
    if (status != EOK) {
        spi_slogf(_SLOG_ERROR, "%s: dw_prepare_for_transfer failed", __func__);
        return status;
    }

    /* Decide the transaction type */
    if (tnbytes == 0u) {
        /* Read only */
        spi->tlen = rnbytes;
        spi->rlen = rnbytes;
    } else if (rnbytes == 0u) {
        /* Write only */
        spi->tlen = tnbytes;
        spi->rlen = tnbytes;
    } else {
        /* Bidirectional transaction */
        spi->tlen = tnbytes;
        spi->rlen = rnbytes;
    }

    const uint32_t len = min(spi->xlen, spi->fifo_len / SPI_FIFO_LEN_DIV);
    const uint32_t thresh = len;

    /* Enable DMA transaction on SPI */
    dw_write32(spi, DW_SPI_DMACR, 0);
    dw_write32(spi, DW_SPI_DMATDLR, thresh);
    dw_write32(spi, DW_SPI_DMARDLR, thresh - 1u);
    dw_write32(spi, DW_SPI_DMACR, dma_ctrl);

    /* Disable all interrupts */
    value = dw_read32(spi, DW_SPI_IMR);
    value &= ~0xffu;
    dw_write32(spi, DW_SPI_IMR, value);

    dw_spi_enable(spi, DW_SPI_ENABLE);

    /* Setup DMA */
    status = dw_spi_setup_dma(spi, addr);
    if (status != EOK) {
        spi_slogf(_SLOG_ERROR, "%s: bcm2711_setup_dma failed(%s)", __func__, strerror(status));
        return status;
    }

    status = dw_spi_select_slave(spi, spi_dev->devinfo.devno);

    /* Start DMA RX transaction */
    status = dma->dma_funcs.xfer_start(dma->rx_ch_handle);
    if (status == -1) {
        spi_slogf(_SLOG_ERROR, "%s: DMA RX xfer_start failed(%s)", __func__, strerror(errno));
        return errno;
    }

    /* Start DMA TX transaction */
    status = dma->dma_funcs.xfer_start(dma->tx_ch_handle);
    if (status == -1) {
        spi_slogf(_SLOG_ERROR, "%s: DMA TX xfer_start failed(%s)", __func__, strerror(errno));
        return errno;
    }

    /*
     * Wait for DMA transaction to finish
     */
    spi_slogf(_SLOG_DEBUG2, "%s: waiting for DMA transaction to finish...", __func__);
    status = dw_wait(spi);
    if (status != EOK) {
        spi_slogf(_SLOG_ERROR, "%s: DMA XFER failed!!!", __func__);
        return status;
    }

    dw_spi_enable(spi, DW_SPI_DISABLE);

    return EOK;
}
