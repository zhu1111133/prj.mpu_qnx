#ifndef _HB_PD_NOTIFY_COMMON
#define _HB_PD_NOTIFY_COMMON
/*
 * J6X_PD_NOTIFY_VERSION
 */

#ifdef __cplusplus
#define CPP_ASMLINKAGE		extern "C"
#else
#define CPP_ASMLINKAGE
#endif

#ifndef asmlinkage
#define asmlinkage CPP_ASMLINKAGE
#endif

#define PD_NOTIFY_VER_MAJOR 1
#define PD_NOTIFY_VER_MINOR 0
#define PD_NOTIFY_VER_PATCH 0

#define PD_NOTIFY_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define PD_NOTIFY_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define PD_NOTIFY_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define PD_NOTIFY_VERSION_MATCH(_major, _minor) \
    ((_major == PD_NOTIFY_VER_MAJOR) && (_minor >= PD_NOTIFY_VER_MINOR))

#define MAKE_PD_NOTIFY_VERSION(_major, _minor, _patch) \
        ((((_major)) << 24UL) | (((_minor)) << 16UL) | (_patch))

struct arm_smccc_res {
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
};

struct arm_smccc_quirk {
	int	id;
	union {
		unsigned long a6;
	} state;
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_hvc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define J6X_SIP_PD_NOTIFY 0x82000025
#define HB_SIP_PM_CONTROL 0x82000012

/**
 * @x2: pd id
 * @x3: event
 *
 * return: a0: status
 */
 #define PD_NOTIFY      0

/**
 * @x2: pd id
 * @x3: event
 *
 * return: a0: status, a1: check result
 */
#define PD_NOTIFY_CHECK      1

/**
 * @x2: reset id
 * @x3: event
 *
 * return: a0: status
 */
 #define RST_NOTIFY      2

/**
 * return: a0: version.
 */
#define PD_NOTIFY_VERSION  0x10

int pd_debugfs_create(void);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hb_gpio_notify(uint32_t gate);



#endif