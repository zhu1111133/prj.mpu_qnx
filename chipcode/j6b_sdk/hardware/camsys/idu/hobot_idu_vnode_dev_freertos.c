#ifdef HOBOT_MCU_CAMSYS
static int32_t hobot_idu_probe(struct platform_device *pdev);
static int32_t hobot_idu_remove(struct platform_device *pdev);
static struct hobot_idu_dev* idu_dev[IDU_DEV_NUM];

static void set_hobot_idu_dev(int id, struct hobot_idu_dev* dev)
{
	idu_dev[id] = dev;
}

int idu_irq_init_os(struct hobot_idu_dev *idu, void *pdev)
{
	/*empty for freeRTOS*/
	return 0;
}

int idu_debug_init_os(struct hobot_idu_dev *idu) 
{
	/*empty for freeRTOS*/
	return 0;
}
void idu_dev_init_os(struct hobot_idu_dev* idu, void *pdev)
{
	idu->port = (int)pdev;
	set_hobot_idu_dev(id, idu);
}

static struct hobot_idu_dev* get_hobot_idu_dev_by_id(int id)
{
	struct hobot_idu_dev *ret = NULL;
	if (id < IDU_DEV_NUM) {
		ret = idu_dev[id];
	} else {
		vio_err("hobot_idu_dev id=%d out of range\n", id);
	}
	return ret;
}

static struct hobot_idu_dev* get_hobot_idu_dev_by_id(int id)
{
	struct hobot_idu_dev *ret = NULL;
	if (id < IDU_DEV_NUM) {
		ret = idu_dev[id];
	} else {
		vio_err("hobot_idu_dev id=%d out of range\n", id);
	}
	return ret;
}
static int32_t hobot_idu_remove(struct platform_device *pdev) /*PRQA S 3673*/
{
	int32_t		      ret = 0;
	uint32_t	      i;
	struct hobot_idu_dev *idu;

	if (pdev == NULL) {
		IDU_VNODE_ERR("pdev = NULL\n");
		return -EFAULT;
	}
	idu = get_hobot_idu_dev_by_id(pdev);

	for (i = 0; i < IDU_MAX_DEVICE; i++) {
		vio_unregister_device_node(&idu->vps_device[i]);
	}

	vio_dbg("idu-%pK remove start\n", pdev);
	idu->port = (int)pdev;
	set_hobot_idu_dev(idu->port, NULL);
	osal_free(idu);

	return ret;
}


int32_t mcu_hobot_idu_init(struct platform_device *pdev)
{
	return hobot_idu_probe(pdev);
}

int32_t mcu_hobot_idu_deinit(struct platform_device *pdev)
{
	return hobot_idu_remove(pdev);
}

void idu_isr(int id)
{
	idu_vnode_isr(id, get_hobot_idu_dev_by_id(id));
}
#endif
