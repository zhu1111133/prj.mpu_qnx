#include "ara/core/initialization.h"

#include <fcntl.h>
#include <map>
#include "nvdvms_types.h"
#include "nvdvms_client.h"
#include <sstream>
#include <thread>

namespace Executable
{

constexpr const uint32_t BUF_SIZE = 500;
const std::string SLOG_PATH = "/dev/slog2/stdout";

// slog fd
static int32_t   g_slogfd = -1;

static std::map<uint8_t, std::string> NvDvmsStateCodeMap =
{
    {NVDVMS_INIT              ,"NVDVMS_INIT"              },
    {NVDVMS_INIT_DONE         ,"NVDVMS_INIT_DONE"         },
    {NVDVMS_OPERATIONAL_START ,"NVDVMS_OPERATIONAL_START" },
    {NVDVMS_OPERATIONAL       ,"NVDVMS_OPERATIONAL"       },
    {NVDVMS_SUSPEND_START     ,"NVDVMS_SUSPEND_START"     },
    {NVDVMS_SUSPEND           ,"NVDVMS_SUSPEND"           },
    {NVDVMS_RESUME_START      ,"NVDVMS_RESUME_START"      },
    {NVDVMS_RESUME            ,"NVDVMS_RESUME"            },
    {NVDVMS_RESUME_DONE       ,"NVDVMS_RESUME_DONE"       },
    {NVDVMS_DEINIT_PREPARE    ,"NVDVMS_DEINIT_PREPARE"    },
    {NVDVMS_DEINIT_START      ,"NVDVMS_DEINIT_START"      },
    {NVDVMS_DEINIT            ,"NVDVMS_DEINIT"            },
    {NVDVMS_DEINIT_REBOOT     ,"NVDVMS_DEINIT_REBOOT"     },
};

static void open(const std::string& f_path_str)
{
    g_slogfd = ::open(f_path_str.c_str(), O_RDWR);     /*PRQA S 3600*/
}

static void write(const std::string& f_ctx)
{
    //add \n to output format_log in slog
    std::string outString = f_ctx + "\n";

    static_cast<void>(::write(g_slogfd, outString.c_str(), outString.size()));
}

static void close()
{
    if (g_slogfd != -1) {
        static_cast<void>(::close(g_slogfd));
        g_slogfd = -1;
    } else {
        //do nothing,for QAC
    }
}

static void print_log(const char* const f_log)
{
    if (-1 == g_slogfd) {
        return;
    } else {
    }

    if (nullptr == f_log) {
        return;
    } else {
    // do nothing,for QAC
    }

    std::string message{""};
    message += f_log;
    write(message);
}


static void print_log(const char* const f_log1,const char* const f_log2)
{
    if (-1 == g_slogfd) {
        return;
    } else {
    }

    if (nullptr == f_log1) {
        return;
    } else {
    // do nothing,for QAC
    }

    if (nullptr == f_log2) {
        return;
    } else {
    // do nothing,for QAC
    }

    std::string message{""};
    message += f_log1;
    message += f_log2;
    write(message);
}

}

/* PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qac_4038*/
/* PRQA S 4079 EOF #RB_DEVIATION_PJ-W3_qac_4079*/
int32_t main(int32_t argc, char** argv)
{
    int32_t retVal = EXIT_SUCCESS;
    NvDvmsState state = NVDVMS_MIN;
    NvDvmsStatus status = NvDvmsSuccess;
    int32_t counter = 0;
    std::string vmStateGet{"Invalid"};

    Executable::open(Executable::SLOG_PATH);

    const int32_t MAX_ARGS_NUM = 2;
    if(argc > MAX_ARGS_NUM) {
        std::cout << "Input args is larger then " << MAX_ARGS_NUM << std::endl;
        return EXIT_FAILURE;
    } else if(argc > 1) {
        if(argv == nullptr) {
            std::cout << "Input args is null!" << std::endl;
            return EXIT_FAILURE;
        } else {}
    } else {}

    ara::core::Result<void> rt = ara::core::Initialize();
    if (rt.HasValue())
    {
        do {
            while ((state != NVDVMS_DEINIT_PREPARE) && (counter < 10)) {
                status = nvdvms_get_vm_state(&state);
                if (status != NvDvmsSuccess) {
                    Executable::print_log("nvdvms get vm state() call failed with error");
                    break;
                } else {
                    vmStateGet = Executable::NvDvmsStateCodeMap[state];        /*PRQA S 3000*/
                    Executable::print_log("nvdvms get vm state successfully, State is ",vmStateGet.c_str());
                }
                counter++;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }

            if (counter == 10) {
                if (state != NVDVMS_DEINIT_PREPARE) {
                    Executable::print_log("NVDVMS_DEINIT_PREPARE was not set, exit process");
                    break;
                }
            }

            Executable::print_log("cur vm state is NVDVMS_DEINIT_PREPARE, will set to deinit next line");

            status = nvdvms_set_vm_state(NVDVMS_DEINIT);

            if (status != NvDvmsSuccess) {
                Executable::print_log("nvdvms_get_vm_state() call failed with error");
                break;
            } else {
                Executable::print_log("nvdvms_set_vm_state(NVDVMS_DEINIT) successfully!");
            }
        } while(false);

        Executable::print_log("execute ara::core::Deinitialize");
        rt = ara::core::Deinitialize();

        if (false == rt.HasValue())
        {
            std::stringstream ss;
            ara::core::ErrorCode ec = rt.Error();
            ss << ec.Message();

            Executable::print_log("Initialize error: ",ss.str().c_str());

            retVal = EXIT_FAILURE;
        }
        else
        {
            Executable::print_log("ara::core::Deinitialize success");
        }
    }
    else
    {
        std::stringstream ss;
        ara::core::ErrorCode ec = rt.Error();
        ss << ec.Message();

        Executable::print_log("Initialize error: ",ss.str().c_str());

        retVal = EXIT_FAILURE;
    }

    Executable::close();
    return retVal;
}
