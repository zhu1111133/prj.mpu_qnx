#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <sys/ioctl.h>
#include <rpmsg_lib.h>
#include <sys/time.h>
#include <getopt.h>
#include "hb_ipc_interface.h"
#include "ipc_func_vdsp.h"

#define DSP0_TC_SERVER_NAME	"dcore0_rpmsg_op"
#define DSP1_TC_SERVER_NAME	"dcore1_rpmsg_op"

static struct rpmsg_handle *handle = NULL;

/*define pool cfg*/
struct ipc_pool_info ipc_shm_cfg_buf_pools[8] = {
    [0 ... 7] = {
        .num_bufs = 5,
        .buf_size = 1024,
    }
};
/*define channlel cfg*/
for (int i = 0; i < 8; i++)
{
    ipc_shm_cfg_channels[i] = (ipc_channel_info){
        .num_pools = 1,
        .pools = &ipc_shm_cfg_buf_pools[i],
        .recv_callback = data_chan_rx_cb,
        .userdata = NULL,
    };
};
struct ipc_instance_info custom_cfg = {
    .data_local_addr = 0xCF530000,
    .data_remote_addr = 0xCF510000,
    .data_size = 0x20000,
    .ctrl_local_addr = 0xc980900,
    .ctrl_remote_addr = 0xc980700,
    .ctrl_size = 0x188,
    .num_chans = 8,
    .chans = ipc_shm_cfg_channels,
};
/*define custom_cfg*/
custom_cfg_instances = {
    .timeout = 10000,
    .trans_flags = 0x5,
    .mbox_chan_idx = 0,
    .custom_cfg = custom_cfg,

};

typedef struct rpmsg_data
{
    ipc_instance_cfg *cfg;
    int32_t chan_id;
    int32_t instance_id;
    int32_t case_id;
    uint64_t send_size;
    uint32_t send_num;
};

int main(int argc, char* argv[]){
    int32_t ret = 0, dspMode = 0, cfgMode = 0;
    struct rpmsg_data mydata;
    while ((opt = getopt(argc, argv, "m:t:f:M:d:c:i:s:a:b:")) != -1) {
        switch (opt) {
            case 't':
                mydata.cfg->timeout = atoi(optarg);
                break;
            case 'f':
                mydata.cfg->trans_flags = atoi(optarg);
                break;
            case 'M':
                mydata.cfg->mailbox_chan_id = atoi(optarg);
                break;
            case 'd':
                dspMode = atoi(optarg);
                break;
            case 'c':
                mydata.chan_id = atoi(optarg);
                break;
            case 'i':
                mydata.instance_id = atoi(optarg);
                break;
            case 's':
                mydata.case_id = atoi(optarg);
                break;
            case 'a':
                mydata.send_size = atoi(optarg);
                break;
            case 'b':
                mydata.send_num = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Usage: %s [-m cfg_mode] [-t timeout] [-f trand_flag] [-M mbox_chan_idx] [-d dsp_mode]\n", argv[0]);
                break;
        }
    }
    /*rpmsg send cfg*/
    if (dspMode == 0)
    {
        ret = hb_rpmsg_connect_server(DSP0_TC_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle);
    }else{
        ret = hb_rpmsg_connect_server(DSP1_TC_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle);
    }
	if (ret < 0) {
		printf("connect dcore0_rpmsg_op fail\n");
		return ret;
	}

	ret = hb_rpmsg_send(handle, (const char *)&mydata, size_of(mydata));
	if (ret < 0){
		printf("hb_rpmsg_send failed\n");
		return ret;
	}
	ret = hb_rpmsg_disconnect_server(handle);
	if (ret < 0) {
		printf("hb_rpmsg_disconnect_server fail\n");
		return ret;
	}
}
