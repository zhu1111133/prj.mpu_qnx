
#include "../hobot-irq-router.h"

int32_t
hobot_irq_router_trig_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
                             uint32_t group, uint32_t index);

int32_t
hobot_irq_router_clear_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
                                    uint32_t group, uint32_t index);

int32_t
hobot_irq_router_check_sw_interrupt_status(enum hobot_irq_router_subsys_enum sys,
                                           uint32_t group, uint32_t index);

