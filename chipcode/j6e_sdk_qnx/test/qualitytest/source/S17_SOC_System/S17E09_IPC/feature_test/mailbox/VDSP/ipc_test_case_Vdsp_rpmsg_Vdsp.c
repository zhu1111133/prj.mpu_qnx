#include <string.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include "driver/platform.h"

#include "ipc_func_vdsp.h"

#define RPMASG_SIZE			(32)
#define MAX_PARAM			(8)


extern XosEvent event_sync;
rpmsg_handle *handle = NULL;
uint32_t rpmsg_server_tc_flag;
struct rpmsg_data
{
    struct ipc_instance_cfg *cfg;
    int32_t chan_id;
    int32_t instance_id;
    int32_t case_id;
	uint64_t send_size;
    uint32_t send_num;
};
void test_case()
{
	int ret = 0;
	struct rpmsg_data mydata;

#ifdef CONFIG_VDSP0
	ret = hb_rpmsg_start_server("dcore0_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
	}

	rpmsg_server_tc_flag = 1;
#elif CONFIG_VDSP1
	ret = hb_rpmsg_start_server("dcore1_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
	}

	rpmsg_server_tc_flag = 1;
#else
#endif
    xos_event_set(&event_sync, 0x2);

    while (1) {
		ret = hb_rpmsg_recv(handle, (char *)&mydata, sizeof(mydata));
		if (ret < 0) {
			DSP_ERR("[ERROR]AUTOTEST_DSP:hb_rpmsg_recv,cmd is NULL\n");
			break;
		}else{
			if(mydata.case_id == 0){
				vdsp_Ipc_Send_Func(mydata.instance_id,mydata.chan_id,mydata.cfg,mydata.send_size,mydata.send_num);
			}else if (mydata.case_id == 1){
				vdsp_Ipc_Recv_Func(mydata.instance_id, mydata.cfg);
			}

		}


    }

}
