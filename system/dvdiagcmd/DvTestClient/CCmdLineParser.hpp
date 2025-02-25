
/*
 * Copyright (c) 2018-2022, NVIDIA CORPORATION.  All rights reserved.
 *
 * NVIDIA CORPORATION and its licensors retain all intellectual property
 * and proprietary rights in and to this software, related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA CORPORATION is strictly prohibited.
 */

/* STL Headers */
#include <unistd.h>
#include <getopt.h>
#include <vector>
#include <iomanip>
#include <unistd.h>


#ifndef CCMDPARSER_HPP
#define CCMDPARSER_HPP

using namespace std;

class CCmdLineParser
{
public:
    enum DV_CMD
    {
        SetLedState   = 1,
        GetLedState,
        SlayCamera,
        SetCameraTestPattern,
        ShowCameraOnDisplay,
        DumpCameraYuv,
        PullCameraYuv,
        DeleteCameraYuv,
        CombineAllCamerasToDisplay,
        CombineCameraGroupToDisplay,
        StopCameraPreview,
        SetDisplayTestPattern,
        GnssPpsinStatus,
        GnssAvailableSatellites,
        GnssBand,
        GnssPositionInfo,
        GnssGyro,
        GnssAccele,
        HsmStatus,
        RequestDumpResult,
        SetVlan69Ip,
        GetPocStatus,
        SetCpuLoad,
        SetBpuLoad,
        SetGpuLoad,
        StopCpuLoad,
        StopGpuLoad,
        StopBpuLoad,
        INVALID,
    };

    DV_CMD m_cmd = INVALID;
    uint32_t m_cam_id = 0;
    uint32_t m_disp_id = 0;
    uint32_t led_id = 0;
    uint32_t state = 0;
    uint32_t m_cam_group_id = 0;
    uint32_t m_color = 0;
    uint32_t level = 0;
    uint32_t bpu_level = 0;
    std::vector<uint32_t> load;
    ara::core::String path;
    ara::core::String user_name, pass_word, sftp_ip;
    uint32_t sftp_port = 0;
    ara::core::String ip;

    static void ShowUsage(void)
    {
        cout << "Usage:\n";
        cout << "-h or --help                               :Prints this help\n";
        cout << "SetLedState led_id(0) state(0|1)           :Enable or disable of LED\n";
        cout << "GetLedState led_id(0)                      :Get state of LED\n";
        cout << "SlayCamera                                 :Slay camera service\n";
        cout << "SetCameraTestPattern camera_id(0-12) state(0|1) :Enable or disable camera test pattern\n";
        cout << "ShowCameraOnDisplay camera_id(0-12) display_id(0-2)  :Show camera on a display\n";
        cout << "DumpCameraYuv camera_id(0-12)              :Dump a camera to a file cam_id(0-15)_date(yyyymmddHHMMSS).yuv\n\n";
        cout << "PullCameraYuv path, user_name, pass_word, sftp_ip, sftp_port  :Pull Yuv data to a PC\n";
        cout << "DeleteCameraYuv                            :Delete Yuv data\n";
        cout << "CombineAllCamerasToDisplay display_id(0-2) :Show all camera to a display\n";
        cout << "CombineCameraGroupToDisplay camera_group_id(0-4) display_id(0-2) :Show a camera group to a display\n";
        cout << "StopCameraPreview                          :stop camera display\n";
        cout << "SetDisplayTestPattern  display_id(0-2) color(0-2) state(0|1)  :Enable or disable display test pattern\n";
        cout << "GnssPpsinStatus                            :Get gnss pin status\n";
        cout << "GnssAvailableSatellites                    :Get gnss available satellites\n";
        cout << "GnssBand                                   :Get gnss band\n";
        cout << "GnssPositionInfo                           :Get gnss position info\n";
        cout << "GnssGyro                                   :Get gnss gyro info\n";
        cout << "GnssAccele                                 :Get gnss acceleration info\n";
        cout << "HsmStatus                                  :Get hsm status\n";
        cout << "RequestDumpResult camera_id(0-12)          :Get DumpResult\n";
        cout << "SetVlan69Ip  ip                            :Set Vlan69 Ip\n";
        cout << "GetPocStatus                               :Get Poc Status\n";
        cout << "SetCpuLoad level(0-4) level(0-4) ..        :Set CpuLoad\n";
        cout << "SetBpuLoad level(5-100)                    :Set CpuLoad\n";
        cout << "SetGpuLoad level(0-4)                      :Set GpuLoad\n";
        cout << "StopCpuLoad                                :Stop CpuLoad\n";
        cout << "StopBpuLoad                                :Stop BpuLoad\n";
        cout << "StopGpuLoad                                :Stop GpuLoad\n";

        return;
    }

    int Parse(int argc, char* argv[])
    {
        if(argc < 2)
        {
            ShowUsage();
            return -1;
        }
        if(!strcmp(argv[1], "-h") || !strcmp(argv[1], "--help"))
        {
            ShowUsage();
            return -1;
        }

        if(!strcmp(argv[1], "SetLedState"))
        {
            if(argc < 4)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetLedState;
            led_id = std::stoi(argv[2], nullptr, 10);
            state = std::stoi(argv[3], nullptr, 10);

        }
        else if(!strcmp(argv[1], "GetLedState"))
        {
            m_cmd = DV_CMD::GetLedState;
            led_id = std::stoi(argv[2], nullptr, 10);
        }
        else if(!strcmp(argv[1], "SlayCamera"))
        {
            m_cmd = DV_CMD::SlayCamera;
        }
        else if(!strcmp(argv[1], "SetCameraTestPattern"))
        {
            if(argc < 4)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetCameraTestPattern;
            m_cam_id = std::stoi(argv[2], nullptr, 10);
            state = std::stoi(argv[3], nullptr, 10);
        }
        else if(!strcmp(argv[1], "ShowCameraOnDisplay"))
        {
            if(argc < 4)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::ShowCameraOnDisplay;
            m_cam_id = std::stoi(argv[2], nullptr, 10);
            m_disp_id = std::stoi(argv[3], nullptr, 10);

        }
        else if(!strcmp(argv[1], "DumpCameraYuv"))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::DumpCameraYuv;
            m_cam_id = std::stoi(argv[2], nullptr, 10);
        }
        else if(!strcmp(argv[1], "PullCameraYuv"))
        {
            if(argc < 6)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::PullCameraYuv;
            path = argv[2];
            user_name = argv[3];
            pass_word = argv[4];
            sftp_ip = argv[5];
            sftp_port = std::stoi(argv[6], nullptr, 10);
        }
        else if(!strcmp(argv[1], "DeleteCameraYuv"))
        {
            m_cmd = DV_CMD::DeleteCameraYuv;
        }
        else if(!strcmp(argv[1], "CombineAllCamerasToDisplay"))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::CombineAllCamerasToDisplay;
            m_disp_id = std::stoi(argv[2], nullptr, 10);
        }

        else if(!strcmp(argv[1], "CombineCameraGroupToDisplay"))
        {
            if(argc < 4)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::CombineCameraGroupToDisplay;
            m_cam_group_id = std::stoi(argv[2], nullptr, 10);
            m_disp_id = std::stoi(argv[3], nullptr, 10);
        }

        else if(!strcmp(argv[1], "StopCameraPreview"))
        {
            m_cmd = DV_CMD::StopCameraPreview;
        }

        else if(!strcmp(argv[1], "SetDisplayTestPattern"))
        {
            if(argc < 5)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetDisplayTestPattern;
            m_disp_id = std::stoi(argv[2], nullptr, 10);
            m_color = std::stoi(argv[3], nullptr, 10);
            state = std::stoi(argv[4], nullptr, 10);
        }
        else if(!strcmp(argv[1], "GnssPpsinStatus"))
        {
            m_cmd = DV_CMD::GnssPpsinStatus;
        }
        else if(!strcmp(argv[1], "GnssAvailableSatellites"))
        {
            m_cmd = DV_CMD::GnssAvailableSatellites;
        }
        else if(!strcmp(argv[1], "GnssBand"))
        {
            m_cmd = DV_CMD::GnssBand;
        }
        else if(!strcmp(argv[1], "GnssPositionInfo"))
        {
            m_cmd = DV_CMD::GnssPositionInfo;
        }
        else if(!strcmp(argv[1], "GnssGyro"))
        {
            m_cmd = DV_CMD::GnssGyro;
        }
        else if(!strcmp(argv[1], "GnssAccele"))
        {
            m_cmd = DV_CMD::GnssAccele;
        }
        else if(!strcmp(argv[1], "HsmStatus"))
        {
            m_cmd = DV_CMD::HsmStatus;
        } else if(!strcmp(argv[1], "RequestDumpResult"))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::RequestDumpResult;
            m_cam_id = std::stoi(argv[2], nullptr, 10);
        } else if(!strcmp(argv[1], "SetVlan69Ip"))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetVlan69Ip;
            ip = argv[2];
        } else if(!strcmp(argv[1], "GetPocStatus"))
        {
            if(argc < 2)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::GetPocStatus;
        } else if(!strcmp(argv[1], "StopGpuLoad")) {
            if(argc < 2)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::StopGpuLoad;
        } else if(!strcmp(argv[1], "SetCpuLoad")) {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetCpuLoad;
            for(int i = 2; i < argc; i++)
            {
                load.push_back(std::stoi(argv[i], nullptr, 10));
            }
        } else if(!strcmp(argv[1], "SetBpuLoad")) {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetBpuLoad;

            bpu_level = std::stoi(argv[2], nullptr, 10);

        } else if(!strcmp(argv[1], "StopCpuLoad")) {
            if(argc < 2)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::StopCpuLoad;
        } else if(!strcmp(argv[1], "StopBpuLoad")) {
            if(argc < 2)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::StopBpuLoad;
        } else if(!strcmp(argv[1], "SetGpuLoad")) {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = DV_CMD::SetGpuLoad;
            level = std::stoi(argv[2], nullptr, 10);
        }
        return 0;
    }

};

#endif //CCMDPARSER_HPP
