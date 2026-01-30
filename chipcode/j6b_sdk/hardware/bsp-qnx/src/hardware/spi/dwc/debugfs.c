#include <dwc_variant.h>

/**
 * @def SPI_REGS_BUFSIZE
 * SPI regs buf size
 */
#define SPI_REGS_BUFSIZE    (1024u)

/**
 * @NO{S16E03C03U}
 * @ASIL{B}
 * @brief  dump SPI register information.
 *
 * @param[in] pfile: the data point of file
 * @param[in] count: the size of user_buf
 * @param[in] ppos: the offset of buf
 * @param[out] user_buf: the buf for userspace to save registers info
 *
 * @retval  the size of data length in user_buf
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t dw_spi_show_regs(struct file *pfile, char __user *user_buf, size_t count, loff_t *ppos)/* PRQA S 3673 */
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    dw_spi_t *dws = (dw_spi_t *)pfile->private_data;
    char *buf;
    size_t len = 0;
    ssize_t ret;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    buf = (char *)osal_malloc((size_t)SPI_REGS_BUFSIZE);
    if (buf == NULL) {
        osal_pr_err("malloc failed\n");
        return -ENOMEM;
    }

    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "dw_spi%d registers:\n", dws->bus->busno);
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "=================================\n");
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "CTRL0: \t\t0x%08x\n", dw_read32(dws, DW_SPI_CTRLR0));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "CTRL1: \t\t0x%08x\n", dw_read32(dws, DW_SPI_CTRLR1));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "SSIENR: \t0x%08x\n", dw_read32(dws, DW_SPI_SSIENR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "SER: \t\t0x%08x\n", dw_read32(dws, DW_SPI_SER));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "BAUDR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_BAUDR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "TXFTLR: \t0x%08x\n", dw_read32(dws, DW_SPI_TXFTLR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "RXFTLR: \t0x%08x\n", dw_read32(dws, DW_SPI_RXFTLR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "TXFLR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_TXFLR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "RXFLR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_RXFLR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "SR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_SR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "IMR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_IMR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "ISR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_ISR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "DMACR: \t\t0x%08x\n", dw_read32(dws, DW_SPI_DMACR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "DMATDLR: \t0x%08x\n", dw_read32(dws, DW_SPI_DMATDLR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "DMARDLR: \t0x%08x\n", dw_read32(dws, DW_SPI_DMARDLR));
    len += (size_t)snprintf(&buf[len], SPI_REGS_BUFSIZE - len, "=================================\n");

    ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
    osal_free((void*)buf);

    return ret;
}

/**
 * @NO{S16E03C03U}
 * @ASIL{B}
 * @brief  SPI injection test interface.
 *
 * @param[in] pfile: the data point of file
 * @param[in] buf: Test commands sent from user space
 * @param[in] buf: the size of user_buf
 * @param[in] ppos: the offset of buf
 *
 * @retval the size of buf
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t dw_spi_test(struct file *pfile, const char __user *buf, size_t len, loff_t *ppos)/* PRQA S 3206, 3673 */
{
    return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dw_spi_regs_ops = {
    .owner        = THIS_MODULE,
    .open         = simple_open,
    .read         = dw_spi_show_regs,
    .write        = dw_spi_test,
#if 0
    .llseek       = default_llseek,
#endif
};

/**
 * @NO{S16E03C03U}
 * @ASIL{B}
 * @brief  The debugfs is initialized.
 *
 * @param[in] spi: the data point of dw_spi_t
 *
 * @retval "=0": success,
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t dw_spi_debugfs_init(dw_spi_t *dws)
{
#define NAME_LEN    (32u)
    char name[NAME_LEN];
    struct dentry *pfile;
    int32_t ret = 0;

    (void)snprintf(name, NAME_LEN, "dw_spi%d", dws->bus->busno);
    dws->debugfs = debugfs_create_dir(name, NULL);
    if (IS_ERR((void const *)dws->debugfs)) {
        osal_pr_err("create dir[%s] failed\n", name);
        ret = (int32_t)PTR_ERR((const void *)dws->debugfs);
        return ret;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    pfile = debugfs_create_file("registers", S_IFREG | S_IRUGO,    /* PRQA S 4542 */
            dws->debugfs, (void *)dws, &dw_spi_regs_ops);
    if (IS_ERR((const void *)pfile)) {
        osal_pr_err("create file[registers] failed\n");
        ret = (int32_t)PTR_ERR((const void *)pfile);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err;    /* PRQA S 3408, 2001 */
    }
    //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
    goto exit;

err:
    debugfs_remove_recursive(dws->debugfs);
exit:
    return ret;
}

#if 0
/**
 * @NO{S16E03C03U}
 * @ASIL{B}
 * @brief  The debugfs is deinitialized.
 *
 * @param[in] dws: the data point of dw_spi
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void dw_spi_debugfs_remove(dw_spi_t *dws)
{
    debugfs_remove_recursive(dws->debugfs);
}
#endif

