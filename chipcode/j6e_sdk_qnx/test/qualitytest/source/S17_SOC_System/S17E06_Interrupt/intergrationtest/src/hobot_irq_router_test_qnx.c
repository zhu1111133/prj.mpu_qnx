/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "irq_router.h"

/*

		router_test: router_test {
			status = "okay";
			compatible = "hobot,hobot-router-test";
			interrupts = <  GIC_SPI CPUSYS_SW0_TRIG_INTR_0 CPUSYS_SW0_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW1_TRIG_INTR_0 CPUSYS_SW1_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW2_TRIG_INTR_0 CPUSYS_SW2_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW3_TRIG_INTR_0 CPUSYS_SW3_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW4_TRIG_INTR_0 CPUSYS_SW4_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW5_TRIG_INTR_0 CPUSYS_SW5_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW6_TRIG_INTR_0 CPUSYS_SW6_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW7_TRIG_INTR_0 CPUSYS_SW7_TRIG_INTR_0_TRIG_TYPE>;
			// router_idx, group_id, irq_idx
			send-interrupts = <11 1 0
					   11 1 1
					   11 1 2
					   11 1 3>;
			receive-interrupts = <11 0 0
					      11 0 1
					      11 0 2
					      11 0 3
					      11 0 4
					      11 0 5
					      11 0 6
					      11 0 7>;
		};
*/

/**
 * 1. In probe function, get irq info from dts, and request irq;
 * 2. Use debug fs to send all "send-interrupts" to mcu, use hobot_irq_router_trig_sw_interrupt to send it.
 *    After send one, sleep 0.5s, use "hobot_irq_router_check_sw_interrupt_status" to see if mcu will clear interrupt;
 *    if mcu clear interrupt, then send next interrupt;
 *    if mcu not clear interrupt, then print error and return;
 *    After send all interrupts, print success and return;
 * 3. When send all interrupts, mcu will send all "interrupts" to me, when receive
 *    irq, call hobot_irq_router_clear_sw_interrupt to clear interrupt;
*/
struct router_irq {
	uint32_t router_idx;
	uint32_t group_id;
	uint32_t irq_idx;
	struct router_test_device* router_dev;
	int32_t kernel_irq_idx;
};

struct router_test_device {
	uint32_t send_irqs_num;
	uint32_t receive_irqs_num;
	struct router_irq* send_irqs;
	struct router_irq* receive_irqs;
};

static uint64_t send_time_ns;
static uint64_t receive_time_ns;

#if 0
#define SEND_IRQS_NUM (12)
#endif
#define SEND_IRQS_NUM (24)
#define RECEIVE_IRQS_NUM (24)
#define IRQ_COUNTER (8)

static struct router_test_device *p_router_dev = NULL;

#if 0
static uint32_t send_interrupts[SEND_IRQS_NUM] = {11, 1, 0,
					   							  11, 1, 1,
					                              11, 1, 2,
					                              11, 1, 3};
#endif
static uint32_t send_interrupts[SEND_IRQS_NUM] = {11, 0, 0,
					   							  11, 0, 1,
					                              11, 0, 2,
					                              11, 0, 3,
												  11, 0, 4,
												  11, 0, 5,
												  11, 0, 6,
												  11, 0, 7};
static uint32_t receive_interrupts[RECEIVE_IRQS_NUM] = {11, 0, 0,
					                                    11, 0, 1,
					                                    11, 0, 2,
					                                    11, 0, 3,
					                                    11, 0, 4,
					                                    11, 0, 5,
					                                    11, 0, 6,
					                                    11, 0, 7};

static void router_irq_handler(void *data)
{
	int32_t ret;
	struct router_irq* router_irq = (struct router_irq*)data;

	receive_time_ns = osal_time_get_real_ns();
	if (router_irq == NULL) {
		return;
	}

	ret = hobot_irq_router_clear_sw_interrupt(router_irq->router_idx,
                                              router_irq->group_id,
                                              router_irq->irq_idx);
	if (ret) {
		pr_err("Clear interrupt failed\n");
		return;
	}
	pr_info("Elpase time: %llu ns\n", receive_time_ns - send_time_ns);
}

static int32_t send_router_irq(void)
{
	int32_t ret;
	int32_t i;
	uint32_t wait_ms = 500;
	struct router_test_device *router_dev = p_router_dev;

	/* test send irq & receive irq */
	for (i = 0; i < router_dev->send_irqs_num; i++) {
		send_time_ns = osal_time_get_real_ns();
		ret = hobot_irq_router_trig_sw_interrupt(router_dev->send_irqs[i].router_idx,
                                                 router_dev->send_irqs[i].group_id,
                                                 router_dev->send_irqs[i].irq_idx);
		if (ret) {
			pr_err("Send interrupt failed\n");
			return -EINVAL;
		}

		wait_ms = 5;
		while (1) {
			wait_ms--;
			if (wait_ms == 0)
				break;
			ret = hobot_irq_router_check_sw_interrupt_status(router_dev->send_irqs[i].router_idx,
                                                             router_dev->send_irqs[i].group_id,
                                                             router_dev->send_irqs[i].irq_idx);
			if (ret < 0) {
				pr_err("Check interrupt status failed\n");
				return -EINVAL;
			}
			if (ret == 0)
				break;
			osal_msleep(1);
		}
		if (wait_ms <= 0) {
			pr_err("Check interrupt status timeout\n");
			return -EINVAL;
		}

		osal_msleep(500);
	}
	pr_info("Send all interrupts success\n");

    i = 0;
    ret = hobot_irq_router_trig_sw_interrupt(100, router_dev->send_irqs[i].group_id, router_dev->send_irqs[i].irq_idx);
    if (ret) {
        dev_info(router_dev->dev, "test trig sw interrupt wrong sys success\n");
    }
    ret = hobot_irq_router_trig_sw_interrupt(router_dev->send_irqs[i].router_idx, 5, router_dev->send_irqs[i].irq_idx);
    if (ret) {
        dev_info(router_dev->dev, "test trig sw interrupt wrong group success\n");
    }
    ret = hobot_irq_router_trig_sw_interrupt(router_dev->send_irqs[i].router_idx, router_dev->send_irqs[i].group_id, 100);
    if (ret) {
        dev_info(router_dev->dev, "test trig sw interrupt wrong idx success\n");
    }

	return 0;

}

static int32_t get_send_irqs_info(struct router_test_device* router_dev)
{
	int32_t i;

	router_dev->send_irqs_num = SEND_IRQS_NUM;
	if (router_dev->send_irqs_num < 0) {
		pr_err("Get send interrupts num failed\n");
		return router_dev->send_irqs_num;
	}
	router_dev->send_irqs_num /= 3;

	router_dev->send_irqs = malloc(router_dev->send_irqs_num * sizeof(struct router_irq));
	if (router_dev->send_irqs == NULL) {
		pr_err("Alloc send irqs failed\n");
		return -ENOMEM;
	}

	for (i = 0; i < router_dev->send_irqs_num; i++) {
		router_dev->send_irqs[i].router_idx = send_interrupts[i * 3];
		router_dev->send_irqs[i].group_id = send_interrupts[i * 3 + 1];
		router_dev->send_irqs[i].irq_idx = send_interrupts[i * 3 + 2];

		router_dev->send_irqs[i].router_dev = router_dev;
	}

	return 0;
}

static int32_t get_receive_irqs_info(struct router_test_device* router_dev)
{
	int32_t i;

	router_dev->receive_irqs_num = RECEIVE_IRQS_NUM;
	if (router_dev->receive_irqs_num < 0) {
		pr_err("Get receive interrupts num failed\n");
		return router_dev->receive_irqs_num;
	}
	router_dev->receive_irqs_num /= 3;

	router_dev->receive_irqs = malloc(router_dev->receive_irqs_num * sizeof(struct router_irq));
	if (router_dev->receive_irqs == NULL) {
		pr_err("Alloc receive irqs failed\n");
		return -ENOMEM;
	}

	for (i = 0; i < router_dev->receive_irqs_num; i++) {
		router_dev->receive_irqs[i].router_idx = receive_interrupts[i * 3];
		router_dev->receive_irqs[i].group_id = receive_interrupts[i * 3 + 1];
		router_dev->receive_irqs[i].irq_idx = receive_interrupts[i * 3 + 2];

		router_dev->receive_irqs[i].router_dev = router_dev;
	}

	return 0;
}

static void *irq_router_irq_thread(void *data)
{
	int32_t id;
	struct router_irq *router_irq = (struct router_irq*)data;

	pr_dbg("Register irq:%d", router_irq->kernel_irq_idx);
	id = InterruptAttachThread(router_irq->kernel_irq_idx, _NTO_INTR_FLAGS_NO_UNMASK);
        if (id == -1) {
			pr_err("Failed to InterruptAttachThread of irq:%d", router_irq->kernel_irq_idx);
			return NULL;
        }

        for (;;) {
			int const rc = InterruptWait(_NTO_INTR_WAIT_FLAGS_UNMASK |
			                             _NTO_INTR_WAIT_FLAGS_FAST, NULL);
			if (rc == -1) {
				pr_err("InterruptWait error, rc:%d", rc);
				break;
			}

			router_irq_handler(router_irq);
        }

        return NULL;
}

static int32_t request_router_irqs(struct router_test_device* router_dev)
{
	int32_t i;
	int32_t irqnum_base;
	uint32_t irqcount = 0;
	uint16_t hwi_off;
	hwi_tag *tag_irq;

	/* get irq count */
	irqcount = IRQ_COUNTER;
	if (irqcount < 0) {
		pr_err("Get irq count failed\n");
		return irqcount;
	}

	/* check irq count */
	if (irqcount != router_dev->receive_irqs_num) {
		pr_err("Irq count not match\n");
		return -EINVAL;
	}

	/* paruse irq */
#if 0
	hwi_off = hwi_find_device("irq_router_test", 0);
	if (hwi_off != HWI_NULL_OFF) {
		tag_irq = hwi_tag_find(hwi_off, HWI_TAG_NAME_irq, 0);
		if (tag_irq == NULL) {
			pr_err("Can't get irq info\n");
			return -EINVAL;
		}
		irqnum_base = tag_irq->irq.vector;
		if (irqnum_base < 0) {
			pr_err("Get irq num base failed\n");
			return irqnum_base;
		}
	}
#endif
    irqnum_base = 280 + 32;

	/* request irq */
	for (i = 0; i < irqcount; i++) {
		router_dev->receive_irqs[i].kernel_irq_idx = irqnum_base + i;
		pthread_create(NULL, NULL, irq_router_irq_thread, &router_dev->receive_irqs[i]);
	}

	return 0;
}

static int irq_router_test_init(void)
{
	int32_t ret;

	p_router_dev = malloc(sizeof(struct router_test_device));
	if (p_router_dev == NULL) {
		pr_err("Alloc router device failed\n");
		return -ENOMEM;
	}

	ret = get_send_irqs_info(p_router_dev);
	if (ret) {
		pr_err("Get send irqs info failed\n");
		return ret;
	}

	ret = get_receive_irqs_info(p_router_dev);
	if (ret) {
		pr_err("Get receive irqs info failed\n");
		return ret;
	}

	ret = request_router_irqs(p_router_dev);
	if (ret) {
		pr_err("Request router irqs failed\n");
		return ret;
	}

	return 0;
}

int main(int argc, char **argv)
{
	int ret;

	ret = irq_router_test_init();
	if (ret) {
		pr_err("Irq router test init failed\n");
		return -1;
	}

	ret = send_router_irq();
	if (ret) {
		pr_err("Send irq router failed\n");
	}

	return 0;
}
