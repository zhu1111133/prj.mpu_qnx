
/*
 * Copyright (c) 2018-2022, NVIDIA CORPORATION.  All rights reserved.
 *
 * NVIDIA CORPORATION and its licensors retain all intellectual property
 * and proprietary rights in and to this software, related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA CORPORATION is strictly prohibited.
 */
#ifndef CCMDPARSER_HPP
#define CCMDPARSER_HPP

/* STL Headers */
#include <unistd.h>
#include <getopt.h>
#include <vector>
#include <iomanip>

namespace cm
{

class CCmdLineParser
{
public:
    enum PD_CMD : uint8_t
    {
        DumpCameraYuv = 1,
        DeleteCameraYuv,
        QueryDumpResult,
        QueryPocStatus,
        QueryGPIOStatus,
        GetSerDesPinstatus,
        GetFrameLostInfo,
        GetFrameRateInfo,
        INVALID,
    };

    PD_CMD m_cmd = INVALID;
    uint32_t m_cam_id = 0;
    ara::core::String file_path;

    static void ShowUsage(void)
    {
        std::cout << "Usage:\n";
        std::cout << "-h or --help                               :Prints this help\n";
        std::cout << "DumpCameraYuv camera_id(0-12)              :Dump a camera to a file cam_id(0-15)_date(yyyymmddHHMMSS).yuv\n\n";
        std::cout << "DeleteCameraYuv                            :Delete Yuv data\n";
        std::cout << "QueryDumpResult camera_id(0-12)            :Get DumpResult\n";
        std::cout << "QueryPocStatus                             :Query the power status of all cameras\n";
        std::cout << "QueryGPIOStatus                            :Query the several special gpio status\n";
        std::cout << "GetSerDesPinstatus                         :Get serdes pin status\n";
        std::cout << "GetFrameLostInfo                           :Get frame lost info\n";
        std::cout << "GetFrameRateInfo                           :Get frame rate info\n";
        return;
    }

    int32_t Parse(int32_t argc, char* argv[])
    {
        if(argc < 2)
        {
            ShowUsage();
            return -1;
        }
        if(!static_cast<bool>(std::string(argv[1]).compare("-h")) || !static_cast<bool>(std::string(argv[1]).compare("--help")))
        {
            ShowUsage();
            return -1;
        }

        if(!static_cast<bool>(std::string(argv[1]).compare("DumpCameraYuv")))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = PD_CMD::DumpCameraYuv;
            m_cam_id = static_cast<uint32_t>(std::stoi(argv[2], nullptr, 10));
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("DeleteCameraYuv")))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = PD_CMD::DeleteCameraYuv;
            file_path = argv[2];
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("QueryDumpResult")))
        {
            if(argc < 3)
            {
                ShowUsage();
                return -1;
            }
            m_cmd = PD_CMD::QueryDumpResult;
            m_cam_id = static_cast<uint32_t>(std::stoi(argv[2], nullptr, 10));
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("QueryPocStatus")))
        {
            m_cmd = PD_CMD::QueryPocStatus;
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("QueryGPIOStatus")))
        {
            m_cmd = PD_CMD::QueryGPIOStatus;
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("GetSerDesPinstatus")))
        {
            m_cmd = PD_CMD::GetSerDesPinstatus;
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("GetFrameLostInfo")))
        {
            m_cmd = PD_CMD::GetFrameLostInfo;
        }
        else if(!static_cast<bool>(std::string(argv[1]).compare("GetFrameRateInfo")))
        {
            m_cmd = PD_CMD::GetFrameRateInfo;
        }
        else
        {
            ShowUsage();
            return -1;
        }

        return 0;
    }

};
}
#endif //CCMDPARSER_HPP
