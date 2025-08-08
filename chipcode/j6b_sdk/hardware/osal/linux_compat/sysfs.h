#ifndef __OSAL_LINUX_COMPAT_SYSFS_H__
#define __OSAL_LINUX_COMPAT_SYSFS_H__

struct kobject;
struct attribute;
struct attribute_group;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int scnprintf(char *buf, size_t size, const char *fmt, ...);

int sysfs_create_file(struct kobject *kobj,
					const struct attribute *attr);
void sysfs_remove_file(struct kobject *kobj,
					const struct attribute *attr);
int sysfs_create_group(struct kobject *kobj,
		       const struct attribute_group *grp);
void sysfs_remove_group(struct kobject *kobj,
			const struct attribute_group *grp);
int sysfs_create_groups(struct kobject *kobj,
		       const struct attribute_group **grps);
void sysfs_remove_groups(struct kobject *kobj,
             const struct attribute_group **groups);


#endif
