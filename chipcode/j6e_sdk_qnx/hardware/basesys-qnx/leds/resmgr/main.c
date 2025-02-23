#include "led_resmgr.h"

#include <ioctl.h>

//extern uint32_t resmgr_count;
//extern osal_list_head_t g_led_list;

#define osal_list_for_each_safe_reverse(pos, n, head) \
    for (pos = (head)->prev, n = pos->prev; pos != (head); \
         pos = n, n = pos->prev)

uint32_t j6_led_init(void)
{
    struct platform_device *pdev = NULL;
	osal_list_head_init(&g_led_list);
    resmgr_count = 0;
    pdev = qnx_drv_register_device("led", "gpio-leds", led_probe);
	if (pdev == NULL) {
		osal_pr_err("Can not find led device\n");
        return -1;
	}
    return 0;
}
/*
static led_resmgr_t *form_num_to_res(uint32_t led_num, uint32_t *led_n)
{
	osal_list_head_t *pos, *pos_n;
	led_resmgr_t *led_res;
	int num = led_num; 

	osal_list_for_each_safe_reverse(pos, pos_n, &g_led_list){
		led_res = (led_resmgr_t *)osal_list_entry(pos, led_resmgr_t, list);
		if (led_res != NULL) {
			if (num <= led_res->led_count ) {
				*led_n = num;
				return led_res;
			}
			else
				num = num - led_res->led_count;
		}
	}
	return NULL;
}*/

static uint32_t led_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	iofunc_ocb_t *ocb;
	uint32_t ret;
	led_cdev_t *led_cdev = ((led_attr_t *)handle)->cdev;
	led_head_t *led_head;

	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		LED_LOGE("can't alloc ocb mem.\n");
		return -ENOMEM;
	}

	led_head = (led_head_t *)calloc(1, sizeof(led_head_t));
	if (led_head == NULL) {
		LED_LOGE("can't alloc led_head mem.\n");
		free(ocb);
		return -ENOMEM;
	}
	led_head->led_requested_head.next = &led_head->led_requested_head;
	led_head->led_requested_head.prev = &led_head->led_requested_head;
	pthread_spin_init(&led_head->lock, PTHREAD_PROCESS_SHARED);
	led_cdev->led_head = led_head;
	ocb->reserved = (void *)led_cdev;
	ret = iofunc_ocb_attach(ctp, msg, ocb, &led_cdev->qnx_dev.hdr, NULL);
	if (ret != 0) {
		LED_LOGE("iofunc_ocb_attach error.\n");
		free(ocb);
		free(led_head);
		return ret;
	}
	return 0;
}

static uint32_t led_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	led_requested_t *led_request, *n;
	led_cdev_t *led_cdev = (led_cdev_t *)ocb->reserved;
	led_resmgr_t *led_res;
	led_head_t *led_head = led_cdev->led_head;
	/*
	 * It will only be called once when the process crashes, so there is no need to lock
	 */
	osal_list_for_each_entry_safe(led_request, n, &led_head->led_requested_head, list) {
		osal_list_del(&led_request->list);
        led_res->led_used_mask = led_res->led_used_mask & !(1 << led_request->led);
		free(led_request);
	}
	iofunc_ocb_detach(ctp, ocb);
	pthread_spin_destroy(&led_head->lock);
	free(led_head);
	free(ocb);
	return 0;
}

static int32_t led_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	uint32_t            status = 0;
	uint32_t            dcmd;
	uint32_t           nbytes = sizeof(uint32_t);
	led_cdev_t     *led_cdev = NULL;
	led_head_t     *led_head = NULL;
	led_resmgr_t      *led_res = NULL;
	led_common_t      *packet;
	uint32_t 		nled;
	led_opt_t		*led_opt = NULL;
	if (ocb == NULL) {
		LED_LOGE("ocb NULL pointer\n");
		return -EFAULT;
	}
	led_cdev = (led_cdev_t *)ocb->reserved;
	if (led_cdev == NULL) {
		LED_LOGE("led_cdev NULL pointer\n");
		return -EFAULT;
	}
	led_head = (led_head_t *)led_cdev->led_head;
	if ((led_head == NULL)) {
		LED_LOGE("led_head or led_res NULL pointer\n");
		return -EFAULT;
	}

	status = iofunc_devctl_default(ctp, msg, ocb);
	if (status != _RESMGR_DEFAULT) {
		LED_LOGE("error, status: %d\n", status);
		return status;
	}

	dcmd = msg->i.dcmd;
	packet = (led_common_t*)_DEVCTL_DATA(msg->i);

	//led_res = form_num_to_res(packet->led_num, &nled); //可支持多个resource
	led_res = led_cdev->led_res;
	if (led_res == NULL) {
		LED_LOGE("led_res NULL pointer\n");
		return -EFAULT;
	}
	led_opt = led_res->ops;
	if (led_opt == NULL)
		return -EFAULT;
	switch (dcmd) {
		case DCMD_LED_REQUEST:
			if (led_opt->request != NULL)
				status = led_opt->request(led_res, nled, (void *)led_head);
			break;
		case DCMD_LED_FREE:
			if (led_opt->free != NULL)
				status = led_opt->free(led_res, nled, (void *)led_head);
			break;
		case DCMD_LED_SET_VALUE:
			if (led_opt->set_value != NULL)
				status = led_opt->set_value(led_res, nled, packet->val);
			break;
		case DCMD_LED_GET_VALUE:
			if (led_opt->get_value != NULL)
				status =led_opt->get_value(led_res, nled);
			break;
		case DCMD_LED_GET_STATUS:
			if (led_opt->get_stat != NULL)
				status = led_opt->get_stat(led_res);
			break;
		default:
			status = -ENOSYS;
	}
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.nbytes = nbytes;
	msg->o.ret_val = status;
	return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes));
}

int add_cdev(void *res)
{
    uint32_t status;
    led_attr_t *led_attr = NULL;
    led_cdev_t *cdev = NULL;
	led_resmgr_t *led_res = res;

    led_attr = (led_attr_t*)calloc(1, sizeof(led_attr_t));
    if(led_attr == NULL){
        LED_LOGE("led addr calloc failed\n");
        return -1;
    }

    cdev = (led_cdev_t*)calloc(1, sizeof(led_cdev_t));
    if(cdev == NULL){
        LED_LOGE("Led cdev calloc failed!\n");
        return -1;
    }

    /*
	 * Intialize the connect functions and I/O functions tables to
	 * their defaults and then override the defaults with the
	 * functions that we are providing.
	 */
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &cdev->qnx_dev.co_funcs,
		_RESMGR_IO_NFUNCS, &cdev->qnx_dev.io_funcs);

    cdev->qnx_dev.co_funcs.open = led_open;
	cdev->qnx_dev.io_funcs.devctl = led_devctl;
	cdev->qnx_dev.io_funcs.close_ocb = led_close_ocb;
	cdev->qnx_dev.name ="led";
    cdev->led_res = led_res;

    led_attr->cdev = cdev;
    status = register_led_dev(led_attr);
    if (status) {
		free(cdev->led_res);
		free(cdev->led_head);
		free(cdev);
		free(led_attr);
		LED_LOGE("get led resource fail\n");
		return -1;
	}

    /* Start the resource manager loop */
	while (!cdev->exit_flag) {
		if (cdev->qnx_dev.ctp == dispatch_block(cdev->qnx_dev.ctp)) {
			dispatch_handler(cdev->qnx_dev.ctp);
		} else {
			cdev->exit_flag = true;
		}
	}
	status = unregister_led_dev(led_attr);
	if (status) {
		LED_LOGE("unregister_led_dev fail\n");
	}
	free(cdev->led_res);
	free(cdev);
	free(led_attr);
	LED_LOGE("led driver abnormal exit\n");
	return -EXIT_FAILURE;
    //From my point add cdev should add into probe function
}

int main(int argc, char *argv[])
{
	
	pthread_t tid[MAX_RESMGR_COUNT];
	int i = 0;
	int ret;
	ret = j6_led_init();
    if(ret != 0){
        LED_LOGE("led device init failed\n");
        return -1;
    }

	osal_list_head_t *pos, *pos_n;
	led_resmgr_t *led_res;

	osal_list_for_each_safe_reverse(pos, pos_n, &g_led_list){
		led_res = (led_resmgr_t *)osal_list_entry(pos, led_resmgr_t, list);
		if (led_res != NULL) {
			ret = pthread_create(&tid[i], NULL, add_cdev, led_res);
			i++;
		}
	}
	if(i == 0){
		LED_LOGE("No LED resource on led list\n");
		return -ENODEV;
	}
	while(1) {
        osal_msleep(100000);
    }

	return add_cdev(led_res);
}