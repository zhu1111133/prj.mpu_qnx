 #include "proto.h"
#include "../../lib/dma/j6e-pdma/j6e-pdma.h"

#define DMA_BUFFER_SIZE     (65536U)
#define DMA_PERIOD_NUM	    (256U)
#define UART_FIFO_DEPTH     (0x10)
#define DMA_FIFO_TIMEOUT	(4000U)
#define HB_PDMA_TIME_BASE	(8U)

DEV_8250*  dev_glb;

int serial8250_complete_rx(DEV_8250*  dev);

int serial8250_dma_allocbuf(void *const hdl,dma_addr_t *addr, const uint32_t len)
{
	int status = 0;
	DEV_8250* dev = hdl;
	serial_dma_t *const dma = &dev->dma;

	status = dma->dma_funcs.alloc_buffer(dma->rx_ch_handle,addr,len,DMA_BUF_FLAG_NOCACHE);

	if (status == -1) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
			"ser8250 pdma: alloc PDMA buffer failed");
		return errno;
	}

    return EOK;
}

static int serial8250_setup_dma(DEV_8250*  dev,dma_addr_t *dst_addr)
{
	int status = 0;
	dma_transfer_t      rx_tinfo = {0};
	serial_dma_t *const dma = &dev->dma;

	dma_addr_t *src_addr = calloc(1,sizeof(dma_addr_t));

	src_addr->paddr = dev->phy_port;
	src_addr->vaddr = mmap_device_memory(NULL,UART_FIFO_DEPTH, PROT_READ | PROT_WRITE | PROT_NOCACHE,0,dev->phy_port);
	dma->src_addr = src_addr;
	dma->dst_addr = dst_addr;

	rx_tinfo.src_addrs = src_addr;
	rx_tinfo.dst_addrs = dst_addr;
	rx_tinfo.xfer_unit_size = 1;
	rx_tinfo.mode_flags = DMA_MODE_FLAG_REPEAT;
	rx_tinfo.src_fragments = 1;
	rx_tinfo.dst_fragments = DMA_PERIOD_NUM;
	rx_tinfo.src_flags = (dma_xfer_flags)((uint32_t)DMA_ADDR_FLAG_DEVICE );
	rx_tinfo.dst_flags = (dma_xfer_flags)((uint32_t)DMA_ADDR_FLAG_MEMORY | (uint32_t)DMA_ADDR_FLAG_SEGMENTED);
	rx_tinfo.req_id = 0;

	dst_addr->len = dst_addr[0].len;

	status = dma->dma_funcs.setup_xfer(dma->rx_ch_handle,&rx_tinfo);

	if (status == -1) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
			"ser8250 pdma: setup PDMA failed");
		return errno;
	}

    return EOK;
}

int serial8250_ipc_init(DEV_8250*  dev,struct sigevent *event){
	int  chid,coid, srv_coid, rc;
	struct _pulse pulse;
	name_attach_t  *attach;
	char channel_name[10];

	chid = ChannelCreate( 0 );
	coid = ConnectAttach( 0, 0, chid, _NTO_SIDE_CHANNEL, 0 );
	dev->chid = chid;
	dev->pulse = pulse;

	sprintf(channel_name,"uart_dma%d",dev->dma_channel);

	if ((attach = name_attach(NULL,channel_name, 0)) == NULL)
		return errno;
	if ( (srv_coid = name_open( channel_name, 0 )) == -1)
		return errno;

	SIGEV_PULSE_INIT(event, coid, SIGEV_PULSE_PRIO_INHERIT,
                    _PULSE_CODE_MINAVAIL+5, 0 );

	MsgRegisterEvent(event, srv_coid);

	return 0;

}

int serial8250_init_dma(DEV_8250*  dev)
{
	const uintptr_t* const port = dev->port;
	serial_dma_t    *dma = &dev->dma;
	int         status = 0;
	dma->rx_channel = dev->dma_channel - 1;
	struct sigevent event;

	dev_glb = dev;
	dma->rx_ch_handle = NULL;
	dma->tx_ch_handle = NULL;
	dma->dma_flags =  DMA_ATTACH_EVENT_PER_SEGMENT;

	status = serial8250_ipc_init(dev,&event);
	if(status){
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
			"ser8250 pdma: init ipc failed");
		goto init_dma_err;
	}

	get_dmafuncs(&dma->dma_funcs, (int)sizeof(dma_functions_t));

	status = dma->dma_funcs.init(NULL);
	if (status){
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
			"ser8250 pdma: init PDMA failed");
		goto init_dma_err;
	}

	dma->rx_ch_handle = dma->dma_funcs.channel_attach("typed_mem=sysram",&event,&dma->rx_channel,0,dma->dma_flags);
	if (dma->rx_ch_handle == NULL) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
			"ser8250 pdma: PDMA channel attach  failed");
		goto init_dma_err;
	}

	status = dwc_dma_set_channel_timeout(dma->rx_ch_handle,DMA_FIFO_TIMEOUT);
	if(status){
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
			"ser8250 pdma: PDMA channel set channel timeout failed");
		goto init_dma_err;
	}

	return EOK;

init_dma_err:
	dma->dma_funcs.fini();
	return errno;

}

void seiral8250_fini_dma()
{
	serial_dma_t   *const dma = &dev_glb->dma;

	if (dma->rx_ch_handle != NULL) {
		dma->dma_funcs.channel_release(dma->rx_ch_handle);
	}

	if (dma->tx_ch_handle != NULL) {
		dma->dma_funcs.channel_release(dma->tx_ch_handle);
	}

	dma->dma_funcs.fini();

	exit(0);
}
int serial8250_create_pthread(void *params)
{
	pthread_t id = 0;
	pthread_attr_t attr;
	pthread_attr_init(&attr);
	struct sched_param param;
	pthread_attr_setschedpolicy(&attr, SCHED_RR);
	param.sched_priority = IST_THREAD_DEFAULT_PRIORITY;
	pthread_attr_setschedparam(&attr, &param);
	sched_setparam(0, &param);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

	pthread_create(&id,&attr,&serial8250_complete_rx,params);
}

int serial8250_request_dma(DEV_8250*  dev)
{
	int status = 0;
	serial_dma_t    *dma = &dev->dma;
	dma_addr_t *addr = calloc(1, sizeof(dma_addr_t));;
	void * test;

	if(status = serial8250_init_dma(dev)){
		return errno;
	}

	if(status = serial8250_dma_allocbuf(dev,addr,DMA_BUFFER_SIZE)){
		return errno;
	}

	if(status = serial8250_setup_dma(dev,addr)){
		return errno;
	}

	if(status = dma->dma_funcs.xfer_start(dma->rx_ch_handle)){
		return errno;
	}

	signal(SIGTERM,seiral8250_fini_dma);

	serial8250_create_pthread(dev);

	return EOK;
}

int serial8250_complete_rx(DEV_8250*  dev)
{
	void *lli_buf;
	struct sigevent*  event = NULL;
	serial_dma_t * dma = &dev->dma;
	dma_addr_t * addr = dma->dst_addr;
	struct hobot_xfer_chan_param* chn_xfer_ptr = (struct hobot_xfer_chan_param*)dma->rx_ch_handle;
	struct hobot_pdma_lli* llp_ptr = chn_xfer_ptr->llp_buffer;
	int temp,status,lli_index = 0;
	int chid = dev->chid;
	struct _pulse pulse = dev->pulse;

	while(1){
		dma->dma_funcs.xfer_start(dma->rx_ch_handle);
		MsgReceivePulse(chid,&pulse,sizeof(pulse),NULL);
		for(temp = 0;temp < DMA_PERIOD_NUM;temp++){
			if(llp_ptr[lli_index].rx_bytes != 0){
				lli_buf =dma->dst_addr->vaddr + (llp_ptr[lli_index].mem_adr_lo +
					((llp_ptr[lli_index].mem_adr_hi & 0xffULL) << 32) - dma->dst_addr->paddr);
				for(int i =0;i<llp_ptr[lli_index].rx_bytes;i++){
					status |= tti(&dev->tty, *((char*)lli_buf+i));
					if(status)
						iochar_send_event(&dev->tty);
				}
				llp_ptr[lli_index].rx_bytes = 0;
				lli_index = (lli_index + 1) % DMA_PERIOD_NUM;
			}
			else{
				break;
			}
		}
	}
}
