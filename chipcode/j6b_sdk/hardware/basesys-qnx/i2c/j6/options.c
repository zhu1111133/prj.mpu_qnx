/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <pthread.h>
#include <errno.h>
#include <proto.h>
#include "device.h"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void i2c_slogf(const unsigned i2cverbose, unsigned vbose, const char *fmt, ...)
{
    int32_t         status = 0;
    //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_list     arg;
    if (i2cverbose >= vbose) {
        //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
        va_start(arg, fmt);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        status = vslogf(_SLOG_SETCODE(_SLOGC_TEST, 0), (int32_t)vbose, fmt, arg);
        //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
        va_end(arg);

        // If slogger not running, send output to stderr
        if (-1 == status) {
            //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
            va_start(arg, fmt);
            //coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
            status = vfprintf(stderr, fmt, arg);
            //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
            va_end(arg);
        }
    }
    //return status;
}

static int32_t hobot_j6i2c_parse_devicetree(hobot_j6i2c_t *dev)
{

	struct device_node *dev_node = NULL;
	struct resource res;
	int id,ret;
	ret = libfdt_init_once();
	if (ret) {
		dev_err(dev, "libfdt_init_once error: %d\n", ret);
		return -1;
	}
	while ((dev_node = of_find_compatible_node(dev_node, NULL, "snps,designware-i2c")) != NULL) {
		id = of_alias_get_id(dev_node, "i2c");
		if (id == (int)dev->bus_num) {
			dev_dbg(dev, "find i2c%d dts node\n",id);
			break;
		}
	}
	if (dev_node == NULL) {
		dev_err(dev, "Can't find i2c dts node\n");
		return -1;
	}
	ret = of_address_to_resource(dev_node, 0, &res);
	if (ret != 0) {
		dev_err(dev, "get dtb reg failed\n");
		return -1;
	}
	dev->physbase = (uint32_t)res.start;
	dev->regsize = (int32_t)res.end - (int32_t)res.start + 1;
	dev->irq = (uint32_t)of_irq_get(dev_node, 0) + 32u;
	dev->dev.of_node = dev_node;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    dev->dev.init_name = (char *)dev_node->full_name;
	// dev_node->dev = &dev->dev;
	return 0;
}

int32_t hobot_j6i2c_parse_options(hobot_j6i2c_t *dev, int32_t argc, char *argv[])
{
    int32_t c;
    int32_t prev_optind;
    int32_t done = 0;
    unsigned interface = 0;

    dev->bus_num = -1;

    optind = 0;

    while (!(done != 0)) {
        prev_optind = optind;
        c = getopt(argc, argv, "I:p:i:v:");
        switch (c) {
            case (int32_t)'I':
                //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
                //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
                //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
                interface = (unsigned int)strtoul(optarg, &optarg, 0);
                //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
                //coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
                dev->bus_num = (int16_t)interface;
                break;
            case (int32_t)'p':
                //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
                //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
                //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
                //coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
                dev->physbase = (uint32_t)strtoul(optarg, NULL, 0);
                break;
            case (int32_t)'i':
                //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
                //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
                //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
                //coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
                dev->irq = (uint32_t)strtoul(optarg, NULL, 0);
                break;
			case (int32_t)'v':
                //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
                //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
                //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
                //coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
                dev->verbose = (int32_t)strtoul(optarg, NULL, 0);
                break;
            case (int32_t)'?':
                if (optopt == (int)'-') {
                    ++optind;
                    break;
                }
                return -1;

            case -1:
                if (prev_optind < optind) /* -- */
                    return -1;

                if (argv[optind] == NULL) {
                    done = 1;
                    break;
                }

                if (*argv[optind] != '-') {
                    ++optind;
                    break;
                }
                return -1;

            default:
                return -1;
        }
    }

    if (dev->bus_num < 0) {
        dev->bus_num = 0;
    }

    return hobot_j6i2c_parse_devicetree(dev);
}

