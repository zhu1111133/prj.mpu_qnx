/**
 * @file calib_chardev.c
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#define osdev_pre	"[IQ]"

#ifdef __linux__
#include <linux/delay.h>
#include <linux/fs.h>
#endif
#include "calib_chardev.h"
#include "iq_ctrl.h"
#include "hobot_sensor_ops.h"

#define CHARDEV_CALIB_NAME "sensor_iq_calib"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct calib_dev_s calib_dev_ctx = {
	.ver = { SENSOR_IQ_VER_MAJOR, SENSOR_IQ_VER_MINOR },
};

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void calib_mem_free(sensor_iq_ctx_ptr_t calib_ctx)
{
	uint32_t c = 0;
	uint32_t i = 0;
	if (calib_ctx == NULL) {
		return;
	}

	calib_ctx->calib.initialized = 0;
	calib_ctx->calib.total_calib = 0;

	for (c = 0; c < IQ_CALIBRATION_MAX_ID; c++) {
		for (i = 0; i < IQ_CALIBRATION_TOTAL_SIZE; i++) {
			calib_ctx->calib.param[c].lut[i].ptr = NULL;
			calib_ctx->calib.param[c].lut[i].rows = 0;
			calib_ctx->calib.param[c].lut[i].cols = 0;
			calib_ctx->calib.param[c].lut[i].width = 0;
		}
	}
}

static int32_t calib_destory(uint32_t flow_id)
{
	struct os_dev *dev = sensor_osdev_get(flow_id);

	if (flow_id >= (uint32_t)SENSOR_IQ_MAX_CTX_NUM) {
		return CALIB_PORT_ERR;
	}

	calib_dev_ctx.port_file[flow_id] = 0;
	calib_mem_free(sensor_iq_get_ctx(flow_id));

	sen_debug(dev, "[flow%d] calibration is deinit success.", flow_id);

	return 0;
}

static void clear_all_calib(void)
{
	uint32_t i = 0u;
	sensor_iq_ctx_ptr_t calib_ctx = NULL;
	for (i = 0; i < (uint32_t)SENSOR_IQ_MAX_CTX_NUM; i++) {
		calib_ctx = sensor_iq_get_ctx(i);
		if (calib_ctx != NULL) {
			if (calib_ctx->calib.initialized) {
				calib_ctx->calib.initialized = 0;
			}
		}
	}
}

static void clear_calib_by_slot_file(int64_t c_file)
{
	uint32_t i = 0u;
	sensor_iq_ctx_ptr_t calib_ctx = NULL;

	for (i = 0; i < (uint32_t)SENSOR_IQ_MAX_CTX_NUM; i++) {
		if (c_file == calib_dev_ctx.port_file[i]) {
			calib_dev_ctx.port_file[i] = 0;
			calib_ctx = sensor_iq_get_ctx(i);
			if (calib_ctx != NULL)
				calib_ctx->calib.initialized = 0;
			sen_debug(NULL, "[flow%d] is destory, port_file %lld.\n", i, c_file);
			break;
		}
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t calib_create_check(uint32_t flow_id)
{
	int32_t ret = 0;
	struct os_dev *dev = sensor_osdev_get(flow_id);
	sensor_iq_ctx_ptr_t calib_ctx = NULL;

	if (flow_id >= (uint32_t)SENSOR_IQ_MAX_CTX_NUM) {
		sen_err(dev, "[flow%d] is not existance.\n", flow_id);
		return CALIB_PORT_ERR;
	}

	calib_ctx = sensor_iq_get_ctx(flow_id);

	if ((calib_ctx == NULL) || (calib_ctx->calib.initialized != 0u)) {
		sen_err(dev, "[flow%d] is running, could not init again.\n", flow_id);
		return CALIB_INIT_ERR;
	}

	return ret;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t iq_get_calib_group(uint32_t id, camera_calib_t *ptr, iq_calib_param_t *p_calib)
{
	int32_t ret = 0;
	uint32_t i = 0;
	uint32_t size = 0;
	uint32_t tmp_c = 0;
	void *ptmp = NULL;

	//copy_from_app should small 4096bits
#if defined __linux__
	if (osal_copy_from_app((void *)(&p_calib->temp), (void __user *)ptr->plut[id], sizeof(IQCameraCalibrations))) {
#elif defined __QNX__
	if (osal_copy_from_app((void *)(&p_calib->temp), &ptr->plut[id][0], sizeof(IQCameraCalibrations))) {
#endif
		sen_err(NULL, "calib[%d][%pK] copy is failed.\n", id, ptr->plut[id]);
		ret = -CALIB_COPY_ERR;
		return ret;
	}

	ptmp = &p_calib->calib_mem[id][0];
	size = 0;
	for (i = 0; i < IQ_CALIBRATION_TOTAL_SIZE; i++) {
		p_calib->param[id].lut[i].rows = p_calib->temp.lut[i].rows;
		p_calib->param[id].lut[i].cols = p_calib->temp.lut[i].cols;
		p_calib->param[id].lut[i].width = p_calib->temp.lut[i].width;
		tmp_c = (uint32_t)((uint32_t)p_calib->param[id].lut[i].rows * (uint32_t)p_calib->param[id].lut[i].cols *
				   (uint32_t)p_calib->param[id].lut[i].width);
		if ((size + tmp_c) > p_calib->calib_mem_size) {
			sen_err(NULL, "[flow%d] size is error.\n", id);
			ret = -CALIB_MALLOC_ERR;
			break;
		}
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
#if defined __linux__
		if (osal_copy_from_app((void *)ptmp, (const void __user *)p_calib->temp.lut[i].ptr, tmp_c)) {
#elif defined __QNX__
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (osal_copy_from_app((void *)ptmp, calib_dev_ctx.share_buf[ptr->flow_id].buffer + (uint64_t)p_calib->temp.lut[i].ptr, tmp_c)) {
#endif
			sen_err(NULL, "calib[%d][%d] rows %d, cols %d, width %d, ptr %pK.\n", id, i,
			       p_calib->param[id].lut[i].rows, p_calib->param[id].lut[i].cols,
			       p_calib->param[id].lut[i].width, p_calib->param[id].lut[i].ptr);
			p_calib->param[id].lut[i].ptr = NULL;
			ret = -CALIB_COPY_ERR;
			break;
		}
		p_calib->param[id].lut[i].ptr = ptmp;
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		size += tmp_c;
		ptmp = (void *)&p_calib->calib_mem[id][size];
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t calib_create(camera_calib_t *ptr, int64_t c_file)
{
	int32_t ret = 0;
	uint32_t c = 0;
	struct os_dev *dev = sensor_osdev_get(ptr->flow_id);
	sensor_iq_ctx_ptr_t calib_ctx = sensor_iq_get_ctx(ptr->flow_id);
	ret = calib_create_check(ptr->flow_id);
	if (ret) {
		return ret;
	}

	if (calib_ctx == NULL)
		return -ENODEV;

	calib_ctx->calib.initialized = 0;

	// set calibration name
	memcpy(calib_ctx->name, ptr->name, IQ_CALIB_NUM_LENGTH);
	calib_ctx->calib.total_calib = ptr->total_calib;

	for (c = 0; (c < IQ_CALIBRATION_MAX_ID) && (c < ptr->total_calib); c++) {
		ret = iq_get_calib_group(c, ptr, &(calib_ctx->calib));
		if (ret) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
	}

	calib_ctx->calib.initialized = 1;
	calib_dev_ctx.port_file[ptr->flow_id] = c_file;

	sensor_iq_init_image_param(ptr->flow_id);

	sen_debug(dev, "[flow%d] calibration is init success.", ptr->flow_id);
	return ret;
err_copy:
	calib_ctx->calib.initialized = 0;
	calib_ctx->calib.total_calib = 0;
	calib_mem_free(calib_ctx);
	sen_err(dev, "[flow%d] calibration is init failed.", ptr->flow_id);
	return ret;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief Open iq driver node
 *
 * @param[in] inode: inode to handle
 * @param[in] f: file to handle
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t calib_fops_open(struct inode *p_inode, struct file *f)
{
	struct calib_dev_s *p_ctx = NULL;
	int32_t minor = (int32_t)iminor(p_inode);

	if (calib_dev_ctx.dev_inited == (uint8_t)0) {
		sen_err(NULL, "dev is not inited, failed to open.");
		return -ERESTARTSYS;
	}

	if (minor == calib_dev_ctx.dev_minor_id) {
		p_ctx = &calib_dev_ctx;
	}

	if (p_ctx == NULL) {
		sen_err(NULL, "calib dev contexts is wrong.");
		return -ERESTARTSYS;
	}

	osal_mutex_lock(&p_ctx->fops_lock);

	p_ctx->dev_opened++;
	f->private_data = p_ctx;

	osal_mutex_unlock(&p_ctx->fops_lock);

	return 0;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief  Close iq driver node
 *
 * @param[in] inode: inode to handle
 * @param[in] f: file to handle
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int calib_fops_release(struct inode *p_inode, struct file *f)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct calib_dev_s *p_ctx = (struct calib_dev_s *)f->private_data;

	if (p_ctx != &calib_dev_ctx) {
		sen_err(NULL, "Inalid paramter: %pK.", p_ctx);
		return -EINVAL;
	}

	osal_mutex_lock(&p_ctx->fops_lock);

	if (p_ctx->dev_opened) {
		p_ctx->dev_opened--;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],        ## violation reason SYSSW_V_11.4_01
		clear_calib_by_slot_file((int64_t)f);
		if (p_ctx->dev_opened == 0) {
			f->private_data = NULL;
			clear_all_calib();
		}
	} else {
		sen_err(NULL, "Fatal error: wrong state of dev: %s, dev_opened: %d.", p_ctx->dev_name, p_ctx->dev_opened);
		ret = -EINVAL;
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return ret;
}

static ssize_t calib_fops_write(struct file *p_file, const char __user *buf, size_t count, loff_t *ppos)
{
	int32_t ret = 0;

	return ret;
}

static ssize_t calib_fops_read(struct file *p_file, char __user *buf, size_t count, loff_t *ppos)
{
	int32_t ret = 0;

	return ret;
}

/**
 * @NO{S10E02C09I}
 * @ASIL{B}
 * @brief  Control iq driver parameters
 *
 * @param[in] file: file to handle
 * @param[in] cmd: command id
 * @param[in] arg: input data
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static long calib_fops_ioctl(struct file *p_file, uint32_t cmd, unsigned long arg)
{
	int32_t rc = 0;
	struct calib_dev_s *p_ctx = &calib_dev_ctx;
	camera_calib_t pcalib;
#ifdef __QNX__
	calib_buf_t share_info;
#endif
	struct os_dev *dev = NULL;

	osal_mutex_lock(&p_ctx->fops_lock);

	if (arg == (unsigned long)0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_arg;
	}

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case AC_CALIB_INIT: {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_from_app((void *)&pcalib, (void __user *)arg, sizeof(camera_calib_t))) {
			sen_err(dev, "copy data is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}

		dev = sensor_osdev_get(pcalib.flow_id);
		if (pcalib.flow_id >= (uint32_t)(SENSOR_IQ_MAX_CTX_NUM)) {
			sen_err(dev, "[flow%d] is max than %d.", pcalib.flow_id, SENSOR_IQ_MAX_CTX_NUM);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_arg;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],        ## violation reason SYSSW_V_11.4_01
		rc = calib_create(&pcalib, (int64_t)p_file);
	} break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case AC_CALIB_RELEASE: { /*PRQA S 0591, 4513*/ /*linux macro*/
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_from_app((void *)&pcalib, (void __user *)arg, sizeof(camera_calib_t))) {
			sen_err(dev, "copy data is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}

		dev = sensor_osdev_get(pcalib.flow_id);
		if (pcalib.flow_id >= (uint32_t)(SENSOR_IQ_MAX_CTX_NUM)) {
			sen_err(dev, "[flow%d] is max than %d.", pcalib.flow_id, SENSOR_IQ_MAX_CTX_NUM);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_arg;
		}

		rc = calib_destory(pcalib.flow_id);
	} break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case AC_CALIB_TOTAL_SIZE: { /*PRQA S 0591,4513*/ /*linux macro*/
		uint32_t calib_total_size = IQ_CALIBRATION_TOTAL_SIZE;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_to_app((void __user *)arg, (void *)&calib_total_size, sizeof(uint32_t))) {
			sen_err(NULL, "copy data is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
	} break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case AC_CALIB_GET_VERSION: { /*PRQA S 0591,4513*/ /*linux macro*/
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_to_app((void __user *)arg, (void *)&p_ctx->ver, sizeof(p_ctx->ver))) {
			sen_err(NULL, "copy version is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
	} break;
#ifdef __QNX__
	case AC_CALIB_GET_MAP_SHARE: {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_from_app((void *)&share_info, (void __user *)arg, sizeof(share_info))) {
			sen_err(NULL, "copy share_info is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
		rc = sen_get_buffer_handle(&share_info, p_file->peer_pid);
		if (rc != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_to_app((void __user *)arg, (void *)&share_info, sizeof(share_info))) {
			sen_err(NULL, "copy share_info is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
	} break;
	case AC_CALIB_PUT_MAP_SHARE: {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (osal_copy_from_app((void *)&share_info, (void __user *)arg, sizeof(share_info))) {
			sen_err(NULL, "copy share_info is failed.");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
		rc = sen_put_buffer_handle(&share_info);
		if (rc != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_copy;
		}
	} break;
#endif
	default:
		rc = CALIB_CMD_ERR;
		break;
	}

	osal_mutex_unlock(&p_ctx->fops_lock);
	return rc;

err_arg:
	rc = CALIB_NULL_ERR;
	osal_mutex_unlock(&p_ctx->fops_lock);
	return rc;
err_copy:
	rc = CALIB_COPY_ERR;
	osal_mutex_unlock(&p_ctx->fops_lock);
	return rc;
}


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int calib_dev_s_init(struct calib_dev_s *p_ctx)
{
	int ret = 0;

	static struct file_operations calib_fops = {
		.owner = THIS_MODULE,
		.open = calib_fops_open,
		.release = calib_fops_release,
		.read = calib_fops_read,
		.write = calib_fops_write,
		.unlocked_ioctl = calib_fops_ioctl,
		.compat_ioctl = calib_fops_ioctl,
	};

#if defined(__linux__)
	struct device *dev;
    ret = alloc_chrdev_region(&p_ctx->devno, 0, 1, p_ctx->dev_name);
    if (ret < 0) {
        sen_err(NULL, "alloc_chrdev_region failed, ret: %d", ret);
        return ret;
    }

	cdev_init(&p_ctx->calib_cdev, &calib_fops);
	p_ctx->calib_cdev.owner = THIS_MODULE;

    ret = cdev_add(&p_ctx->calib_cdev, p_ctx->devno, 1);
    if (ret < 0) {
        sen_err(NULL, "cdev_add failed, ret: %d", ret);
        unregister_chrdev_region(p_ctx->devno, 1);
        return ret;
    }

	p_ctx->calibclass = class_create(THIS_MODULE, p_ctx->dev_name);
	dev = device_create(p_ctx->calibclass, NULL, MKDEV(MAJOR(p_ctx->devno), 0u), NULL, p_ctx->dev_name);
	if (IS_ERR((void *)dev)) {
		class_destroy(p_ctx->calibclass);
		unregister_chrdev_region(p_ctx->devno, 1);
		return -EINVAL;
	}
	p_ctx->dev_minor_id = 0;
#elif defined(__QNX__)
	p_ctx->calib_dev.minor = MISC_DYNAMIC_MINOR;
	p_ctx->calib_dev.fops = &calib_fops;
	p_ctx->calib_dev.cdev.io_size = 512*1024;
	p_ctx->calib_dev.cdev.pool_attr.hi_water = 6U;
	ret = misc_register(&p_ctx->calib_dev);
	if (ret != 0) {
		sen_err(NULL, "register CALIB device failed, ret: %d", ret);
		return ret;
	}
	p_ctx->dev_minor_id = p_ctx->calib_dev.minor;
#endif

	osal_mutex_init(&p_ctx->fops_lock);
	p_ctx->dev_inited = 1;

	sen_debug(NULL, "calib_dev_s(%s) v%u.%u init OK.",
		p_ctx->dev_name, p_ctx->ver.major, p_ctx->ver.minor);

	return ret;
}

static void sensor_iq_ctx_destory(void)
{
	uint32_t i = 0;
	sensor_iq_ctx_ptr_t calib_ptr = NULL;

	for (i = 0; i < SENSOR_IQ_MAX_CTX_NUM; i++) {
		calib_ptr = sensor_iq_get_ctx(i);
		if (calib_ptr != NULL) {
			calib_ptr->calib.calib_mem_size = 0;
			memset(calib_ptr, 0, sizeof(sensor_iq_ctx_t));
		}
	}
}

static int32_t sensor_iq_ctx_create(void)
{
	int32_t ret = 0;
	uint32_t i = 0;
	sensor_iq_ctx_ptr_t calib_ptr = NULL;

	for (i = 0u; i < SENSOR_IQ_MAX_CTX_NUM; i++) {
		calib_ptr = sensor_iq_get_ctx(i);
		if (calib_ptr != NULL) {
			calib_ptr->flow_id = i;
			calib_ptr->calib.calib_mem_size = SENSOR_IQ_MAX_CALIB_DATA_SIZE;
		}
	}

	return ret;
}

static void sensor_iq_init_common_ops(void)
{
	sensor_iq_init_ops();
}

/**
 * @NO{S10E02C09}
 * @ASIL{B}
 * @brief init sensor iq calibration node
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t sensor_iq_calib_dev_init(void)
{
	int32_t ret = 0;

	// ctx info init
	ret = sensor_iq_ctx_create();

	// dev info init
#if defined(__QNX__)
	calib_dev_ctx.calib_dev.name = CHARDEV_CALIB_NAME;
#endif
	calib_dev_ctx.dev_name = CHARDEV_CALIB_NAME;
	ret = calib_dev_s_init(&calib_dev_ctx);
	if (ret != 0) {
		sen_err(NULL, "calib_dev_s_init failed for dev: %s.", calib_dev_ctx.dev_name);
	} else {
		sensor_iq_init_common_ops();
	}

	return ret;
}

/**
 * @NO{S10E02C09}
 * @ASIL{B}
 * @brief deinit sensor iq calibration node
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void sensor_iq_calib_dev_destroy(void)
{
	sensor_iq_ctx_destory();

	if (calib_dev_ctx.dev_inited) {
#if defined(__linux__)
		device_destroy(calib_dev_ctx.calibclass, calib_dev_ctx.devno);
		class_destroy(calib_dev_ctx.calibclass);
		cdev_del(&calib_dev_ctx.calib_cdev);
		unregister_chrdev_region(calib_dev_ctx.devno, 1);
#elif defined(__QNX__)
		misc_deregister(&calib_dev_ctx.calib_dev);
#endif
		calib_dev_ctx.dev_inited = 0;
	} else {
		sen_debug(NULL, "dev not inited, do nothing.");
	}
}
