
#ifndef _OSAL_LINUX_COMPAT_DEVICE_H
#define _OSAL_LINUX_COMPAT_DEVICE_H

#include <osal_list.h>
#include <stdarg.h>
#include "file.h"
#include "pm.h"
#include "../../basesys-qnx/helper/qnx_cdev.h"
#include "../../basesys-qnx/sysfs/sysfs_api.h"

struct kobject
{
	sysfs_t sfs;
	struct device *dev;
	struct sysfs_node *_sysfs_node;
	struct attribute_group **groups;
};

struct device_node;
#define DEV_NAME_SIZE 32

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define dev_info(dev, fmt, ...) ({ (void)(dev); osal_pr_info("dev_info: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__); })
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define dev_err(dev, fmt, ...)  ({ (void)(dev); osal_pr_err("dev_err: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__); })
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define dev_warn(dev, fmt, ...) ({ (void)(dev); osal_pr_warn("dev_warn: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__); })
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define dev_dbg(dev, fmt, ...)  ({ (void)(dev); osal_pr_debug("dev_dbg: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__); })

typedef uint32_t phandle;

struct device_type {
	const char *name;
	void (*release)(struct device *dev);
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct device {
	void *driver_data;
	void *priv_data;
	char *init_name;
	const struct device_type *type;
	struct device_node *of_node; /* associated device tree node */
	struct kobject kobj;
	struct device *parent;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	void *driver;
	void *platform_data;
	struct bus_type	*bus;
	struct dev_pm_info power;
	char name[DEV_NAME_SIZE];
#ifdef CONFIG_PINCTRL
	struct dev_pin_info *pins;
#endif
	struct dev_iommu	*iommu;
	void	(*release)(struct device *dev);
};

struct property {
	char    *name;
	int	index;
	int     length;
	void    *value;
	struct property *next;
};

struct device_node {
	const char *name;
	int	index;
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
	phandle phandle;
	const char *full_name;
	// struct fwnode_handle fwnode;
	struct device *dev;
	struct  property *properties;
	struct  property *deadprops;    /* removed properties */
	struct  device_node *parent;
	struct  device_node *child;
	struct  device_node *sibling;
};

struct dev_iommu {
	//struct mutex lock;
	//struct iommu_fault_param	*fault_param;
	//struct iopf_device_param	*iopf_param;
	//struct iommu_fwspec		*fwspec;
	struct iommu_device		*iommu_dev;
	void				*priv;
};

struct iommu_device {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	struct list_head list;
	//const struct iommu_ops *ops;
	//struct fwnode_handle *fwnode;
	struct device *dev;
};

struct device_driver {
	const char		*name;
	struct bus_type		*bus;

	struct module		*owner;
	// const char		*mod_name;	/* used for built-in modules */

	// bool suppress_bind_attrs;	/* disables bind/unbind via sysfs */
	// enum probe_type probe_type;

	const struct of_device_id	*of_match_table;
	// const struct acpi_device_id	*acpi_match_table;

	// int (*probe) (struct device *dev);
	// void (*sync_state)(struct device *dev);
	// int (*remove) (struct device *dev);
	// void (*shutdown) (struct device *dev);
	// int (*suspend) (struct device *dev, pm_message_t state);
	// int (*resume) (struct device *dev);
	// const struct attribute_group **groups;
	// const struct attribute_group **dev_groups;

	const struct dev_pm_ops *pm;
	// void (*coredump) (struct device *dev);

	// struct driver_private *p;
};

struct bus_type {
	const char		*name;
	const char		*dev_name;
	struct device		*dev_root;
	// const struct attribute_group **bus_groups;
	// const struct attribute_group **dev_groups;
	// const struct attribute_group **drv_groups;

	int (*match)(struct device *dev, struct device_driver *drv);
	// int (*uevent)(struct device *dev, struct kobj_uevent_env *env);
	int (*probe)(struct device *dev);
	void (*sync_state)(struct device *dev);
	void (*remove)(struct device *dev);
	void (*shutdown)(struct device *dev);

	int (*online)(struct device *dev);
	int (*offline)(struct device *dev);

	// int (*suspend)(struct device *dev, pm_message_t state);
	int (*resume)(struct device *dev);

	int (*num_vf)(struct device *dev);

	int (*dma_configure)(struct device *dev);
	void (*dma_cleanup)(struct device *dev);

	// const struct dev_pm_ops *pm;

	// const struct iommu_ops *iommu_ops;

	// struct subsys_private *p;
	// struct lock_class_key lock_key;

	// bool need_parent_lock;
};

struct attribute {
	const char		*name;
	umode_t			mode;
};

struct bin_attribute {
	struct attribute	attr;
	size_t			size;
	void			*private;
	struct address_space *(*f_mapping)(void);
	ssize_t (*read)(struct file *, struct kobject *, struct bin_attribute *,
			char *, loff_t, size_t);
	ssize_t (*write)(struct file *, struct kobject *, struct bin_attribute *,
			 char *, loff_t, size_t);
	int (*mmap)(struct file *, struct kobject *, struct bin_attribute *attr,
		    struct vm_area_struct *vma);
};

struct attribute_group {
	const char		*name;
	umode_t			(*is_visible)(struct kobject *,
					      struct attribute *, int);
	umode_t			(*is_bin_visible)(struct kobject *,
						  struct bin_attribute *, int);
	struct attribute	**attrs;
	struct bin_attribute	**bin_attrs;
};

struct device_attribute {
	struct attribute	attr;
	ssize_t (*show)(struct device *dev, struct device_attribute *attr,
			char *buf);
	ssize_t (*store)(struct device *dev, struct device_attribute *attr,
			 const char *buf, size_t count);
};

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define __stringify_1(x...)	#x
#define __stringify(x...)	__stringify_1(x)
#define VERIFY_OCTAL_PERMISSIONS(perms)	perms
#define __ATTR(_name, _mode, _show, _store) {				\
	.attr = {.name = __stringify(_name),				\
		 .mode = VERIFY_OCTAL_PERMISSIONS(_mode) },		\
	.show	= _show,						\
	.store	= _store,						\
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define __ATTR_RO(_name) {                      \
    .attr   = { .name = __stringify(_name), .mode = 0444 },     \
    .show   = _name##_show,                     \
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define __ATTR_RW(_name) __ATTR(_name, 0644, _name##_show, _name##_store)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define DEVICE_ATTR(_name, _mode, _show, _store) \
	struct device_attribute dev_attr_##_name = __ATTR(_name, _mode, _show, _store)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define DEVICE_ATTR_RO(_name) \
	struct device_attribute dev_attr_##_name = __ATTR_RO(_name)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define DEVICE_ATTR_RW(_name) \
	struct device_attribute dev_attr_##_name = __ATTR_RW(_name)

static inline void *dev_get_drvdata(const struct device *dev)
{
	return dev->driver_data;
};

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline void dev_set_drvdata(struct device *dev, void *data)
{
	dev->driver_data = data;
};

struct platform_device {
	const char      *name;
	uint32_t	      id;
	struct device   dev;
	uint32_t	      num_resources;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct resource *resource;
};

struct platform_driver {
	int (*probe)(struct platform_device *);
	int (*remove)(struct platform_device *);
	void (*remove_new)(struct platform_device *);
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device_driver driver;
};

static inline void *platform_get_drvdata(const struct platform_device *pdev)
{
	return dev_get_drvdata(&pdev->dev);
}
static inline void platform_set_drvdata(struct platform_device *pdev,
					void *data)
{
	dev_set_drvdata(&pdev->dev, data);
}

#define MISC_DYNAMIC_MINOR	255
#define MISC_SYSFS_PATH	"/sys/class/misc/"
struct attribute_group;
struct miscdevice  {
	int minor;
	const char *name;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	const struct file_operations *fops;
	struct list_head list;
	const struct attribute_group **groups;
	struct device *this_device;
	const char *nodename;
	umode_t mode;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	qnx_cdev_t cdev;
};

static inline int misc_register(struct miscdevice *misc)
{
	struct device *dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	dev = osal_calloc(1, sizeof(struct device));
	if (dev == NULL)
		return -ENOMEM;
	misc->this_device = dev;
	if (is_lock_init == false) {
		osal_mutex_init(&misc_mtx);
		is_lock_init = true;
	}
	if (misc->groups != NULL) {
		snprintf(dev->kobj.sfs.path, sizeof(dev->kobj.sfs.path), "%s%s", MISC_SYSFS_PATH, misc->name);
		dev->kobj.dev = dev;
		sysfs_create_groups(&dev->kobj, misc->groups);
	}
	osal_mutex_lock(&misc_mtx);
	if (misc->minor == MISC_DYNAMIC_MINOR)
		misc->minor = (int)osal_find_first_zero_bit(misc_minors, MISC_DYNAMIC_MINOR);
	osal_set_bit((uint32_t)misc->minor, misc_minors);
	osal_mutex_unlock(&misc_mtx);
	return qnx_drv_register_ops_unlocked(&misc->cdev, misc->name, (dev_t)MKDEV((unsigned int)MISC_MAJOR, (unsigned int)misc->minor), misc->fops);
}

static inline void misc_deregister(struct miscdevice *misc)
{
	qnx_drv_unregister(&misc->cdev);
	osal_mutex_lock(&misc_mtx);
	osal_clear_bit((uint32_t)misc->minor, misc_minors);
	osal_mutex_unlock(&misc_mtx);
	sysfs_remove_groups(&misc->this_device->kobj, misc->groups);
	osal_free(misc->this_device);
	return;
}

#define module_param(name, type, perm)
#define MODULE_NAME_LEN 32
struct module {
	char name[MODULE_NAME_LEN];
};

#define THIS_MODULE NULL

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct cdev {
	struct module *owner;
	const struct file_operations *ops;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	struct list_head list;
	dev_t dev;
	unsigned int count;
};

#if 0
void cdev_init(struct cdev *, const struct file_operations *);
struct cdev *cdev_alloc(void);
int cdev_add(struct cdev *, dev_t, unsigned);
void cdev_del(struct cdev *);
#endif

typedef uint64_t resource_size_t;
struct resource {
	resource_size_t start;
	resource_size_t end;
	const char *name;
	unsigned long flags;
	unsigned long desc;
	struct resource *parent, *sibling, *child;
};

static inline resource_size_t resource_size(const struct resource *res)
{
	return res->end - res->start + 1UL;
}

#define __init
#define __exit

static inline const char *dev_name(const struct device *dev)
{
	/* Use the init name until the kobject becomes available */
	if (dev->init_name != NULL)
		return dev->init_name;

	return "NoName";
}

static inline struct device *get_device(struct device *dev)
{
	return dev;
}

static inline void put_device(struct device *dev)
{
}

static inline int dev_set_name(struct device *dev, const char *fmt, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list vargs;
	int err;

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(vargs, fmt);
	err = snprintf(dev->name, DEV_NAME_SIZE, fmt, vargs);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(vargs);

	if (err < 0)
		return err;

	return 0;
}

static inline int devm_add_action_or_reset(struct device *dev,
					   void (*action)(void *), void *data)
{
	int ret = 0;

	// ret = devm_add_action(dev, action, data);
	// if (ret)
	// 	action(data);

	return ret;
}

#endif
