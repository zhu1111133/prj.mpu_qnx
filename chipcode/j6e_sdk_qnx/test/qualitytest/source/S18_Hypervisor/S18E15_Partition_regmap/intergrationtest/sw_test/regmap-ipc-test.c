#ifdef REGMAP_QNX
#include <osal.h>
#include <regmap.h>
#include <sysfs_api.h>

#define dev_info(dev, fmt, ...) printf("regmap_test[info]: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)
#define dev_warn(dev, fmt, ...) printf("regmap_test[warn]: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)

#else
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kthread.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/spinlock.h>
#include <linux/platform_device.h>
#include <uapi/linux/sched/types.h>
#endif

/* acore write cpusys router to trigger irq to mcu*/

#define ROUTER_WAIT_RECEIVE_MSEC_TIME  1000
#define REGMAP_IPC_TEST_TOTAL_THREAD 16
#define REGMAP_TEST_EXCEED_THREAD_NUM 3

#define PER_TEST_REGION_LEN 5

struct hobot_regmap_ipc_test_dev *g_regmap_ipc_test_dev;

typedef struct hobot_regmap_ipc_test_per_thread_data {
	uint32_t idx;
#ifdef REGMAP_QNX
	osal_thread_t *task;
	osal_thread_t thread;
#else
	struct task_struct* task;
#endif
	struct hobot_regmap_ipc_test_dev *test_dev;
} hobot_regmap_ipc_test_per_thread_data;

typedef struct hobot_regmap_ipc_test_single_info {
	uint32_t addr;
	uint32_t len;
	uint32_t map_idx;
	uint32_t test_mode;
	uint32_t mask;
} hobot_regmap_ipc_test_single_info_t;

typedef struct hobot_regmap_ipc_test_dev {
	struct regmap **map_arry;
	int32_t map_count;
	struct platform_device *pdev;
	hobot_regmap_ipc_test_single_info_t* test_info_array;
	int32_t info_count;
	uint32_t total_thread;
	hobot_regmap_ipc_test_per_thread_data* thread_data_array;
#ifdef REGMAP_QNX
	struct sysfs sysfs;
#endif
} hobot_regmap_ipc_test_dev_t;


static int32_t
do_test_for_regmap_update_bits(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	uint32_t value;
	int32_t ret;
	uint32_t tmp_save;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	struct regmap *map = NULL;
	uint32_t i;
	uint32_t test_addr;

	if (test_info->map_idx >= regmap_ipc_test_dev->map_count) {
		dev_warn(&pdev->dev, "map idx %u exceed max %u\n", test_info->map_idx, regmap_ipc_test_dev->map_count);
		return -1;
	}

	map = regmap_ipc_test_dev->map_arry[test_info->map_idx];
	if (map == NULL) {
		dev_warn(&pdev->dev, "get map failed\n");
		return -1;
	}

	for (i = 0; i < test_info->len / 4; i++) {
		test_addr = test_info->addr + i * 4;

		ret = regmap_read(map, test_addr, &value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read map %u from 0x%x failed, ret %d\n",
				test_info->map_idx, test_addr, ret);
			return ret;
		}

		/* mask is 0, so expect not change the value*/
		ret = regmap_write_bits(map, test_addr, test_info->mask, ~value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap update map %u 0x%x failed, ret %d\n",
				 test_info->map_idx, test_addr, ret);
			return ret;
		}

		ret = regmap_read(map, test_addr, &tmp_save);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read map %u from 0x%x failed, ret %d\n",
				 test_info->map_idx, test_addr, ret);
			return ret;
		}

		if ((value & test_info->mask) != ((~tmp_save) & test_info->mask)) {
			dev_warn(&pdev->dev, "value expect to be 0x%x, but is 0x%x\n", value, tmp_save);
			return -1;
		}
	}

	dev_info(&pdev->dev, "test map %u addr 0x%x read-update-bits success\n",
				test_info->map_idx, test_info->addr);

	return 0;
}

static int32_t
do_test_for_regmap_read_write(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	uint32_t value;
	int32_t ret;
	uint32_t tmp_save;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	struct regmap *map = NULL;
	uint32_t i;
	uint32_t test_addr;

	if (test_info->map_idx >= regmap_ipc_test_dev->map_count) {
		dev_warn(&pdev->dev, "map idx %u exceed max %u\n", test_info->map_idx, regmap_ipc_test_dev->map_count);
		return -1;
	}

	map = regmap_ipc_test_dev->map_arry[test_info->map_idx];
	if (map == NULL) {
		dev_warn(&pdev->dev, "get map failed\n");
		return -1;
	}

	for (i = 0; i < test_info->len / 4; i++) {
		test_addr = test_info->addr + i * 4;

		if (map == NULL) {
			dev_warn(&pdev->dev, "get map failed\n");
			return -1;
		}

		ret = regmap_read(map, test_addr, &value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read %u from 0x%x failed, ret %d\n",
				test_info->map_idx, test_addr, ret);
			return ret;
		}

		ret = regmap_write(map, test_addr, ~value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap write map %u value 0x%x to address 0x%x failed, ret %d\n",
				test_info->map_idx, ~value, test_addr, ret);
			return ret;
		}

		ret = regmap_read(map, test_addr, &tmp_save);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read %u from 0x%x failed, ret %d\n",
				test_info->map_idx, test_addr, ret);
			return ret;
		}
	}

	dev_info(&pdev->dev, "test map %u addr 0x%x read-write success\n",
				test_info->map_idx, test_info->addr);

	return 0;
}

static int32_t
do_test_for_regmap_one_iterm(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev,
				 uint32_t idx)
{
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	hobot_regmap_ipc_test_single_info_t* test_info;
	int32_t ret;

	if (idx >= regmap_ipc_test_dev->info_count) {
		osal_pr_err("idx %u exceed max count %u\n", idx, regmap_ipc_test_dev->info_count);
		return -1;
	}

	test_info = &regmap_ipc_test_dev->test_info_array[idx];

	if (test_info->test_mode == 0) {
		ret = do_test_for_regmap_read_write(regmap_ipc_test_dev, test_info);
	} else {
		ret = do_test_for_regmap_update_bits(regmap_ipc_test_dev, test_info);
	}
	if (ret) {
		dev_warn(&pdev->dev, "do test for idx %u failed, ret is %d\n",
			idx, ret);
	}
	return ret;
}

static int32_t
do_test_for_regmap_specific_iterm(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	int32_t ret;
	osal_spinlock_t lock;

	if (test_info->test_mode & BIT(1)) {
		osal_spin_init(&lock);
		osal_spin_lock(&lock);
	}

	if (test_info->test_mode == 0) {
		ret = do_test_for_regmap_read_write(regmap_ipc_test_dev, test_info);
	} else {
		ret = do_test_for_regmap_update_bits(regmap_ipc_test_dev, test_info);
	}
	if (ret) {
		dev_warn(&pdev->dev, "do test failed, ret is %d\n", ret);
	}

	if (test_info->test_mode & BIT(1)) {
		osal_spin_unlock(&lock);
	}
	return ret;
}

static void hobot_regmap_deinit_threads(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev);


//TODO: test exceed range
static int32_t hobot_regmap_test_thread_func(void* data)
{
	hobot_regmap_ipc_test_per_thread_data* thread_data = data;
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = thread_data->test_dev;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	int32_t i;
	int32_t ret;
	uint32_t cnt = 0;
	uint32_t rand_num;
	struct sched_param sp = { .sched_priority = OSAL_THREAD_PRI_HIGHEST / 2 };
#ifndef REGMAP_QNX
	struct sched_attr attr = {
		.sched_policy = OSAL_SCHED_NORMAL,
		//.sched_nice = nice,
	};
#endif

	i = thread_data->idx;

	if (i >= regmap_ipc_test_dev->total_thread) {
		dev_warn(&pdev->dev, "cannot find thread\n");
		return -1;
	}

	while (!osal_thread_should_stop(thread_data->task)) {
		cnt++;
		if (cnt >= 10) {
#ifdef REGMAP_QNX
			rand_num = osal_get_random_u32();

			rand_num = rand_num % 160;

			if (rand_num >= OSAL_THREAD_PRI_HIGHEST) {
				rand_num = OSAL_THREAD_PRI_HIGHEST;
			}

			sp.sched_priority = rand_num;
			if (sp.sched_priority == 0)
				sp.sched_priority = 1;
			ret = sched_setscheduler(0, SCHED_FIFO, &sp);
			if (ret != 0) {
				dev_info(&pdev->dev, "-------------- set schedule failed, ret is %d-----------\n", ret);
				dev_info(&pdev->dev, "-------------- set schedule failed, prio is %d-----------\n", sp.sched_priority);
			}
#else
			get_random_bytes(&rand_num, sizeof(rand_num));

			rand_num = rand_num % 160;

			if (rand_num >= MAX_RT_PRIO) {
				attr.sched_nice = (rand_num % NICE_WIDTH) + MIN_NICE;
				WARN_ON_ONCE(sched_setattr_nocheck(current, &attr) != 0);
			} else {
				sp.sched_priority = rand_num;
				if (sp.sched_priority == 0)
					sp.sched_priority = 1;
				ret = sched_setscheduler(current, SCHED_FIFO, &sp);
				if (ret != 0) {
					dev_info(&pdev->dev, "-------------- set schedule failed, ret is %d-----------\n", ret);
					dev_info(&pdev->dev, "-------------- set schedule failed, prio is %d-----------\n", sp.sched_priority);
				}
			}
#endif

			cnt = 0;
		}

		ret = do_test_for_regmap_one_iterm(regmap_ipc_test_dev, i);
		if (ret) {
			dev_warn(&pdev->dev, "thread %u test failed, ret is %d\n",
				 regmap_ipc_test_dev->thread_data_array[i].idx, ret);
			//BUG();
			osal_panic("test failed\n", __FILE__, __LINE__, "\n");
			hobot_regmap_deinit_threads(regmap_ipc_test_dev);
			return -1;
		}
		dev_info(&pdev->dev, "test idx %u success\n", i);
		osal_msleep(100);
	}

	return 0;
}

static void hobot_regmap_deinit_threads(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev)
{
	int32_t i;
	hobot_regmap_ipc_test_per_thread_data* thread_data;

	if (regmap_ipc_test_dev->thread_data_array == NULL) {
		return ;
	}

	for (i = 0; i < regmap_ipc_test_dev->total_thread; i++) {
		thread_data = &regmap_ipc_test_dev->thread_data_array[i];
		if (thread_data->task != NULL) {
			osal_thread_destory(thread_data->task);
			thread_data->task = NULL;
		}
	}

	//devm_kfree(&regmap_ipc_test_dev->pdev->dev, regmap_ipc_test_dev->thread_data_array);
	return;
}

static int32_t hobot_regmap_init_threads(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev)
{
	int32_t i;
	struct platform_device *pdev;
	hobot_regmap_ipc_test_per_thread_data* thread_data;
	uint32_t count;

	pdev = regmap_ipc_test_dev->pdev;

	count = of_property_count_u32_elems(pdev->dev.of_node, "test_region");
	if ((count <= 0)
	    || (count % PER_TEST_REGION_LEN != 0)) {
		dev_warn(&pdev->dev, "get count failed, count is %d\n",
			count);
		return -1;
	}

	regmap_ipc_test_dev->total_thread = count / PER_TEST_REGION_LEN;

	regmap_ipc_test_dev->thread_data_array =
			osal_calloc(regmap_ipc_test_dev->total_thread,
				     sizeof(hobot_regmap_ipc_test_per_thread_data));
	if (regmap_ipc_test_dev->thread_data_array == NULL) {
		osal_pr_err("failed alloc thread data array buffer\n");
		return -1;
	}

	for (i = 0; i < regmap_ipc_test_dev->total_thread; i++) {
		thread_data = &regmap_ipc_test_dev->thread_data_array[i];
#if defined(REGMAP_QNX)
		int ret = 0;
		osal_thread_attr_t attr = {0};

		snprintf(attr.name, sizeof(attr.name), "regmap_ipc_test_%u", i);
		attr.priority = OSAL_THREAD_PRI_HIGHEST / 2 ;
		attr.sched_policy = OSAL_SCHED_NORMAL;
		thread_data->task = &thread_data->thread;
		thread_data->idx = i;
		thread_data->test_dev = regmap_ipc_test_dev;

		ret = osal_thread_init(thread_data->task, &attr, hobot_regmap_test_thread_func, thread_data);
		if (ret) {
			osal_pr_err("failed create thread %u\n", i);
			goto failed;
		}

		osal_thread_start(thread_data->task);
#else
		thread_data->task = kthread_create(hobot_regmap_test_thread_func, thread_data, "regmap_ipc_test_%u", i);
		if (thread_data->task == NULL) {
			osal_pr_err("failed create thread %u\n", i);
			goto failed;
		}
		//if (i < num_online_cpus())
		//	kthread_bind(thread_data->task, i);
		thread_data->idx = i;
		wake_up_process(thread_data->task);
#endif
	}

	return 0;

failed:
	hobot_regmap_deinit_threads(regmap_ipc_test_dev);
	return -1;

}

static uint32_t hobot_regmap_ipc_test_info_sanity_check(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev,
				hobot_regmap_ipc_test_single_info_t* test_info)
{
	if (test_info->map_idx >= regmap_ipc_test_dev->map_count) {
		osal_pr_err("map idx %u not valid\n", test_info->map_idx);
		return -1;
	}

	return 0;
}


#ifdef CONFIG_PROC_FS
static struct proc_dir_entry *root_irq_dir = NULL;

#if defined(REGMAP_QNX)
struct sysfs_regmap_info {
	char *name;
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev;
};

struct sysfs_regmap_info sysfs_regmap[] = {
	{"test0", NULL},
	{"test1", NULL},
	{"test2", NULL},
	{"test3", NULL},
	{"test4", NULL},
	{"test5", NULL},
};

struct hobot_regmap_ipc_test_dev *_sysfs_regmap_get_dev(const char *sysfs_file_name)
{
	int i = 0;

	if (!sysfs_file_name) {
		osal_pr_err("file name is NULL\n");
		return NULL;
	}

	for (i = 0; i < ARRAY_SIZE(sysfs_regmap); i++) {
		if (strcmp(sysfs_regmap[i].name, sysfs_file_name) == 0) {
			osal_pr_dbg("find regmap test dev, %s\n", sysfs_file_name);
			return sysfs_regmap[i].regmap_ipc_test_dev;
		}
	}

	return NULL;
}

/**
 * regmap_test_proc_write - handle of proc write
 * @file: the pointer of proc file
 * @buffer: buffer of write data
 * @count: the length of write data
 * @pos: the write position of proc file
 */
static int32_t regmap_test_proc_write(sysfs_t *sys, const char *name,
		char *buffer, uint32_t count)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = NULL;
	int32_t i, j;
	u64 args[16] = {0};
	char buf[128] = {0};
	hobot_regmap_ipc_test_single_info_t test_info = {0};

	regmap_ipc_test_dev = _sysfs_regmap_get_dev(name);
	if (!regmap_ipc_test_dev) {\
		osal_pr_err("Cannot find regmap test dev\n");
		return 0;
	}

	printf("%s: %s\n", __func__, name);

	if (copy_from_user((void *)buf, (const void *)buffer, count) != 0u) {
		return -EFAULT;
	}

	// printf("%s(%d): buf:%s, info_count:%d, test_dev:0x%p\n",
		// __func__, __LINE__, buf, regmap_ipc_test_dev->info_count, regmap_ipc_test_dev);

	i = j = 0;
	while ((i < 128) && (buf[i] != (char)0)) {
		args[j] = strtol(buf + i, NULL, 16);
		j++;
		if (j >= 16) {
			break;
		}
		while ((i < 128) && (i < (int32_t)count) && (buf[i] != ' ')) {
			i++;
		}
		i++;
	}

	switch (args[0]) {
	case 0x0:
		do_test_for_regmap_one_iterm(regmap_ipc_test_dev, args[1]);
		break;
	case 0x1:
		hobot_regmap_init_threads(regmap_ipc_test_dev);
		break;
	case 0x2:
		hobot_regmap_deinit_threads(regmap_ipc_test_dev);
		break;
	case 0x3:
		test_info.addr = args[1];
		test_info.len = args[2];
		test_info.map_idx = args[3];
		test_info.test_mode = args[4];
		test_info.mask = args[5];
		if (hobot_regmap_ipc_test_info_sanity_check(regmap_ipc_test_dev, &test_info)) {
			osal_pr_err("args not ok\\n");
			return count;
		}
		do_test_for_regmap_specific_iterm(regmap_ipc_test_dev, &test_info);
		break;
	default:
		break;
	}

	return count;
}

#else
/**
 * regmap_test_proc_write - handle of proc write
 * @file: the pointer of proc file
 * @buffer: buffer of write data
 * @count: the length of write data
 * @pos: the write position of proc file
 */
static ssize_t regmap_test_proc_write(struct sysfs *sys, char *name,
		const char __user *buffer, size_t count)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = (struct hobot_regmap_ipc_test_dev *)(sys->priv);
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	int32_t i, j;
	u64 args[16] = {0};
	char buf[128] = {0};
	hobot_regmap_ipc_test_single_info_t test_info;


	printf("%s: %s\n", __func__, name);

	if (copy_from_user((void *)buf, (const void *)buffer, count) != 0u) {
		return -EFAULT;
	}

	// printf("%s(%d): buf:%s, info_count:%d, test_dev:0x%p\n",
		// __func__, __LINE__, buf, regmap_ipc_test_dev->info_count, regmap_ipc_test_dev);

	i = j = 0;
	while ((i < 128) && (buf[i] != (char)0)) {
		args[j] = strtol(buf + i, NULL, 16);
		j++;
		if (j >= 16) {
			break;
		}
		while ((i < 128) && (i < (int32_t)count) && (buf[i] != ' ')) {
			i++;
		}
		i++;
	}

	switch (args[0]) {
	case 0x0:
		do_test_for_regmap_one_iterm(regmap_ipc_test_dev, args[1]);
		break;
	case 0x1:
		hobot_regmap_init_threads(regmap_ipc_test_dev);
		break;
	case 0x2:
		hobot_regmap_deinit_threads(regmap_ipc_test_dev);
		break;
	case 0x3:
		test_info.addr = args[1];
		test_info.len = args[2];
		test_info.map_idx = args[3];
		test_info.test_mode = args[4];
		test_info.mask = args[5];
		if (hobot_regmap_ipc_test_info_sanity_check(regmap_ipc_test_dev, &test_info)) {
			osal_pr_err("args not ok\\n");
			return count;
		}
		do_test_for_regmap_specific_iterm(regmap_ipc_test_dev, &test_info);
		break;
	default:
		break;
	}

	return count;
}
#endif

/**
 * regmap_test_proc_show - handle of proc read
 * @m: the pointer of struct seq_file
 * @v: not used yet
 */
static int32_t regmap_test_proc_show(struct seq_file *m, void *v)
{
	return 0;
}


/**
 * regmap_test_proc_open - handle of proc open
 * @m: the pointer of proc inode
 * @file: the pointer of proc file
 */
static int32_t regmap_test_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, regmap_test_proc_show, pde_data(inode));
}



#define REGMAP_TEST_MODE 444
#ifdef REGMAP_QNX

#define REGMAP_MAX_SYSFS_SIZE  64

SYSFS_DIR_START(regmap)
SYSFS_DIR_ADD_FILE(test0, NULL, regmap_test_proc_write),
SYSFS_DIR_ADD_FILE(test1, NULL, regmap_test_proc_write),
SYSFS_DIR_ADD_FILE(test2, NULL, regmap_test_proc_write),
SYSFS_DIR_ADD_FILE(test3, NULL, regmap_test_proc_write),
SYSFS_DIR_ADD_FILE(test4, NULL, regmap_test_proc_write),
SYSFS_DIR_ADD_FILE(test5, NULL, regmap_test_proc_write),
SYSFS_DIR_END();

int32_t regmap_test_register_procfs(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev)
{
	uint32_t idx;
	struct platform_device *pdev;
	struct sysfs *sys = &regmap_ipc_test_dev->sysfs;
	int32_t ret;

	pdev = regmap_ipc_test_dev->pdev;

	ret = of_property_read_u32(pdev->dev.of_node, "idx", &idx);
	if (ret) {
		osal_pr_err("read idx failed\n");
		return -1;
	}

	/* create /proc/driver/regmap/testx */
	ret = snprintf(sys->path, sizeof(sys->path), "/proc/driver/regmap");

	sys->nbytes = REGMAP_MAX_SYSFS_SIZE;
	sys->isparam = 0;
	sys->exit = 0;
	sys->root = SYSFS_DIR_USE(regmap);
	sys->priv = regmap_ipc_test_dev;
	osal_pr_info("[%s] regmap_ipc_test_dev 0x%p\n", __func__, regmap_ipc_test_dev);
	ret = os_sysfs_init(sys);
	if (ret < 0) {
		osal_pr_err("[%s] init sysfs error %d\n", __func__, ret);
		return ret;
	}

	sysfs_regmap[idx].regmap_ipc_test_dev = regmap_ipc_test_dev;
	osal_pr_info("regmap sysfs:test%d init success\n", idx);

	return 0;
}
#else
static const struct proc_ops regmap_test_proc_fops = {
	.proc_open		= regmap_test_proc_open,
	.proc_read		= seq_read,
	.proc_lseek		= seq_lseek,
	.proc_release		= single_release,
	.proc_write		= regmap_test_proc_write,
};

int32_t regmap_test_register_procfs(struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev)
{
	struct proc_dir_entry *entry;
	char name[8];
	uint32_t idx;
	struct platform_device *pdev;
	int32_t ret;

	pdev = regmap_ipc_test_dev->pdev;

	ret = of_property_read_u32(pdev->dev.of_node, "idx", &idx);
	if (ret) {
		osal_pr_err("read idx failed\n");
		return -1;
	}

	snprintf(name, 8, "test%d", idx);

	/* create /proc/driver/regmap/testx */
	entry = proc_create_data(name, REGMAP_TEST_MODE, root_irq_dir,
			 &regmap_test_proc_fops, (void *)regmap_ipc_test_dev);
	if (entry == NULL) {
		return -ENOMEM;
	}
	return 0;
}
#endif
#endif

void __iomem	*router_base;


static int32_t hobot_regmap_ipc_test_probe(struct platform_device *pdev)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev;
	struct device_node *np = pdev->dev.of_node;
	int32_t ret;
	int32_t i;

	dev_info(&pdev->dev, "regmap init %s: ", np->full_name);

	regmap_ipc_test_dev = osal_malloc(sizeof(hobot_regmap_ipc_test_dev_t));
	if (regmap_ipc_test_dev == NULL) {
		osal_pr_err("kzalloc for regmap_ipc_test_dev failed\n");
		return -1;
	}

	memset(regmap_ipc_test_dev, 0, sizeof(hobot_regmap_ipc_test_dev_t));

	regmap_ipc_test_dev->map_count = of_property_count_elems_of_size(np, "regmap-reg", sizeof(uint32_t));
	if (regmap_ipc_test_dev->map_count <= 0) {
		osal_pr_err("regmap-ipc-reg len %d error\n", regmap_ipc_test_dev->map_count);
		return -1;
	}

	// dev_info(&pdev->dev, "regmap map_count:%d\n", regmap_ipc_test_dev->map_count);

	regmap_ipc_test_dev->map_arry = osal_malloc(sizeof(struct regmap *) * regmap_ipc_test_dev->map_count);
	if (regmap_ipc_test_dev->map_arry == NULL) {
		osal_pr_err("kzalloc for map_arry failed\n");
		return -1;
	}

	memset(regmap_ipc_test_dev->map_arry, 0, sizeof(struct regmap *) * regmap_ipc_test_dev->map_count);

	for (i = 0; i < regmap_ipc_test_dev->map_count; i++) {
		regmap_ipc_test_dev->map_arry[i] = syscon_ipc_node_to_regmap(np, i);
		if (IS_ERR(regmap_ipc_test_dev->map_arry[i])) {
			osal_pr_err("regmap %u failed, ret is %d\n", i, (int32_t)PTR_ERR(regmap_ipc_test_dev->map_arry[i]));
			return -1;
		}
	}

	regmap_ipc_test_dev->info_count = of_property_count_elems_of_size(np, "test_region", sizeof(hobot_regmap_ipc_test_single_info_t));
	if (regmap_ipc_test_dev->info_count <= 0) {
		osal_pr_err("regmap-ipc-reg len %d error\n", regmap_ipc_test_dev->info_count);
		return -1;
	}

	// osal_pr_info("node:%s, regmap-ipc-reg info_count %d\n", np->full_name, regmap_ipc_test_dev->info_count);

	regmap_ipc_test_dev->test_info_array = osal_malloc(sizeof(hobot_regmap_ipc_test_single_info_t) * regmap_ipc_test_dev->info_count);
	if (regmap_ipc_test_dev->test_info_array == NULL) {
		osal_pr_err("kzalloc for test_info_array failed\n");
		return -1;
	}

	memset(regmap_ipc_test_dev->test_info_array, 0, sizeof(hobot_regmap_ipc_test_single_info_t) * regmap_ipc_test_dev->info_count);

	for (i = 0; i < regmap_ipc_test_dev->info_count; i++) {
		ret = of_property_read_u32_index(np, "test_region", 0 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].addr);
		ret |= of_property_read_u32_index(np, "test_region", 1 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].len);
		ret |= of_property_read_u32_index(np, "test_region", 2 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].map_idx);
		ret |= of_property_read_u32_index(np, "test_region", 3 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].test_mode);
		ret |= of_property_read_u32_index(np, "test_region", 4 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].mask);
		if (ret) {
			osal_pr_err("get test regin %u failed\n", i);
			return -1;
		}

		ret = hobot_regmap_ipc_test_info_sanity_check(regmap_ipc_test_dev, &regmap_ipc_test_dev->test_info_array[i]);
		if (ret) {
			osal_pr_err("test regin %u not valid\n", i);
			return -1;
		}
	}

	regmap_ipc_test_dev->pdev = pdev;
#if 0
	router_base = (uint8_t *)devm_ioremap_resource(&pdev->dev, platform_get_resource(pdev, IORESOURCE_MEM, 0));
	if (router_base) {
		dev_err(&pdev->dev, "ioremap failed\n");
		return PTR_ERR(router_base);
	}
#endif

	#ifdef CONFIG_PROC_FS
	ret = regmap_test_register_procfs(regmap_ipc_test_dev);
	if (0 != ret) {
		osal_pr_err("regmap test register procfs failed.\n");
		return ret;
	}
	#endif

	platform_set_drvdata(pdev, regmap_ipc_test_dev);

	dev_info(&pdev->dev, "success\n");
	return 0;
}

static int32_t hobot_regmap_ipc_test_remove(struct platform_device *pdev)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = platform_get_drvdata(pdev);
	char name[8];
	uint32_t idx;
	int32_t ret;

	ret = of_property_read_u32(pdev->dev.of_node, "idx", &idx);
	if (ret) {
		osal_pr_err("read idx failed\n");
		return -1;
	}

	snprintf(name, 8, "test%d", idx);
	if (root_irq_dir != NULL) {
		remove_proc_entry(name, root_irq_dir);
	}

	hobot_regmap_deinit_threads(regmap_ipc_test_dev);

	return 0;
}

#ifdef REGMAP_QNX
int main(void)
{
	// qnx_drv_register_device(NULL, "regmap_test", hobot_regmap_ipc_test_probe);
	qnx_drv_register_device("regmap_sw_test0", NULL, hobot_regmap_ipc_test_probe);
	qnx_drv_register_device("regmap_sw_test1", NULL, hobot_regmap_ipc_test_probe);
	qnx_drv_register_device("regmap_sw_test2", NULL, hobot_regmap_ipc_test_probe);
	// qnx_drv_register_device("regmap_sw_test3", NULL, hobot_regmap_ipc_test_probe);
	// qnx_drv_register_device("regmap_sw_test4", NULL, hobot_regmap_ipc_test_probe);
	qnx_drv_register_device("regmap_sw_test5", NULL, hobot_regmap_ipc_test_probe);

	while (1) {
		osal_msleep(1000);
	}

	return 0;
}

#else
static const struct of_device_id hobot_regmap_ipc_test_of_match[] = {
	{ .compatible = "regmap_test" },
	{}
};
MODULE_DEVICE_TABLE(of, hobot_regmap_ipc_test_of_match);

static struct platform_driver hobot_regmap_ipc_test_driver = {
	.probe = hobot_regmap_ipc_test_probe,
	.remove = hobot_regmap_ipc_test_remove,
	.driver =
		{
			.name = KBUILD_MODNAME,
			.of_match_table = hobot_regmap_ipc_test_of_match,
		},
};

static int __init hobot_regmap_ipc_test_init(void)
{
	int32_t ret;

	if (NULL == root_irq_dir) {
		root_irq_dir = proc_mkdir("driver/regmap", NULL);
		if (NULL == root_irq_dir) {
			return -EINVAL;
		}
	}

	ret = platform_driver_register(&hobot_regmap_ipc_test_driver);
	if (ret != 0) {
		osal_pr_err("BPU Core driver register failed\n");
	}

	return ret;
}

static void __exit hobot_regmap_ipc_test_exit(void)
{
	platform_driver_unregister(&hobot_regmap_ipc_test_driver);
	if (NULL != root_irq_dir) {
		remove_proc_entry("driver/regmap", NULL);
	}
}

module_init(hobot_regmap_ipc_test_init);
module_exit(hobot_regmap_ipc_test_exit);
MODULE_DESCRIPTION("Driver for hobot Partition Regmap Test");
MODULE_AUTHOR("Zhipeng Shi<zhipeng.shi@horizon.ai>");
MODULE_LICENSE("GPL");
#endif
