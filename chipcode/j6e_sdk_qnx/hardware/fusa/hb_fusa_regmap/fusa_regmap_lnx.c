#include <linux/io.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/sizes.h>

#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>


static int32_t hobot_regmap_init(struct device *dev)
{
    uint32_t passwd_offset;
    uint32_t module_id;
    struct regmap *map;
    int32_t ret;

    map = syscon_ipc_node_to_regmap(dev->of_node, 0);
    //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
    if (IS_ERR(map)){
        osal_pr_err("[hobot-regmap] syscon_ipc_node_to_regmap failed\n");
        //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
        return (int32_t)PTR_ERR(map);
    }
    ret = device_property_read_u32(dev, "module-id", &module_id);
    if (ret) {
        osal_pr_err("[hobot-regmap] failed to get module-id properity\n");
        return -1;
    }
    ret = device_property_read_u32(dev, "passwd-offset", &passwd_offset);
    if (ret) {
        osal_pr_err("[hobot-regmap] failed to get passwd_offset properity\n");
        return -2;
    }
    osal_pr_info("[hobot-regmap] read regmap properity module_id=%d, passwd_offset=0x%x\n", module_id, passwd_offset);

    ret = hobot_fusa_regmap_set((uint16_t)module_id, passwd_offset, map);
    if (ret) {
        osal_pr_err("[hobot-regmap] hobot_fusa_regmap_set failed\n");
        return -3;
    }
    osal_pr_info("Module_id(%d) regmap init succeed\n", module_id);
    return 0;
}


static int32_t hobot_regmap_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = hobot_regmap_init(&pdev->dev);
    if (ret) {
        osal_pr_err("[hobot-regmap] hobot_regmap_init failed, ret:%d\n", ret);
        return ret;
    }
    return 0;
}


static int32_t hobot_regmap_remove(struct platform_device *pdev)
{
    return 0;
}

static int32_t hobot_regmap_suspend(struct device *dev)
{
    return 0;
}

static int32_t hobot_regmap_resume(struct device *dev)
{
    return 0;
}

static const struct of_device_id hobot_regmap_ids[] = {
    { .compatible = "hobot-regmap",},
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, hobot_regmap_ids);
static const struct dev_pm_ops hb_regmap_pm_ops = {
    .suspend           = hobot_regmap_suspend,
    .resume            = hobot_regmap_resume,
};

static struct platform_driver hb_regmap_driver = {
    .probe = hobot_regmap_probe,
    .remove = hobot_regmap_remove,
    .driver = {
        .name = "hobot-regmap",
        .of_match_table = hobot_regmap_ids,
        .pm = &hb_regmap_pm_ops,
    },
};