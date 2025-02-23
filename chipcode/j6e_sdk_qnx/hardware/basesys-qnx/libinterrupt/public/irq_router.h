#ifndef IRQ_ROUTER__H
#define IRQ_ROUTER__H

/**
 * @enum hobot_irq_router_subsys_enum
 * Describe router subsys
 */
enum hobot_irq_router_subsys_enum {
	ROUTER_GPUSYS_ENUM,		/**< gpusys index */
	ROUTER_BPUSYS_ENUM,		/**< bpusys index */
	ROUTER_HSISSYS_ENUM,		/**< hsissys index */
	ROUTER_VDSPSYS_ENUM,		/**< vdspsys index */
	ROUTER_VIDEOSYS_ENUM,		/**< videosys index */
	ROUTER_CAMERASYS_ENUM,		/**< camerasys index */
	ROUTER_PERISYS_ENUM,		/**< perisys index */
	ROUTER_DDRSYS0_ENUM,		/**< ddrsys0 index */
	ROUTER_DDRSYS1_ENUM,		/**< ddrsys1 index */
	ROUTER_DDRSYS2_ENUM,		/**< ddrsys2 index */
	ROUTER_MCUSYS_ENUM,		/**< mcusys index */
	ROUTER_CPUSYS_ENUM,		/**< cpusys index */
	ROUTER_CMNSYS_ENUM,		/**< cmnsys index */
	ROUTER_MEDIATOPSYS_ENUM,	/**< mediatopsys index */
	ROUTER_MEDIABOTSYS_ENUM,	/**< mediabotsys index */
	ROUTER_SYS_MAX			/**< max number of sys index */
};

int32_t
hobot_irq_router_trig_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
                             uint32_t group, uint32_t index);

int32_t
hobot_irq_router_clear_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
                                    uint32_t group, uint32_t index);

int32_t
hobot_irq_router_check_sw_interrupt_status(enum hobot_irq_router_subsys_enum sys,
                                           uint32_t group, uint32_t index);
#endif
