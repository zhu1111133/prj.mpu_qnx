/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================


/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <logging.h>
#include <set>
#include <sys/mman.h>

#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#include "fifo_measurement_defines.hpp"


/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define SMP_512KB_LEN       (1024*512)/**< sample send and recv data length*/
#define SMP_10KB_LEN       (1024*10)/**< sample send and recv data length*/
#define FIFO_PAYLOAD_SIZE   (2*1024*1024) /* single FIFO payload size */
#define PAYLOAD_LENGTH      4
#define SMP_TIMEOUT_VAL     (5000)/**< sample recv timeout value*/
#define SMP_USLEEP_1MS      (1000u)/**< sample sleep 1ms*/
#define SMP_USLEEP_10MS     (10000u)/**< sample sleep 10ms*/
#define SMP_SLEEP_1S        (1u)/**< sample sleep 1s*/
#define SMP_SLEEP_5S        (10u)/**< sample sleep 5s*/
#define SMP_SLEEP_10S       (10u)/**< sample sleep 10s*/
#define SMP_RUN_TIME        (600u)/**< sample run time, unit: s*/
#define SMP_100CNT          (100u)/**< sample 100 counts*/
#define SMP_CHAN_NUM        (SMP_THREAD_NUM_IPC)/**< sample channel number*/
#define SMP_THREAD_NUM_IPC   (3 )/**< sample thread number*/
#define SMP_THREAD_NUM_GTEK  (3)/**< sample thread number*/
#define SMP_THREAD_NUM_MAX   (10)/**< sample thread number*/
#define SMP_THREAD_NUM_GTEK  (3)/**< sample thread number*/
#define SMP_ROLL_POS        (SMP_512KB_LEN -1)/**< sample rolling count position*/
#define GTEK_SHARE_MEM_DEV_LINUX  "/dev/getk-rtrace"
#define GTEK_SHARE_MEM_DEV_QNX  "/memory/below4G/ram/etas_rtrace_buffer"
#define SMP_CFG_FILE        "/opt/rbmt/etc/rbmt_ipcfhal_config.json"
#define DATA_HEADER         "VectorCN1000"
#define CONTROL_MSG_START   "start"
#define CONTROL_MSG_STOP    "stop"

#define MODULE_NAME         "Exe_rbMT"

#define MAX_MEM_SIZE  (32 * 1024 * 1024)
#define MAX_FIFOS_SIZE (2 * 1024 * 1024)
#define READ_DURATION  5000

/*thread arg*/
struct th_arg_t {
    int num; // thread number
    bool is_running; // running status
	const char *device; // ShareMeM or IPC device name
};

struct socket_context_t {
    const char* s_addr;/* server bind address */
    uint port; /* server bind port */
};

struct service_context_t {
    bool verbose; /* Deternimation to print debug logs, Default False*/
    bool no_dispatch;/* Determination to send packet to Socket server, Default False */
    bool gtek_enable;/* Determination to receive package from Rcore over IPC or ShareMem */
    bool rolling_counter_enable;/* Enable rolling counter verify */
    uint32_t package_size; /* Max package size*/
    int socket_fd; /* socket fd */
    const char* ipcfhal_config; /* ipcfhal json config file */
    socket_context_t socket_ctx;/* socket context */
};

static pthread_spinlock_t spin;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
volatile static bool g_initilized = false;

static bool g_thread_running = false;
static void *g_paddr = NULL;
static const std::set<uint32_t> SUPPORTED_FIFO_VERSIONS = {1, 2};

static th_arg_t g_thread_arg[SMP_THREAD_NUM_MAX];

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/

void *recv_pthread(void *argv);

/******************************************************************************/
/*---------------------------- Local Function -------------------------------*/
/******************************************************************************/

static struct service_context_t g_ctx {
    .verbose=false,
    .no_dispatch=false,
    .gtek_enable=false,
    .rolling_counter_enable=false,
    .package_size=SMP_10KB_LEN,
    .socket_fd=-1,
    .ipcfhal_config=SMP_CFG_FILE,
    .socket_ctx={
        .s_addr="10.44.0.120",
        .port=55560
    }
};

static void arg_parser(int argc, char** argv)
{
    int c;
    while (1)
    {
        static struct option long_options[] =
        {
            /* These options set a flag. */
            {"verbose", no_argument, 0, 'v'},
            {"no-dispatch", no_argument, 0, 'd'},
            {"gtek-enable", no_argument, 0, 'g'},
            {"rolling-coutner-enable", no_argument, 0, 'r'},
            {"server-addr", required_argument, 0, 's'},
            {"server-port", required_argument, 0, 'p'},
            {"package-size", required_argument, 0, 'l'},
            {"ipcfhal-config", required_argument, 0, 'c'},
            {0, 0, 0, 0}
        };
        /* getopt_long stores the option index here. */
        int option_index = 0;
        c = getopt_long (argc, argv, "vdgrs:p:l:c:",
            long_options, &option_index);

        /* Detect the end of the options. */
        if (c == -1)
        {
            break;
        }
        switch (c)
        {
            case 'v':
                g_ctx.verbose=true;
                break;
            case 'd':
                g_ctx.no_dispatch=true;
                break;
            case 'g':
                g_ctx.gtek_enable=true;
                break;
            case 'r':
                g_ctx.rolling_counter_enable=true;
                break;
            case 's':
                g_ctx.socket_ctx.s_addr=optarg;
                break;
            case 'p':
                g_ctx.socket_ctx.port=atoi(optarg);
                break;
            case 'c':
                g_ctx.ipcfhal_config=optarg;
                break;
            case 'l':
                g_ctx.package_size=atol(optarg);
                break;
            case '?':
            /* getopt_long already printed an error message. */
            break;
            default:
            abort ();
        }
    }

    /* Print any remaining command line arguments (not options). */
    if (optind < argc)
    {
        pr_info_with_tag(MODULE_NAME,"non-option ARGV-elements: ");
        while (optind < argc)
        {
            pr_info_with_tag(MODULE_NAME,"%s ", argv[optind++]);
        }
        putchar ('\n');
    }

    return;
}

static void PrintBuffer(void* pBuff, unsigned int len, int num)
{
    if (NULL == pBuff || 0 == len)
    {
        return;
    }

    unsigned int nBytePerLine = len;
    unsigned char* p = (unsigned char*)pBuff;
    char szHex[3*nBytePerLine+1] = {0};

    for (unsigned int i=0; i<len; ++i)
    {
        int idx = 3 * (i % nBytePerLine);
        if (0 == idx)
        {
            memset(szHex, 0, sizeof(szHex));
        }

        snprintf(&szHex[idx], 4, "%02x ", p[i]);

        if (0 == ((i+1) % nBytePerLine))
        {
            pr_debug_with_tag(MODULE_NAME, "Thread[%d] payload: %s\n", num, szHex);
        }
    }

    if (0 != (len % nBytePerLine))
    {
        pr_debug_with_tag(MODULE_NAME, "Thread[%d] payload: %s\n", num, szHex);
    }
    

}

static void write_int32(uint8_t * s, int num)
{
    s[0] = (num >> 0) & 0xFF;
    s[1] = (num >> 8) & 0xFF;
    s[2] = (num >> 16) & 0xFF;
    s[3] = (num >> 24) & 0xFF;
}

static void connect_hostserver()
{
    //debug only
    if (g_ctx.no_dispatch)
    {
        pr_warn_with_tag(MODULE_NAME,"no_dispatch enabled!\n");
        return ;
    }

    struct sockaddr_in serv_addr;

    if (g_ctx.socket_fd == -1)
    {
        g_ctx.socket_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (g_ctx.socket_fd == -1)
        {
            pr_err_with_tag(MODULE_NAME,"socket create failed as %s\n", strerror(errno));
            return ;
        }
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(g_ctx.socket_ctx.s_addr);
    serv_addr.sin_port = htons(g_ctx.socket_ctx.port);

    pr_info_with_tag(MODULE_NAME,"Connecting hostserver %s:%d\n", g_ctx.socket_ctx.s_addr, g_ctx.socket_ctx.port);
    while(connect(g_ctx.socket_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1)
    {
        //pr_info_with_tag(MODULE_NAME,"re-connecting server %s:%d\n", g_ctx.socket_ctx.s_addr, g_ctx.socket_ctx.port);
        sleep(SMP_SLEEP_5S);
    }

    return ;
}

static int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
    // notify Rcore to start sending data
    int retry_count = 5;

    while((hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
    {
        sleep(SMP_SLEEP_1S);
    }

    if (retry_count == 0)
    {
        pr_err_with_tag(MODULE_NAME,"ipcfhal_send fail!\n");
        return -1;
    }

    return 0;
}

static void *ipc_rx_pthread(void *argv)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
    th_arg_t* arg = (th_arg_t*)argv;
    uint32_t data_len = g_ctx.package_size;
    uint32_t header_len = strlen(DATA_HEADER);
    uint32_t total_len = data_len + header_len + PAYLOAD_LENGTH;
    int32_t timeout = SMP_TIMEOUT_VAL;
    uint32_t rx_cnt = 0u;
    uint32_t roll_cnt = 0u;
    ssize_t sent_byte=0;

    pr_info_with_tag(MODULE_NAME,"Thread[%d] started\n", arg->num);

    ret = hb_ipcfhal_getchan_byjson(arg->device, &ipcf_ch, json_path);
    if (ret < 0) {/* return channel id */
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with hb_ipcfhal_getchan_byjson!\n",arg->num, arg->device);
        arg->is_running = false;
        return NULL;
    }

    /*step2: init channel*/
    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with hb_ipcfhal_init!\n",arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
    }

    /*step3: config channel*/
    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with hb_ipcfhal_config!\n",arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
    }

    uint8_t* data = (uint8_t*)malloc(total_len+1);
    if (data == NULL)
    {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with malloc!\n",arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
    }

    memset(data, 0u, total_len +1);
    memcpy((char*)data, DATA_HEADER, header_len);

    // request Rcore to start sending data
    if (ipcfhal_send(&ipcf_ch, (const uint8_t*)CONTROL_MSG_START, strlen(CONTROL_MSG_START)) != 0)
    {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with ipcfhal_send!\n",arg->num, arg->device);
        free(data);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
    }

    pr_info_with_tag(MODULE_NAME,"Thread[%d] Ins[%u]Ch[%u] recv start!\n",arg->num, ipcf_ch.instance, ipcf_ch.id);

    int roll_cnt_position = SMP_ROLL_POS + strlen(DATA_HEADER);
    uint32_t sent_bytes = 0;
    while (g_thread_running) {
        ret = hb_ipcfhal_recv(&data[header_len+PAYLOAD_LENGTH], data_len, timeout, &ipcf_ch);
        if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
            pr_err_with_tag(MODULE_NAME,"Thread[%d] Ins[%u]Ch[%u] recv failed: %d\n",
                arg->num, ipcf_ch.instance, ipcf_ch.id, ret);
            g_thread_running = false;
            break;
        }

        if (ret == -IPCF_HAL_E_TIMEOUT)
        {
            pr_warn_with_tag(MODULE_NAME,"Thread[%d] Ins[%u]Ch[%u] recv timeout\n", arg->num, ipcf_ch.instance, ipcf_ch.id);
            continue;
        }

        write_int32(&data[header_len], ret);

        rx_cnt++;

        if (g_ctx.rolling_counter_enable) {
			//pr_info_with_tag(MODULE_NAME,"Ins[%u]Ch[%u] sent_byte[%ld] total_len[%u]\n",
				//pth_arg->ch.instance, pth_arg->ch.id, sent_byte, total_len);
            if (rx_cnt == 1u) {//skip first frame data
                roll_cnt = *((uint8_t *)(&data[roll_cnt_position]));
                continue;
            }
            if (((roll_cnt + 1)%10) != *((uint8_t *)(&data[roll_cnt_position]))) {//rolling count
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] Ins[%u]Ch[%u]Id[0] user recv data check failed,\n\
                    rx_cnt[%u] pre_cnt[%u] cur_cnt[%u]\n", 
                    arg->num, ipcf_ch.instance, ipcf_ch.id,rx_cnt,roll_cnt,
                    *((uint8_t *)(&data[roll_cnt_position])));
                    break;
            }
            roll_cnt = *((uint8_t *)(&data[roll_cnt_position]));
        }

        if (!g_ctx.no_dispatch)
        {
            pthread_spin_lock(&spin);
            sent_bytes = ret + header_len + PAYLOAD_LENGTH;

            if ((sent_byte = send(g_ctx.socket_fd, data, sent_bytes, 0)) != sent_bytes)
            {
                pr_err_with_tag(MODULE_NAME,"Thread[%d] Ins[%u]Ch[%u] send failed sent_byte[%ld] total_len[%u] errmsg[%s]\n",
                arg->num, ipcf_ch.instance, ipcf_ch.id, sent_byte, total_len, strerror(errno));
                g_thread_running = false;
                pthread_spin_unlock(&spin);
                break;
            }
            pthread_spin_unlock(&spin);
        }

        memset(&data[header_len], 0u, ret+PAYLOAD_LENGTH);

        if(g_ctx.verbose)
        {
            if (rx_cnt <= 3)
            {
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] receving payload length:%d\n", arg->num, ret);
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] sent TCP package length:%u\n", arg->num, sent_bytes);
                PrintBuffer(&data[0], 32, arg->num);
            }
            if (rx_cnt % SMP_100CNT == 1u)
            {
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] \tIns[%u]Ch[%u]\t\t\t\t-------\tRxCnt[%u]RxRollCnt[%u]\n",
                    arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt, roll_cnt + 1u);
                
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] \tCtx[%u]:%u\t\t\t\t-------\tRxCnt[%u]RxRollCnt[%u]\n",
                    arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt, roll_cnt + 1u);
            }
        }
    }

    // request Rcore to stop sending data
    if (ipcfhal_send(&ipcf_ch, (const uint8_t*)CONTROL_MSG_STOP, strlen(CONTROL_MSG_START)) != 0)
    {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with ipcfhal_send!\n",arg->num, arg->device);
    }

    pr_info_with_tag(MODULE_NAME,"[SampleEnd] Thread[%d] Ins[%u] Ch[%u] RxCnt[%u]\n",
        arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt);

    free(data);
    arg->is_running = false;
    (void)hb_ipcfhal_deinit(&ipcf_ch);
    return NULL;
}


static int checkUUID(const volatile uC_FIFO* fifo)
{
    for (int i = 0; i < 4; i++)
    {
        if (uint32_t uuid_to_check = fifo->uuid[i] != CHECK_UUID[i])
        {
            pr_err_with_tag(MODULE_NAME, "Mismatch in uuid[%d] = %08x != expected %08x\n", i, uuid_to_check, CHECK_UUID[i]);
            return -1;
        }
    }
    return 0;
}

static bool isFifoValidAndRunning(const volatile uC_FIFO* fifo)
{
    if (checkUUID(fifo) != 0) {
        return false;
    }

    uint32_t fifoVersion = fifo->version;
    if (SUPPORTED_FIFO_VERSIONS.count(fifoVersion) == 0) {
        pr_err_with_tag(MODULE_NAME, "Found unsupported FIFO version '%d' on id '%i'\n", fifoVersion, fifo->fifoId);
        return false;
    }

    if (fifo->ecuStatus == EcuStatus::unknown) {
        return false;
    }
    return true;
}

static void *get_mem_address(const char* device)
{
    int fd = -1;
    void *pmap = NULL;

    pthread_mutex_lock(&mutex);

    if (g_initilized && g_paddr != NULL)
    {
        pmap = g_paddr;
        pthread_mutex_unlock(&mutex);
        return pmap;
    }

#ifdef __QNX__
    fd = posix_typed_mem_open(device, O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);
    if (fd < 0)
    {
        pr_err_with_tag(MODULE_NAME, "posix_typed_mem_open%s failed, errmsg[%s]!\n",device, strerror(errno));
        pthread_mutex_unlock(&mutex);
        return NULL;
    }

    pmap = mmap(NULL, MAX_MEM_SIZE, PROT_READ|PROT_WRITE|PROT_NOCACHE, MAP_SHARED,fd, 0);
    if (MAP_FAILED == pmap)
    {
        pr_err_with_tag(MODULE_NAME, "mmap device %s failed, errmsg[%s]!\n",device, strerror(errno));
        pthread_mutex_unlock(&mutex);
        close(fd);
        return NULL;
    }
#else
    fd = open(device, O_RDWR);
    if (fd < 0) {
        pr_err_with_tag(MODULE_NAME,"open %s failed, errmsg[%s]!\n",device, strerror(errno));
        pthread_mutex_unlock(&mutex);
        return NULL;
    }

    pmap = mmap(NULL, MAX_MEM_SIZE, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
    if (pmap == MAP_FAILED) {
        pr_err_with_tag(MODULE_NAME,"mmap device %s failed, errmsg[%s]!\n",device, strerror(errno));
        pthread_mutex_unlock(&mutex);
        close(fd);
        return NULL;
    }
#endif

    g_initilized = true;

    close(fd);
    pthread_mutex_unlock(&mutex);
    return pmap;
}

static void* gtek_rx_thread(void *argv)
{
    uint32_t package_size = g_ctx.package_size;
    uint32_t package_count = 0;
    uint32_t socket_count = 0;
    uint32_t payload_size = 0;
    th_arg_t* arg = (th_arg_t*)argv;
    volatile uint8_t* payload_addr = nullptr;
    uint32_t i = 0;
    uint32_t recv_packages = 0;
    int rolling_counter = -1;
    uint32_t header_len = strlen(DATA_HEADER);
    ssize_t sent_bytes=0;
    ssize_t tcp_payload_sizes=0;

    g_paddr = get_mem_address(arg->device);
    if (g_paddr == NULL) {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Get_mem_address failed!\n", arg->num);
        g_thread_running = false;
        arg->is_running = false;
        return NULL;
    }

    uint32_t payload_buff_size = header_len + FIFO_PAYLOAD_SIZE + PAYLOAD_LENGTH + 1;
    uint8_t* payload_buff = (uint8_t*)malloc(payload_buff_size);
    if (payload_buff == NULL)
    {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] failed with malloc!\n", arg->num);
        g_thread_running = false;
        arg->is_running = false;
        return NULL;
    }

    //pr_debug_with_tag(MODULE_NAME, "Thread[%d] g_addr : %p \n", arg->num, g_paddr);

    memset(payload_buff, 0u, payload_buff_size);
    memcpy((char*)payload_buff, DATA_HEADER, header_len);
    //pr_debug_with_tag(MODULE_NAME, "Thread[%d] sizeof(uC_FIFO) : %ld \n", arg->num, sizeof(uC_FIFO));
    uintptr_t bufStart = reinterpret_cast<uintptr_t>(g_paddr) + ((sizeof(uC_FIFO) + FIFO_PAYLOAD_SIZE) * arg->num);
    //pr_debug_with_tag(MODULE_NAME, "Thread[%d] bufStart : %p \n", arg->num, (void*)bufStart);

    volatile uC_FIFO* fifo = (volatile uC_FIFO*)(bufStart);
    fifo->getkStatus = GetkStatus::traceStarted;
    if (!isFifoValidAndRunning(fifo))
    {
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Invalid FIFO status.\n", arg->num);
        g_thread_running = false;
        arg->is_running = false;
        fifo->getkStatus = GetkStatus::traceStopped;
        return NULL;
    }

    //uintptr_t bufStart = reinterpret_cast<uintptr_t>(g_paddr);
    uint32_t read_index, write_index;
    uint32_t payload_buff_index = header_len;

    while (g_thread_running) {
        usleep(READ_DURATION);

        fifo = (volatile uC_FIFO*)(bufStart);
        if (!isFifoValidAndRunning(fifo)) {
            pr_err_with_tag(MODULE_NAME,"Thread[%d] Invalid FIFO status.\n", arg->num);
            g_thread_running = false;
            break;
        }

        read_index = fifo-> readOffsetFromPayloadAreaStart;
        write_index = fifo-> writeOffsetFromPayloadAreaStart;

        //pr_debug_with_tag(MODULE_NAME, "read_index : %x , write_index : %x\n", read_index, write_index);
        if (read_index >= MAX_FIFOS_SIZE || write_index >= MAX_FIFOS_SIZE)
        {
            pr_err_with_tag(MODULE_NAME,"Thread[%d] read_index[%x] write_index[%x] mismatch.\n", arg->num, read_index, write_index);
            g_thread_running = false;
            break;
        }

        if (read_index == write_index) {
            continue;
        } else if (read_index < write_index) {
            payload_size = write_index - read_index;
            payload_addr = &fifo->payloadArea[0] + read_index;
            //pr_debug_with_tag(MODULE_NAME, "payload_size : %x, payload_addr: %p \n", payload_size, payload_addr);
            
            write_int32(&payload_buff[header_len], payload_size);
            
            payload_buff_index = header_len+ PAYLOAD_LENGTH;
            
            //pr_debug_with_tag(MODULE_NAME, "payload_buff_index : %x, write_bytes: %x , payload_addr: %p\n", payload_buff_index, payload_size, payload_addr);
            
            memcpy(&payload_buff[payload_buff_index], (uint8_t*)payload_addr, payload_size);
            
        } else {
            payload_size = write_index + MAX_FIFOS_SIZE - read_index;
            payload_addr = &fifo->payloadArea[0] + read_index;
            //pr_debug_with_tag(MODULE_NAME, "payload_size : %x, payload_addr: %p\n", payload_size, payload_addr);
            write_int32(&payload_buff[header_len], payload_size);
            int write_bytes = MAX_FIFOS_SIZE - read_index;
            payload_buff_index = header_len+PAYLOAD_LENGTH;

            //pr_debug_with_tag(MODULE_NAME, "First frame payload_buff_index : %x, write_bytes: %x , payload_addr: %p\n", payload_buff_index, payload_size, payload_addr);
            memcpy(&payload_buff[payload_buff_index], (uint8_t*)payload_addr, write_bytes);
            payload_buff_index = header_len + PAYLOAD_LENGTH + write_bytes;
            
            read_index = 0;
            payload_addr = &fifo->payloadArea[0] + read_index;
            write_bytes = write_index - read_index;
            if (write_bytes > 0)
            {
                //pr_debug_with_tag(MODULE_NAME, "Second frame payload_buff_index : %x, write_bytes: %x , payload_addr: %p\n", payload_buff_index, write_bytes, payload_addr);
                memcpy(&payload_buff[payload_buff_index], (uint8_t*)payload_addr, write_bytes); 
            }
        }

        if (g_ctx.rolling_counter_enable)
        {
            package_count = payload_size/package_size;
            if (payload_size%package_size != 0)
            {
                ++package_count;
            }

            pr_debug_with_tag(MODULE_NAME, "Thread[%d] package_count:%d\n ", arg->num, package_count);
            for (i=0; i<package_count; i++) {

                volatile uint8_t* package_addr = &payload_buff[header_len + PAYLOAD_LENGTH]+i*package_size;
                recv_packages++;
                if (recv_packages == 1) {
                    rolling_counter = *package_addr;
                    continue;
                } else {
                    if (((rolling_counter + 1)%256) != *package_addr)
                    {
                        pr_debug_with_tag(MODULE_NAME, "Thread[%d] user recv data check failed,\n\
                                                            rx_cnt[%u] pre_cnt[%u] cur_cnt[%u]\n", 
                                                        arg->num, recv_packages,rolling_counter,*package_addr);
                        g_thread_running = false;
                        break;
                    }    
                }
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] pkg_cnt:%d cur_cnt:%d , pre_rolling_counter:%d, cur_rolling_counter:%d\n\\n", 
                                                        arg->num, recv_packages, i, rolling_counter, *package_addr);
                rolling_counter = *package_addr;
            }
        }

        tcp_payload_sizes = payload_size + header_len + PAYLOAD_LENGTH;

        if (!g_ctx.no_dispatch)
        {
            pthread_spin_lock(&spin);
            if ((sent_bytes = send(g_ctx.socket_fd, payload_buff, tcp_payload_sizes, 0)) != tcp_payload_sizes)
            {
                pr_err_with_tag(MODULE_NAME,"Thread[%d] send failed expected[%ld] actual[%ld] errmsg[%s]\n",
                arg->num, tcp_payload_sizes, sent_bytes, strerror(errno));

                pthread_spin_unlock(&spin);
                g_thread_running = false;
                break;
            }
            pthread_spin_unlock(&spin);

        }
        
        socket_count++;
        if(g_ctx.verbose)
        {
            if (true)
            {   
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] TCP payload size: %ld", arg->num, tcp_payload_sizes);
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] PMT payload size: %d", arg->num, payload_size);
                PrintBuffer((void *)&payload_buff[0], 32, arg->num);
            }

            if (socket_count%1000 == 1)
            {
                pr_debug_with_tag(MODULE_NAME, "Thread[%d] Send package: %d\n", arg->num, socket_count);
            }
        }


        memset(&payload_buff[header_len], 0, payload_size + PAYLOAD_LENGTH);
        read_index = write_index;
        fifo->readOffsetFromPayloadAreaStart = write_index;
    }

    arg->is_running = false;
    fifo->getkStatus = GetkStatus::traceStopped;
    return NULL;
}

static void start_rx()
{
    int thread_num = g_ctx.gtek_enable ? SMP_THREAD_NUM_GTEK : SMP_THREAD_NUM_IPC;
    pthread_t thread_tid[thread_num];

    const char *chan_name[SMP_CHAN_NUM] = {
        "cpu2mcu_ins2ch0",
        "cpu2mcu_ins3ch0",
        "cpu2mcu_ins4ch0",
    };

    if (pthread_spin_init(&spin, PTHREAD_PROCESS_SHARED) != 0) {
        pr_err_with_tag(MODULE_NAME,"pthread_spin_init failed\n");
        return ;
    }

    g_thread_running = true;

    for (int32_t i = 0; i < thread_num; i++)
    {
        g_thread_arg[i].num = i;
        g_thread_arg[i].is_running = true;
        if (g_ctx.gtek_enable)
        {
#ifdef __QNX__
            g_thread_arg[i].device= GTEK_SHARE_MEM_DEV_QNX;
#else
            g_thread_arg[i].device= GTEK_SHARE_MEM_DEV_LINUX;
#endif
            (void)pthread_create(&thread_tid[i], NULL, gtek_rx_thread, &g_thread_arg[i]);
        }
        else
        {
            g_thread_arg[i].device = chan_name[i];
            (void)pthread_create(&thread_tid[i], NULL, ipc_rx_pthread, &g_thread_arg[i]);
        }
    }

    for (int32_t i = 0; i < thread_num; i++)
    {
        pthread_join(thread_tid[i], NULL);
    }

    g_thread_running = false;
    close(g_ctx.socket_fd);
    g_ctx.socket_fd = -1;
    if (g_paddr != NULL) {
        munmap(g_paddr, MAX_MEM_SIZE);
        g_paddr = NULL;
        g_initilized = false;
    }
    pthread_spin_destroy(&spin);
}

void signal_handler(int, siginfo_t *, void *)
{

    pr_warn_with_tag(MODULE_NAME,"server %s:%d \n", g_ctx.socket_ctx.s_addr, g_ctx.socket_ctx.port);
    g_thread_running = false;

    for (int i = 0; i < SMP_THREAD_NUM_MAX; i++ )
    {
        if (g_thread_arg[i].is_running == true)
        {
            pr_warn_with_tag(MODULE_NAME,"Waiting Thread[%d] to finish\n", i);
            sleep(1);
            continue;
            
            if (g_paddr != NULL) 
            {
                uintptr_t bufStart = reinterpret_cast<uintptr_t>(g_paddr) + ((sizeof(uC_FIFO) + FIFO_PAYLOAD_SIZE) * i);
                volatile uC_FIFO* fifo = (volatile uC_FIFO*)(bufStart);
                fifo->getkStatus = GetkStatus::traceStopped;
            } 
        }
    }

    pr_warn_with_tag(MODULE_NAME,"signal_handler exit \n");

}


/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
int main(int argc, char *argv[])
{
    arg_parser(argc,argv);
    //prevent process exit incase socket pipe disconnected

    struct sigaction action;
    action.sa_sigaction = signal_handler;
    sigemptyset (&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction (SIGPIPE, &action, NULL) == -1) {
        pr_debug_with_tag(MODULE_NAME, "set SIGTERM fail, exit\n");
        return 0;
    }

    while(1)
    {
        connect_hostserver();
        start_rx();
        sleep(SMP_SLEEP_10S);
    }

    return 0;
}
