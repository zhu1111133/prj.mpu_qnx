#ifndef _OSAL_LINUX_COMPAT_IRQ_H
#define _OSAL_LINUX_COMPAT_IRQ_H

enum irqreturn {
	IRQ_NONE                = (0 << 0),
	//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
	IRQ_HANDLED             = (1 << 0),
	IRQ_WAKE_THREAD         = (1 << 1),
};

//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef enum irqreturn irqreturn_t;
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
typedef irqreturn_t (*irq_handler_t)(int, void *);
#ifndef IRQF_TRIGGER_NONE
#define IRQF_TRIGGER_NONE 		0x00000000
#define	IRQF_TRIGGER_RISING		0x00000001
#define IRQF_TRIGGER_FALLING	0x00000002
#define	IRQF_TRIGGER_HIGH		0x00000004
#define	IRQF_TRIGGER_LOW		0x00000008
#define	IRQF_TRIGGER_MASK		(IRQF_TRIGGER_HIGH | IRQF_TRIGGER_LOW | \
								IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING)
#endif
#define IRQF_NO_THREAD		(4)
#define IRQF_SHARED		0x00000080

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t qnx_drv_start_irqthread(uint32_t irq, const char *name, irq_handler_t driver_isr, void *data);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
void qnx_drv_stop_irqthread(uint32_t irq);

struct device;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline int devm_request_irq(struct device *dev, unsigned int irq, irq_handler_t handler,
		 unsigned long irqflags, const char *devname, void *dev_id)
{
	return qnx_drv_start_irqthread(irq, devname, handler, dev_id);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void devm_free_irq(struct device *dev, unsigned int irq, void *dev_id)
{
	qnx_drv_stop_irqthread(irq);
}
#endif
