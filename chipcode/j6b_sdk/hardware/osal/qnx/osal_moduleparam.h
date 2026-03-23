#ifndef _OSAL_MODULE_PARAMS_H
#define _OSAL_MODULE_PARAMS_H

struct qnx_param {
	const char *name;
	int32_t (*show)(sysfs_t *, const char *, char *, uint32_t);
	int32_t (*store)(sysfs_t *, const char *, char *, uint32_t);
	const struct kernel_param_ops *ops;
	const u16 perm;
	void *arg;
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_module_param(_name, type, _perm) \
	static struct qnx_param _name##_qnx_param =\
		{ \
			.name = __stringify(_name), \
			.show = &module_param_show_##type, \
			.store = &module_param_store_##type, \
			.perm = _perm, \
			.arg = &_name,	\
		}
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define MODULE_PARAM(x) &x##_qnx_param
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define BUILD_MODULE_PARAM_GRP(module_name, ...) \
	static struct qnx_param *module_name##_param_grp[] = \
		{   \
			__VA_ARGS__,    \
			NULL    \
		}


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_module_param_define(module_name, ...)  \
	BUILD_MODULE_PARAM_GRP(module_name, __VA_ARGS__);   \
	void module_name##_qnx_param_init() {   \
		static struct sysfs sfs;    \
		static uint32_t init_done = 0;  \
		if (init_done == 0) {   \
			init_done = qnx_param_create_group(&sfs, module_name##_param_grp,#module_name); \
			init_done = init_done== 0?1:0; \
		}   \
	}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define osal_module_param_init(module_name)  \
	extern void module_name##_qnx_param_init();  \
	module_name##_qnx_param_init()


#endif


