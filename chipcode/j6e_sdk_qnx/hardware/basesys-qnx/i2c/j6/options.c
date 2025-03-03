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

void i2c_slogf(const unsigned minVerbose, unsigned verbose, const char *fmt, ...)
{
    int32_t         status = 0;
    va_list     arg;
    if (minVerbose <= verbose) {
        va_start(arg, fmt);
        status = vslogf(_SLOG_SETCODE(_SLOGC_TEST, 0), _SLOG_ERROR, fmt, arg);
        va_end(arg);

        // If slogger not running, send output to stderr
        if (-1 == status) {
            va_start(arg, fmt);
            status = vfprintf(stderr, fmt, arg);
            va_end(arg);
        }
    }
    //return status;
}

void hobot_j6i2c_parse_devicetree(hobot_j6i2c_t *dev, unsigned interface)
{

	struct device_node *dev_node = NULL;
	struct resource res;
	int id,ret;
	ret = libfdt_init_once();
	if (ret) {
		dev_err(dev, "libfdt_init_once error: %d\n", ret);
		return ;
	}
	while ((dev_node = of_find_compatible_node(dev_node, NULL, "snps,designware-i2c"))) {
		id = of_alias_get_id(dev_node, "i2c");
		if (id == (int)interface) {
			dev_dbg(dev, "find i2c%d dts node\n",id);
			break;
		}
	}
	ret = of_address_to_resource(dev_node, 0, &res);
	if (ret != 0) {
		dev_err(dev, "get dtb reg failed\n");
	}
	dev->physbase = res.start;
	dev->regsize = res.end - res.start + 1;
	dev->irq = of_irq_get(dev_node, 0) + 32;
	dev->dev.of_node = dev_node;
	dev->dev.init_name = (char *)dev_node->full_name;
	dev_node->dev = &dev->dev;
}

int32_t hobot_j6i2c_parse_options(hobot_j6i2c_t *dev, int32_t argc, char *argv[])
{
    int32_t c;
    int32_t prev_optind;
    int32_t done = 0;
    unsigned interface = 0;

    dev->bus_num = -1;

    optind = 0;

    while (!done) {
        prev_optind = optind;
        c = getopt(argc, argv, "I:p:i:v:");
        switch (c) {
            case 'I':
                interface = strtoul(optarg, &optarg, 0);
                hobot_j6i2c_parse_devicetree(dev, interface);
                dev->bus_num = interface;
                break;
            case 'p':
                dev->physbase = strtoul(optarg, NULL, 0);
                break;
            case 'i':
                dev->irq = strtoul(optarg, NULL, 0);
                break;
			case 'v':
                dev->verbose = strtoul(optarg, NULL, 0);
                break;
            case '?':
                if (optopt == '-') {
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
        hobot_j6i2c_parse_devicetree(dev, 0);
    }

    return 0;
}

