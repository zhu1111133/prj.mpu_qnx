
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <sys/types.h>
// #include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
// #include <sys/time.h>
#include <errno.h>
// #include <sys/ioctl.h>
#include <rpmsg_lib.h>
#include <hb_mem_mgr.h>
// #include <sys/syscall.h>
#include <stdlib.h>
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[VdspDevcontrolTest]"


#define VDSP_SMMU_EXP_ADDR			(0x08090000)

uint64_t g_u_size = 64 * 1024;
uint64_t g_p_va=0;
uint64_t g_p_iova=0;



int test_vdsp_control_timesync(const char* serverName, const char* message)
{
	uint32_t *ptr = 0;
	// uint32_t time_s = 0;
	char buf[64] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t buf_size = g_u_size;
	struct timespec tv;
	int32_t vdsp_id = 0;
	int32_t ret = 0;
	struct rpmsg_handle *handle = NULL;
	char* message1 = new char[RPMSG_SIZE];
	char* message2 = new char[RPMSG_SIZE];

	hb_vdsp_init(vdsp_id);
	hb_vdsp_mem_alloc(vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova);
	ptr = (uint32_t *)g_p_va;
	memset((void *)g_p_va, 0, buf_size);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	//before sync systime
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	snprintf(message1, RPMSG_SIZE, "%s#%lu", message, g_p_iova);
	printf("message1 = %s \n", message1);

    // Assuming RPMSG_TRANS_SIZE is the correct size for your message
    ret = hb_rpmsg_send(handle, message1, RPMSG_SIZE);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_SIZE);
    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	printf("%s-%d ptr %u\n", __func__, __LINE__, *ptr);
	hb_rpmsg_disconnect_server(handle);

	sleep(15);

	//after sync systime
	clock_gettime(CLOCK_REALTIME, &tv);
	printf("%s-%d current_time.tv_sec %ld\n", __func__, __LINE__, tv.tv_sec);

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
	if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	snprintf(message2, RPMSG_SIZE, "%s#%lu", message, g_p_iova);
	printf("message2 = %s \n", message2);

	ret = hb_rpmsg_send(handle, message2, 64);
    ret = hb_rpmsg_recv(handle, (char *)buf, 64);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);

    usleep(1000);
    hb_rpmsg_disconnect_server(handle);
	hb_vdsp_mem_free(vdsp_id, g_p_va);
	hb_vdsp_deinit(vdsp_id);
	return 0;
}
