#include "DvTestClient.hpp"
#include "CCmdLineParser.hpp"
namespace Executable
{
static std::atomic<bool> stopMain { false };
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}

// namespace Executable
int32_t handleDvCmd(CCmdLineParser &parser)
{
    DvTestClient t_client;
    switch(parser.m_cmd)
    {
    case CCmdLineParser::SetLedState:
        t_client.SetLedState(static_cast<LED_ID>(parser.led_id),
                             static_cast<STATE_OF_LED>(parser.state));
        break;
    case CCmdLineParser::GetLedState:
        t_client.GetLedState(static_cast<LED_ID>(parser.led_id));
        break;
    case CCmdLineParser::SlayCamera:
        t_client.SlayCamera();
        break;
    case CCmdLineParser::SetCameraTestPattern:
        t_client.SetCameraTestPattern(static_cast<CAMERA_ID>(parser.m_cam_id), static_cast<TP_STATE>(parser.state));
        break;
    case CCmdLineParser::ShowCameraOnDisplay:
        t_client.ShowCameraOnDisplay(static_cast<CAMERA_ID>(parser.m_cam_id),
                                     static_cast<DISPLAY_ID>(parser.m_disp_id));
        break;
    case CCmdLineParser::DumpCameraYuv:
        t_client.DumpCameraYuv(static_cast<CAMERA_ID>(parser.m_cam_id));
        break;
    case CCmdLineParser::PullCameraYuv:
        t_client.PullCameraYuv(parser.path, parser.user_name,
                               parser.pass_word, parser.sftp_ip, parser.sftp_port);
        break;
    case CCmdLineParser::DeleteCameraYuv:
        t_client.DeleteCameraYuv();
        break;
    case CCmdLineParser::CombineAllCamerasToDisplay:
        t_client.CombineAllCamerasToDisplay(static_cast<DISPLAY_ID>(parser.m_disp_id));
        break;
    case CCmdLineParser::CombineCameraGroupToDisplay:
        t_client.CombineCameraGroupToDisplay(static_cast<CAMERA_GROUP_ID>(parser.m_cam_group_id),
                                             static_cast<DISPLAY_ID>(parser.m_disp_id));
        break;
    case CCmdLineParser::StopCameraPreview:
        t_client.StopCameraPreview();
        break;
    case CCmdLineParser::SetDisplayTestPattern:
        t_client.SetDisplayTestPattern(static_cast<DISPLAY_ID>(parser.m_disp_id), static_cast<COLOR>(parser.m_color),
                                       static_cast<TP_STATE>(parser.state));
        break;
    case CCmdLineParser::GnssPpsinStatus:
        t_client.GnssPpsinStatus();
        break;
    case CCmdLineParser::GnssAvailableSatellites:
        t_client.GnssAvailableSatellites();
        break;
    case CCmdLineParser::GnssBand:
        t_client.GnssBand();
        break;
    case CCmdLineParser::GnssPositionInfo:
        t_client.GnssPositionInfo();
        break;
    case CCmdLineParser::GnssGyro:
        t_client.GnssGyro();
        break;
    case CCmdLineParser::GnssAccele:
        t_client.GnssAccele();
        break;
    case CCmdLineParser::HsmStatus:
        t_client.HsmStatus();
        break;
    case CCmdLineParser::RequestDumpResult:
        t_client.RequestDumpResult(static_cast<CAMERA_ID>(parser.m_cam_id));
        break;
    case CCmdLineParser::SetVlan69Ip:
        t_client.SetVlan69Ip(parser.ip);
        break;
    case CCmdLineParser::GetPocStatus:
        t_client.GetPocStatus();
        break;
    case CCmdLineParser::SetCpuLoad:
    {
        std::vector<LOAD_LEVEL> level;
        for (auto iter = parser.load.begin(); iter != parser.load.end(); ++iter)
        {
            level.push_back(static_cast<LOAD_LEVEL>(*iter));
        }
        t_client.SetCpuLoad(level);
    }
    break;
    case CCmdLineParser::SetBpuLoad:
        t_client.SetBpuLoad(parser.bpu_level);
        break;
    case CCmdLineParser::SetGpuLoad:
        t_client.SetGpuLoad(static_cast<LOAD_LEVEL>(parser.level));
        break;
    case CCmdLineParser::StopCpuLoad:
        t_client.StopCpuLoad();
        break;
    case CCmdLineParser::StopGpuLoad:
        t_client.StopGpuLoad();
        break;
    case CCmdLineParser::StopBpuLoad:
        t_client.StopBpuLoad();
        break;
    default:
        break;
    }
    return 0;
}
int main (int argc, char* argv[])
{
    /* Initalize adaptive AUTOSAR middleware components */
    /* the Persistency shall read in the manifest information and prepare the access structures to all Key-
       Value Storages and File Storages that are defined in the manifest */
    ara::core::Result<void> rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        return EXIT_FAILURE;
    }
    /*Create the Logger "myLogger" */
    ara::log::Logger &myLogger { ara::log::CreateLogger("DVDIAG", "DvTestClient",
                                 ara::log::LogLevel::kVerbose) };

    const std::string APP_NAME { "/Exe_Proc_DvTestClient" };    // unique identifier
    // This function initialises COM-Runtime
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    std::signal(SIGINT, &Executable::signalHandler);
    std::signal(SIGTERM, &Executable::signalHandler);

    myLogger.LogDebug() << "hello DvTestClient v2.1 OK?";

    ExecutionClient exec_client;
    exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    CCmdLineParser parser;
    parser.Parse(argc, argv);

    // Shutdown the components
    // For apps which are not started by the ExM (EcuCfg) it is not possible to report the state to
    // ExM exec_client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    handleDvCmd(parser);

//    while (Executable::stopMain == 0)
//    {
//        std::this_thread::sleep_for(std::chrono::milliseconds(50));
//    }

    // Shutdown the components
    myLogger.LogInfo() << "component shutdown";

    /* all File Storages are persisted, and that not persisted
       values in all Key-Value Storages are dropped */
    ara::core::Deinitialize();


    return EXIT_SUCCESS;
}
