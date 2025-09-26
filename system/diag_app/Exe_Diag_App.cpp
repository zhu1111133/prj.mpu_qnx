#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <iostream>
#include "diag_app_read.h"
#include <cstdlib>

#include <stdlib.h>
#include <unistd.h>

//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

#define SMP_4KB_LEN         (1024*4)/**< sample send and recv data length*/
#define SMP_CFG_FILE        "/opt/app/diag_app/etc/dia_ipcfhal_config.json"  // need to be checked 
#define SMP_TIMEOUT_VAL		(1000)/**< sample recv timeout value*/
#define CONTROL_MSG_START   "start"
#define CONTROL_MSG_STOP    "stop"
#define SMP_SLEEP_1S		(1u)/**< sample sleep 1s*/
    static bool flag = 1;

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

static struct service_context_t g_ctx {
    .package_size=SMP_4KB_LEN,
    .ipcfhal_config=SMP_CFG_FILE,
};

struct th_arg_t {
    int num; // thread number
    bool is_running; // running status
	const char *device; // ShareMeM or IPC device name
};

static int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
  //  int retry_count = 5;

    //(hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
   // {
     //   sleep(SMP_SLEEP_1S);
  //  }

  //  if (retry_count == 0)
   // {
      //  printf("ipcfhal_send fail!\n");
     //   return -1;
  //  }
  if(hb_ipcfhal_send(data, len, channel) != len)
  {

  }

    return 0;
}

static void receive_mcu_flag()
{
    uint8_t mcu_flag;
    th_arg_t arg1;
    arg1.device = "cpu2mcu_ins4ch2";

    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
            
    ret = hb_ipcfhal_getchan_byjson(arg1.device, &ipcf_ch, json_path);
     
     int32_t timeout = SMP_TIMEOUT_VAL;
     ret = hb_ipcfhal_recv(&mcu_flag, sizeof(mcu_flag), timeout, &ipcf_ch);

        if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
        }

        if (ret == sizeof(mcu_flag)) 
        {
            //printf("Thread[%d] Received flag from MCU: 0x%02X\n", arg->num, mcu_flag);

            // set the global flag to trigger TX thread to send data to MPU
            if (mcu_flag == 0x01) { 
               // printf("Thread[%d] Send request triggered to read link status\n", arg->num);
            }
            else if (mcu_flag == 0x02){
             //   printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x03){
              //  printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else
            {
                //nothing
            }
        }
}

static void initialize_rxChannel()
{
     th_arg_t arg1;
    arg1.device = "cpu2mcu_ins4ch2";

    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
            
    ret = hb_ipcfhal_getchan_byjson(arg1.device, &ipcf_ch, json_path);
    if (ret < 0) 
    {
        //return NULL;
    }

    ret = hb_ipcfhal_init(&ipcf_ch);
            if (ret < 0) 
            {
                printf(" Channel[] failed with hb_ipcfhal_init!\n");
               hb_ipcfhal_deinit(&ipcf_ch);
               //return NULL;
            }

            ret = hb_ipcfhal_config(&ipcf_ch);
            if (ret < 0)
            {
             hb_ipcfhal_deinit(&ipcf_ch);
            // return NULL;
            }

          //  if (ipcfhal_send(&ipcf_ch, (const uint8_t*)CONTROL_MSG_START, strlen(CONTROL_MSG_START)) != 0)
        //    {
           //     hb_ipcfhal_deinit(&ipcf_ch);
               // return NULL;
         //   }
}

static void initialize_txChannel()
{
    th_arg_t arg;
    arg.device = "cpu2mcu_ins4ch3";

    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;

     ret = hb_ipcfhal_getchan_byjson(arg.device, &ipcf_ch, json_path);

    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        printf("Channel failed with hb_ipcfhal_init!\n");
        hb_ipcfhal_deinit(&ipcf_ch);
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        printf("Channel failed with hb_ipcfhal_config!\n");
        hb_ipcfhal_deinit(&ipcf_ch);
    }
}

static void send_tx_data(char* data)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;

    uint32_t data_len = g_ctx.package_size;


    th_arg_t arg;
    arg.device = "cpu2mcu_ins4ch3";
    uint8_t tx_data[30] = {0};
    memcpy((void*)&tx_data[0], (const void *)data, sizeof(data));


     ret = hb_ipcfhal_getchan_byjson(arg.device, &ipcf_ch, json_path);

     if(flag ==1)
     {
        printf("flag = %d\n", flag);
         ret = hb_ipcfhal_init(&ipcf_ch);
      if (ret < 0) {
        printf("Channel failed with hb_ipcfhal_init!\n");
      //  hb_ipcfhal_deinit(&ipcf_ch);
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        printf("Channel failed with hb_ipcfhal_config!\n");
      //  hb_ipcfhal_deinit(&ipcf_ch);
       // flag =0;
    }

   //   printf(" Data = %d, size = %d \n", tx_data[0], strlen((char*)tx_data));
     }

   //  printf(" Channel = %d\n", ipcf_ch.id);

     ipcfhal_chan_t ipcf_ch1;
     ipcf_ch1.id=3;

    ret = ipcfhal_send(&ipcf_ch, tx_data, strlen((char*)tx_data));
    if (ret < 0) {
      //  printf(" TX send failed, ret = %d\n", ret);
              //  fail_cnt++;
            } else {
              //  printf(" Sent: %s\n", tx_data);
            }
}

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};
    static int flag = 0;

    class App
    {
    public:
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx)
        {
            std::cout << "[INFO] App constructor called" << std::endl;   
        }

        void Init() const
        {
            std::cout << "[INFO] Initializing application" << std::endl;
            mMyReadWrite.Offer();
            std::cout << "[INFO] Service offered" << std::endl;

          //  initialize_rxChannel();  
           // initialize_txChannel();          
        }

        void Run()
        {
           // receive_mcu_flag();
           // send_tx_data("LS:1");
           send_tx_data("LS:1");
        flag = 0;
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
        //ara::log::Logger& mrLoggerCtx;
    };

    static void signalHandler(std::int32_t signal)
    {
        static_cast<void>(signal);
        std::cout << "[INFO] Received signal, shutting down..." << std::endl;
        Executable::stopMain = true;
    }
} // namespace Executable

int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;


    // Initialize adaptive AUTOSAR middleware components
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware" << std::endl;
        ara::core::ErrorCode ec{rt.Error()};
        return EXIT_FAILURE;
    }

    // Register signal handlers
    auto signal_ret = std::signal(SIGINT, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGINT handler" << std::endl;
        return EXIT_FAILURE;
    }
    signal_ret = std::signal(SIGTERM, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGINT Two handler" << std::endl;
        return EXIT_FAILURE;
    }

  //   while (1)
  //  {
      //  static bool flag = 0;
       // if(flag == 0)
       // {
           // initialize_rxChannel();
           // initialize_txChannel();
          //  flag =1;
       // }
      //  app.Run();
        
      //  send_tx_data("LS:1");
      //  flag = 0;
        //printf("OTA: Process is running...\n");
			//sleep(1); // Prints status every 5 seconds
   // }
    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    // Report running state
    ara::exec::ExecutionClient exec_client;
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        std::cerr << "[ERROR] Failed to report running state" << std::endl;
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    // Main loop
    while (Executable::stopMain == false)
    {
        app.Run();
       // std::this_thread::sleep_for(std::chrono::seconds(200)); // Using 1 second interval for simplicity
    }

    // Cleanup
     std::cout << "[INFO] Application shutting down" << std::endl;
    auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to Deinitialize" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}