#include <dwc_variant.h>
#include "spi-dw-stl.h"
#include "hobot_diag.h"
#define DW_IC_COMP_VERSION	0x5c
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define SPI_VERSION_ID 0x3230302AU
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define SPI_VERSION_ID 0x3230312AU
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hobot_spi_readback_check(dw_spi_t  *dws, unsigned int reg, unsigned int value)
{
    int32_t ret = 0;
    uint8_t index = 0;
    unsigned int rb_value;

    rb_value = dw_read32(dws, reg);

    if ((rb_value & 0x1fU) == (value & 0x1fU)) {/*compare bit0~bit4.note that some bit cannot be write.*/
        return;
    }

    for (index = 0; index < SPI_READBACK_CHECK_TWICE; index++) {
        dw_write32(dws, reg, value);
        rb_value = dw_read32(dws, reg);
        if ((rb_value & 0x1fU) == (value & 0x1fU)) {
            return;
        }
    }
    osal_pr_err("spi readback check :[0x%x] wish[0x%x] but[0x%x].\n",
            reg, (value & 0x1fU), (rb_value & 0x1fU));

    ret = diag_send_event_software((uint16_t)(dws->module_id), (uint16_t)EventId_RBackErr,
            (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
    if (ret != 0) {
        osal_pr_err("spi diag send event software failed\n");
    }
}

static int32_t hobot_spi_periodic_check_cb(void *spi_dev, struct diag_cb_info* cb_info)
{
    uint32_t rb_value;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    dw_spi_t  *dws = (dw_spi_t *)spi_dev;
    unsigned long flags;

    osal_spin_lock_irqsave(&(dws->spi_stl_spinlock), &flags);
    /*stl thread should not poll spi register when it is disabled*/
    if(!dws->enable_stl)
    {
        osal_spin_unlock_irqrestore(&(dws->spi_stl_spinlock), &flags);
        return 0;
    }

    rb_value = dw_read32(dws, DW_IC_COMP_VERSION);
    osal_spin_unlock_irqrestore(&(dws->spi_stl_spinlock), &flags);

    if (rb_value != SPI_VERSION_ID)
    {
        osal_pr_err("hobot_spi_periodic_check_cb error %x\n", rb_value);
        return -1;
    }

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hobot_spi_stl_toggle(dw_spi_t *dws, bool is_enable)
{
    unsigned long flags;
    osal_spin_lock_irqsave(&(dws->spi_stl_spinlock), &flags);
    dws->enable_stl = is_enable;
    osal_spin_unlock_irqrestore(&(dws->spi_stl_spinlock), &flags);
}

int32_t hobot_spi_stl_init(dw_spi_t  *dws)
{
    int32_t ret;
    struct diag_fusa_register register_info;
    register_info.module_id = (uint16_t)dws->module_id;
    register_info.fusa_handler_cb = NULL;
    register_info.inject_cb = NULL;
    register_info.selfcheck_cb = NULL;
    register_info.clear_cb = NULL;
    register_info.periodic_check_cb = hobot_spi_periodic_check_cb;
    register_info.data = (void *)dws;

    osal_spin_init(&(dws->spi_stl_spinlock));
    hobot_spi_stl_toggle(dws, SPI_STL_ENABLE);
    ret = diag_fusa_func_register(&register_info);
    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hobot_spi_stl_deinit(dw_spi_t  *dws)
{
    osal_pr_info("hobot spi stl exit\n");
    (void)diag_fusa_func_unregister((uint16_t)dws->module_id);
}
