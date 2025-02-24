#include "ipc-test-cfg.h"

/*TEST_INS_TX/RX*/
struct ipc_pool_info poolcfg2[NUM_TEST_POOL] = {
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

struct ipc_pool_info poolcfg3[NUM_TEST_POOL] = {
	{
		/*0*/
		.num_bufs = 8,
		.buf_size = 4096,
	},
	{/*1*/},{/*2*/},{/*3*/},{/*4*/},
	{/*5*/},{/*6*/},{/*7*/},{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_pool_info poolcfg6[NUM_TEST_POOL] = {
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

struct ipc_pool_info poolcfg7[NUM_TEST_POOL] = {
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

/*TEST_INS_TX/RX*/
struct ipc_channel_info chancfg2[NUM_TEST_CHAN] = {
	{
		/*0*/
		.num_pools = 1,
		.pools = &poolcfg2[0],
		.recv_callback = ipc_test_handler,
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


/*TEST_INS_TX/RX*/
struct ipc_channel_info chancfg3[NUM_TEST_CHAN] = {
	{
		/*0*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*1*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*2*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*3*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*4*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*5*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*6*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*7*/
		.num_pools = 1,
		.pools = &poolcfg3[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{/*8*/},{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},{/*22*/},{/*23*/},{/*24*/},
	{/*25*/},{/*26*/},{/*27*/},{/*28*/},{/*29*/},
	{/*30*/},{/*31*/},
};

struct ipc_channel_info chancfg6[NUM_TEST_CHAN] = {
	{
		/*0 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg6[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg6[1],
		.recv_callback = ipc_test_handler,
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

struct ipc_channel_info chancfg7[NUM_TEST_CHAN] = {
	{
		/*0 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg7[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*1 MCU_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg7[1],
		.recv_callback = ipc_test_handler,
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
struct ipc_channel_info chancfg22[NUM_TEST_CHAN] = {
	{
		/*0 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg22[0],
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*1 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg23[1],
		.recv_callback = ipc_test_handler,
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
		.recv_callback = ipc_test_handler,
		.userdata = NULL,
	},
	{
		/*1 VDSP_TEST_INS*/
		.num_pools = 1,
		.pools = &poolcfg23[1],
		.recv_callback = ipc_test_handler,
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

/*TEST_INS_TX/RX*/
struct ipc_channel_info chancfg28[NUM_TEST_CHAN] = {
	{
		/*0*/
		.num_pools = 1,
		.pools = &poolcfg2[0],
		.recv_callback = ipc_test_handler,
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

struct ipc_instance_cfg usercfg[NUM_TEST_INSTANCE] = {
	{/*0*/},{/*1*/},
	{
		/*2 TEST_INS_TX*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 2,
		.custom_cfg = {
			/*2 TEST_INS_TX*/
			.data_local_addr = 0xcf500000,
			.data_remote_addr = 0xcf504000,
			.data_size = 0x4000,
			.ctrl_local_addr = 0xc982800,
			.ctrl_remote_addr = 0xc982000,
			.ctrl_size = 0x800,
			.num_chans = 1,
			.chans = &chancfg2[0],
		},
	},
	{
		/*3 TEST_INS_RX*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 3,
		.custom_cfg = {
			/*3 TEST_INS_RX*/
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 8,
			.chans = &chancfg3[0],
		},
	},
		{
		/*4 TEST_INS_RX*/
		.timeout = 10000,
		.trans_flags = 0x1,
		.mbox_chan_idx = 4,
		.custom_cfg = {
			/*4 TEST_INS_RX*/
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 8,
			.chans = &chancfg3[0],
		},
	},
	{/*5*/},
	{
		/*6 MCU_TEST_INS*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 6,
		.custom_cfg = {
			/*6 MCU_TEST_INS*/
			.data_local_addr = 0xcf580000,//ddr
			.data_remote_addr = 0xcf584000,
			.data_size = 0x4000,
			.ctrl_local_addr = 0xc982000,//mcusram
			.ctrl_remote_addr = 0xc982800,
			.ctrl_size = 0x800,
			.num_chans = 2,
			.chans = &chancfg6[0],
		},
	},
	{
		/*7*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 7,
		.custom_cfg = 	{
			/*7 MCU_TEST_INS*/
			.data_local_addr = 0xcf590000,
			.data_remote_addr = 0xcf594000,
			.data_size = 0x4000,
			.ctrl_local_addr = 0xc983000,
			.ctrl_remote_addr = 0xc983800,
			.ctrl_size = 0x800,
			.num_chans = 2,
			.chans = &chancfg7[0],
		},
	},
	{
		/*8 TEST_INS_RX*/
		.timeout = 10000,
		.trans_flags = 0,
		.mbox_chan_idx = 8,
		.custom_cfg = {
			/*8 TEST_INS_RX*/
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 8,
			.chans = &chancfg3[0],// same with ins 3
		},
	},
	{/*9*/},
	{/*10*/},{/*11*/},{/*12*/},{/*13*/},{/*14*/},
	{/*15*/},{/*16*/},{/*17*/},{/*18*/},{/*19*/},
	{/*20*/},{/*21*/},
	{
		/*22 TEST_INS_VDSP*/
		.timeout = 10000,
		.trans_flags = 0,
		.mbox_chan_idx = 22,
		.custom_cfg = 	{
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
		.custom_cfg = 	{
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
			/*2 TEST_INS_TX*/
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 1,
			.chans = &chancfg2[0],
		},
	},
	{
		/*28*/
		.timeout = 10000,
		.trans_flags = 0x5,
		.mbox_chan_idx = 28,
		.custom_cfg = {
			/*3 TEST_INS_RX*/
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
			.num_chans = 1,
			.chans = &chancfg28[0],
		},
	},{/*29*/},{/*30*/},{/*31*/},
};
