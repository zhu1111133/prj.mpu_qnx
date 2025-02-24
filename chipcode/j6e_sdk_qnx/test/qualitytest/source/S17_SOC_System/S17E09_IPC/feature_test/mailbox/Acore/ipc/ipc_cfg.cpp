#include <stdint.h>
#include <string.h>
#include "ipc_cfg.h"
#include "../common/ipc_func.h"

struct ipc_pool_info poolcfg0[NUM_TEST_POOL] = {
	{
		/*0 MCU_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_pool_info poolcfg1[NUM_TEST_POOL] = {
	{
		/*0 MCU_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_pool_info poolcfg8[NUM_TEST_POOL] = {
	{
		/*0 MCU_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*2*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*3*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*4*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*5*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*6*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{
		/*7*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};
/*TEST_INS_TX/RX*/
struct ipc_pool_info poolcfg14[NUM_TEST_POOL] = {
	{
		/*0*/
		.num_bufs = 5,
		.buf_size = 1024,
	},
	{/*1*/},{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_pool_info poolcfg22[NUM_TEST_POOL] = {
	{
		/*0 VDSP_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{
		/*1 VDSP_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_pool_info poolcfg23[NUM_TEST_POOL] = {
	{
		/*0 VDSP_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{
		/*1 VDSP_TEST_INS*/
		.num_bufs = 8,
		.buf_size = 32,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_channel_info chancfg0[NUM_TEST_CHAN] = {
	{
		/*0 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg0[0],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg0[1],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_channel_info chancfg1[NUM_TEST_CHAN] = {
	{
		/*0 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg1[0],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg1[1],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};
struct ipc_channel_info chancfg8[NUM_TEST_CHAN] = {
	{
		/*0 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg8[0],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg8[1],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*2*/
		.num_pools = 1,
		.pools = &poolcfg8[2],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*3*/
		.num_pools = 1,
		.pools = &poolcfg8[3],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*4*/
		.num_pools = 1,
		.pools = &poolcfg8[4],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*5*/
		.num_pools = 1,
		.pools = &poolcfg8[5],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*6*/
		.num_pools = 1,
		.pools = &poolcfg8[6],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*7*/
		.num_pools = 1,
		.pools = &poolcfg8[7],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};
/*TEST_INS_TX/RX*/
struct ipc_channel_info chancfg27[NUM_TEST_CHAN] = {
	{
		/*0*/
		.num_pools = 1,
		.pools = &poolcfg14[0],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{/*1*/},{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

/*TEST_INS_VDSP*/
struct ipc_channel_info chancfg22[NUM_TEST_CHAN] = {
	{
		/*0 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg22[0],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*1 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg23[1],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

/*TEST_INS_VDSP*/
struct ipc_channel_info chancfg23[NUM_TEST_CHAN] = {
	{
		/*0 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg23[0],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		/*1 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg23[1],
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_instance_cfg usercfg[NUM_TEST_INSTANCE] = {
	{
		/*0*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 0,
		.custom_cfg = {
			/*0 MCU_TEST_INS*/
			.data_local_addr = 0,//mcusram
			.data_remote_addr = 0,
			.data_size = 0x400,
			.ctrl_local_addr = 0,//mcusram
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 2,
			.chans = &chancfg0[0],
		},
	},
	{
		/*1*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 1,
		.custom_cfg = {
			/*1 MCU_TEST_INS*/
			.data_local_addr = 0,//mcusram
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,//mcusram
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 2,
			.chans = &chancfg1[0],
		},
	},
	{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},
	{
		/*8*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 8,
		.custom_cfg = {
			/*1 MCU_TEST_INS*/
			.data_local_addr = 0,//mcusram
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,//mcusram
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 8,
			.chans = &chancfg8[0],
		},
	},
	{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},
	{
		/*14 TEST_INS_TX*/

	},
	{
		/*15 TEST_INS_RX*/

	},
	{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{
		/*22 TEST_INS_VDSP*/
		.timeout = 10000,
		.trans_flags = 0,
		.mbox_chan_idx = 22,
		.custom_cfg = {
			/*22 TEST_INS_VDSP*/
			.data_local_addr = 0x8078400,
			.data_remote_addr = 0x8078000,
			.data_size = 0x400,
			.ctrl_local_addr = 0x8078a00,
			.ctrl_remote_addr = 0x8078800,
			.ctrl_size = 0x200,
			.num_chans = 2,
			.chans = &chancfg22[0],
		},
	},
	{
		/*23 TEST_INS_VDSP*/
		.timeout = 10000,
		.trans_flags = 0,
		.mbox_chan_idx = 23,
		.custom_cfg = {
			/*23 TEST_INS_VDSP*/
			.data_local_addr = 0x8079400,
			.data_remote_addr = 0x8079000,
			.data_size = 0x400,
			.ctrl_local_addr = 0x8079a00,
			.ctrl_remote_addr = 0x8079800,
			.ctrl_size = 0x200,
			.num_chans = 2,
			.chans = &chancfg23[0],
		},
	},{/*24*/},{/*25*/},{/*26*/},
	{
		/*27*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 27,
		.custom_cfg = {
			/*27 TEST_INS_TX*/
			.data_local_addr = 0x0c9b0000,//mcusram
			.data_remote_addr = 0x0c9b4000,
			.data_size = 0x4000,
			.ctrl_local_addr = 0x0c9b8000,//mcusram
			.ctrl_remote_addr = 0x0c9b8200,
			.ctrl_size = 0x200,
			.num_chans = 1,
			.chans = &chancfg27[0],
		},
	},
	{
		/*28*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 28,
		.custom_cfg = {
			/*28 TEST_INS_RX*/
			.data_local_addr = 0x0c9b4000,//mcusram
			.data_remote_addr = 0x0c9b0000,
			.data_size = 0x4000,
			.ctrl_local_addr = 0x0c9b8200,//mcusram
			.ctrl_remote_addr = 0x0c9b8000,
			.ctrl_size = 0x200,
			.num_chans = 1,
			.chans = &chancfg27[0],
		},
	},
	{/*29*/},
	{/*30*/},{/*31*/},
};

