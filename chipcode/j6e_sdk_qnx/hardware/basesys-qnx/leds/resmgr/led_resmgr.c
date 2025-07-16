#include <stdlib.h>
#include <hw/led_common.h>
#include <sys/sysctl.h>
#include <sys/resource.h>
#include "led_resmgr.h"
#include "get_loading.h"

osal_list_head_t g_led_list;

uint32_t resmgr_count;

uint32_t register_led_dev(led_attr_t *led_attr)
{
    led_qnx_t *pdev = &led_attr->cdev->qnx_dev;
    led_resmgr_t *led_res = led_attr->cdev->led_res;
    uint32_t device_id;
    uint32_t ret;
    char path_and_name[MAX_NAME_LEN] = {'\0'};

    if(pdev == NULL){
        LED_LOGE("Null pointer of led qnx device\n");
        return -EFAULT;
    }

    if(-1 == ThreadCtl(_NTO_TCTL_IO, 0)){
        LED_LOGE("ThreadCtl failed: %s.\n", strerror(errno));
        return -EIO;
    }

    /*
	 * Single_instance
	 * Ensure that the driver is not already running
	 * Request a minor number of 0
	 * If we get it, we're the first instantiation.
	 * and also the attached name will be registered under
	 * /dev/name/local/...
	 */
	if (name_attach(NULL, pdev->name, 0) == NULL) {
		LED_LOGE("device '%s' attach error!\n", pdev->name);
		return -EIO;
	}

	/*
	 * Set the mode to 0666 (R/W)
	 * Note leading 0 for octal -------v
	 */
	iofunc_attr_init(&pdev->hdr, S_IFCHR | 0666, NULL, NULL);
	IOFUNC_NOTIFY_INIT(pdev->notify);

	/*
	 * Set up the resource manager attributes structure, we'll
	 * use this as a way of passing information to resmgr_attach().
	 * For now, we just use defaults.
	 */
	memset(&pdev->rattr, 0, sizeof (pdev->rattr));
	pdev->rattr.msg_max_size = MAX_MSG_SIZE;  // max size of a message

	/*
	 * allocate and initialize a dispatch structure for use by
	 * our main loop dispatch layer:select,pulse,message handler
	 */
	pdev->dpp = dispatch_create();
	if (pdev->dpp == NULL) {
		LED_LOGE("couldn't dispatch_create: %s.\n", strerror(errno));
		return -EXIT_FAILURE;
	}
	/*
	 * Call resmgr_attach to register our prefix(path and file) with the
	 * process manager, and also to let it know about our
	 * connect and I/O functions.
	 * On error, returns -1 and errno is set.
	 */
    if(led_res ==NULL){
        LED_LOGE("led_res is null\n");
        return -ENODEV;
    }
	snprintf(path_and_name, sizeof(path_and_name), "/dev/%s%d", pdev->name, led_res?led_res->resmgr_id: 0);
	device_id = resmgr_attach(pdev->dpp, &pdev->rattr, path_and_name,
		_FTYPE_ANY, 0, &pdev->co_funcs, &pdev->io_funcs, led_attr);
	if (device_id == -1) {
		LED_LOGE("couldn't attach pathname, error: %s\n", strerror(errno));
		ret = dispatch_destroy(pdev->dpp);
		if (ret == -1) {
			LED_LOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
		}
		return -EINVAL;
	}
	pdev->id = device_id;

	pdev->ctp = dispatch_context_alloc(pdev->dpp);
	if (pdev->ctp == NULL) {
		LED_LOGE("Dev %s register failed!\n", pdev->name);
		ret = resmgr_detach(pdev->dpp, device_id, 0);
		if (ret == -1) {
			LED_LOGE("Failed to remove pathname from the pathname space.\n");
		}
		ret = dispatch_destroy(pdev->dpp);
		if (ret == -1) {
			LED_LOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
		}
		return -EXIT_FAILURE;
	}
	LED_LOGD("Dev %s registered @ %s with id %d\n", pdev->name,
				path_and_name, pdev->id);
	return EOK;
}

uint32_t unregister_led_dev(led_attr_t *led_attr)
{
    int32_t  ret1;
	int32_t  ret2;
	led_qnx_t* pdev = &led_attr->cdev->qnx_dev;

	if (pdev == NULL) {
		LED_LOGE("NULL pointer\n");
		return -EXIT_FAILURE;
	}
	dispatch_context_free(pdev->ctp);
	ret1 = resmgr_detach(pdev->dpp, pdev->id, 0);
	if (ret1 == -1) {
		LED_LOGE("Failed to remove pathname from the pathname space.\n");
	}
	ret2 = dispatch_destroy(pdev->dpp);
	if (ret2 == -1) {
		LED_LOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
	}
	return ret1 | ret2;
}

uint32_t led_stat_sync(led_resmgr_t *led_resmgr)
{
    //TODO: sync from gpio get direction and gpio get value
    return 0;
}

uint32_t led_request(void *led_resmgr, uint32_t led_n, void* led_request_head)
{
    led_resmgr_t *led_res = (led_resmgr_t*)led_resmgr;
    led_requested_t *led_request;
    led_head_t *led_req_head = (led_head_t*)led_request_head;

    if(led_n >= led_res->led_count || led_n < 0){
        LED_LOGE("Invailed led number\n");
        return -ENODEV;
    }

    led_request = (led_requested_t*)malloc(sizeof(led_requested_t));
    if(NULL == led_request){
        LED_LOGE("led request device failed!\n");
        return -ENOMEM;
    }

    memset(led_request, 0, sizeof(led_requested_t));

    pthread_spin_lock(&led_req_head->lock);
    if(led_res->led_used_mask & (1 << led_n)){
        pthread_spin_unlock(&led_req_head->lock);
        free(led_request);
        LED_LOGE("led node is in use\n");
        return -EBUSY;
    }
    led_res->led_used_mask = led_res->led_used_mask | (1 << led_n);
    led_request->led = led_n;
    led_request->res = led_res;
    osal_list_add(&led_request->list, &led_req_head->led_requested_head);
    

    pthread_spin_unlock(&led_req_head->lock);

    pthread_spin_lock(&led_res->bank_lock);
    // gpio request
    if(gpio_request(led_res->led_gpionum[led_n]) != 0){
        printf("gpio %d request failed\n", led_n);
        return -EBUSY;
    }
    pthread_spin_unlock(&led_res->bank_lock);

    return EOK;
}

uint32_t led_free(void *led_resmgr, uint32_t led_n, void* led_request_head)
{
    led_resmgr_t *led_res = (led_resmgr_t*)led_resmgr;
    led_head_t *led_req_head = (led_head_t*)led_request_head;
    led_requested_t *led_request, *n;

    if(led_n >= led_res->led_count || led_n < 0){
        LED_LOGE("Invailed led number\n");
        return -ENODEV;
    }

    //pthread_spin_lock(&led_req_head->lock);
    if(led_res->led_used_mask & (1 << led_n) == 0){
        pthread_spin_unlock(&led_req_head->lock);
        free(led_request);
        LED_LOGE("led node is not in use don't need to free\n");
        return -ENODEV;
    }

    osal_list_for_each_entry_safe(led_request, n, &led_req_head->led_requested_head, list){
        if(led_request->led == led_n){
            osal_list_del(&led_request->list);
            led_res->led_used_mask = led_res->led_used_mask & !(1 << led_n);
            pthread_spin_unlock(&led_req_head->lock);
            free(led_request);

            pthread_spin_lock(&led_res->bank_lock);
            // gpio free
            if(gpio_free(led_res->led_gpionum[led_n]) != 0){
                printf("gpio %d free failed\n", led_n);
                return -EBUSY;
            }
            pthread_spin_unlock(&led_res->bank_lock);

            return EOK;
        }
    }
    pthread_spin_unlock(&led_req_head->lock);
    LED_LOGE("seems not be added to used list\n");
    return EBUSY;
}


uint32_t led_getval(void *led_resmgr, uint32_t led_n)
{
    led_resmgr_t *led_res = (led_resmgr_t*)led_resmgr;

    if(led_n >= led_res->led_count || led_n < 0){
        LED_LOGE("Invailed led number\n");
        return -ENODEV;
    }
/*
    if(!led_res->led_used_mask){
        LED_LOGE("led device is not requesed yet\n");
        return -ENODEV;
    }

    led_stat_sync(led_res);*/

    return led_res->led_cur_mask & (1 << led_n);
}

uint32_t led_setval(void *led_resmgr, uint32_t led_n, uint32_t led_val)
{
    uint32_t ret;
    led_resmgr_t *led_res = (led_resmgr_t*)led_resmgr;
    uint32_t cur_val;
    
    if(led_n >= led_res->led_count || led_n < 0){
        LED_LOGE("Invailed led number\n");
        return -ENODEV;
    }

    if(!(led_res->led_used_mask & (1 << led_n))){
        LED_LOGE("led device is not requesed yet\n");
        return -ENODEV;
    }
    
    led_stat_sync(led_res);
    cur_val = led_getval(led_res, led_n);

    if(cur_val == led_val){
        LED_LOGI("led has already in %d", led_val);
        return EOK;
    }

    pthread_spin_lock(&led_res->bank_lock);
    ret = gpio_set_value(led_res->led_gpionum[led_n],(led_res->led_stat_mask & 1 << led_n)?led_val:!led_val);
    if(ret != EOK){
        LED_LOGE("led set value failed\n");
        return ret;
    }
    pthread_spin_unlock(&led_res->bank_lock);

    if(led_val == 0){
        led_res->led_cur_mask = led_res->led_cur_mask & !(1 << led_n);
    }else{
        led_res->led_cur_mask = led_res->led_cur_mask | 1 << led_n;
    }
    
    return EOK;
}

uint32_t led_getstat(void *led_resmgr)
{
    led_resmgr_t *led_res = (led_resmgr_t*)led_resmgr;

    return led_res->led_used_mask;
}

static const led_opt_t j6_led_ops = {
    .request = led_request,
    .free = led_free,
    .set_value = led_setval,
    .get_value = led_getval,
    .get_stat = led_getstat,
};
/* timer not work change to msleep
static osal_timer_fn_ret_t trigger_func(void *data)
{
    led_res_with_id_t *led_id = (led_res_with_id_t *)data;
    int interval = 0;
    
    led_setval(led_id->res, led_id->led_n, !led_getval(led_id->res, led_id->led_n));

    osal_spin_lock(&cur_load.lock);
    interval = 100000 + (100 - cur_load.load) * 4000;
    osal_spin_unlock(&cur_load.lock);

    osal_timer_restart(led_id->timer, interval);
    return 0;
}*/

static uint32_t trigger_func1(void *data)
{
    led_res_with_id_t *led_id = (led_res_with_id_t *)data;
    int interval = 0;
    
    led_setval(led_id->res, led_id->led_n, !led_getval(led_id->res, led_id->led_n));

    interval = 50 + (100 - cur_load.load) * 8;
    osal_msleep(interval);
    trigger_func1(data);

    return 0;
}

static int heartbeat_trigger(void *led_gpio)
{
    led_res_with_id_t *led_id = (led_res_with_id_t *)led_gpio;
    osal_timer_t *trig_timer;
    
    LED_LOGD("Hello  there !! LED %s with id %d is set as heartbeat trigger\n", led_id->led_name, led_id->led_n);

    trig_timer = osal_malloc(sizeof(osal_timer_t));
    led_id->timer = trig_timer;

    if(gpio_request(led_id->res->led_gpionum[led_id->led_n]) != 0){
        printf("gpio %d request failed\n", led_id->led_n);
        return -EBUSY;
    }
/* timer is not work use msleep instead
    osal_timer_init(trig_timer, &trigger_func, led_id);
    osal_timer_start(led_id->timer, 1000000);
    trigger_func(led_id);
*/
    pthread_t load_tid;
    pthread_create(&load_tid, NULL, top, NULL);
    trigger_func1(led_id);

    while(1){
        osal_msleep(100000);
    }

    led_id->res->led_used_mask = led_id->res->led_used_mask & !(1 << led_id->led_n);
           
    // gpio free
    if(gpio_free(led_id->res->led_gpionum[led_id->led_n]) != 0){
        printf("gpio %d free failed\n", led_id->led_n);
        return -EBUSY;
    }

    return 0;
}
int led_probe(struct platform_device *pdev)
{
    struct device_node *np, *sub_np;
	struct device *dev;
	np = pdev->dev.of_node;
	dev = &(pdev->dev);
    led_resmgr_t *led_res;
	int reset;
    int gpio_active_stat = GPIO_ACTIVE_HIGH;
    int count = 0;
    int led_default_stat = LED_OFF;

    const char* default_trigger;
    pthread_t tid[MAX_LED_COUNT];
    led_res_with_id_t *led_id;

    led_res = osal_malloc(sizeof(led_resmgr_t));
    if(led_res == NULL){
        LED_LOGE("led_resmgr malloc failed.\n");
        return -ENOMEM;
    }

    if(pdev == NULL){
        LED_LOGE("pdev is null!\n");
        return -ENODEV;
    }
    if(np == NULL){
        LED_LOGE("np is null\n");
        return -ENODEV;
    }

    led_res->led_count = 0;
    led_res->led_used_mask = 0xFFFF;
    led_res->led_stat_mask = 0xFFFF;
    led_res->led_default_mask = 0x0;
    led_res->led_cur_mask = 0x0;
    
    osal_spin_init(&led_res->bank_lock);

    for_each_available_child_of_node(np, sub_np){
        if(!sub_np){
            LED_LOGE("Failed to find led node!\n");
            return -ENODEV;
        }
        LED_LOGD("add led: %s\n", sub_np->name);
        //TODO: 增加读label的接口
        of_property_read_u32_index(sub_np, "gpios", 0, &led_res->led_gpionum[count]);
        
        of_property_read_u32_index(sub_np, "gpios", 1, &gpio_active_stat);
        
        if(gpio_active_stat == 0){
            led_res->led_stat_mask = led_res->led_stat_mask & !(1 << count);
        }
        
        led_res->led_used_mask = led_res->led_used_mask  & !(1 << count);
        of_property_read_u32_index(sub_np, "default-state", 0, &led_default_stat);
        if(led_default_stat){
            led_res->led_default_mask = led_res->led_default_mask | (1 << count);
            led_res->led_cur_mask = led_res->led_cur_mask | (1 << count);
        }
         
     //   pthread_spin_unlock(&led_req_head->lock);

        pthread_spin_lock(&led_res->bank_lock);
        // gpio init
        if(gpio_request(led_res->led_gpionum[count]) != 0){
            printf("gpio %d request failed in probe\n", led_res->led_gpionum[count]);
            return -EBUSY;
        }
    
        if(gpio_direction_output(led_res->led_gpionum[count], gpio_active_stat?led_default_stat:!led_default_stat) != 0){
            printf("set direction failed in probe\n");
            return -1;
        }
        if(gpio_free(led_res->led_gpionum[count]) != 0){
            printf("gpio %d free failed in probe\n", led_res->led_gpionum[count]);
            return -EBUSY;
        }
        pthread_spin_unlock(&led_res->bank_lock);
        //support heartbeat trigger
        of_property_read_string(sub_np, "linux,default-trigger",&default_trigger);
        if(0 == strcmp(default_trigger, "heartbeat")){
            led_id = osal_malloc(sizeof(led_res_with_id_t));
            led_id->res = led_res;
            led_id->led_name = sub_np->name;
            led_id->led_n = count;
            led_res->led_used_mask = led_res->led_used_mask  | (1 << count);
            pthread_create(&tid[count], NULL, heartbeat_trigger, led_id);
        }

        count++;
        if(count >= MAX_LED_COUNT){
            break;
        }
    }
    led_res->led_count = count;
  //  led_res->led_cur_mask = led_res->led_default_mask;
    led_res->ops = &j6_led_ops;
    led_res->resmgr_id = resmgr_count++;

    if(g_led_list.next == NULL){
        LED_LOGE("g_led_list.next is NULL\n");
        return -1;
    }
    if(&led_res->list == NULL || &g_led_list == NULL){
        LED_LOGE("led_res->list or g_led_list  is NULL\n");
        return -1;
    }

    osal_list_add(&led_res->list, &g_led_list);

    return 0;
}


