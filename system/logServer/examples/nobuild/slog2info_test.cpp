#include <future>
#include <string>
#include <fstream>
#include <ostream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <unistd.h>
#include <algorithm>
#include <chrono>
#include <sys/slog2.h>
#include <slog2_parse.h>
#include <vector>
#include <numeric>

//#include "base/LogFileHelper.h"

std::string write_file_path;
int read_type = 0;
int disable_type = 0;

static std::map<int, std::string> gServerity
{
    {0, "SLOG2_SHUTDOWN"},
    {1, "SLOG2_CRITICAL"},
    {2, "SLOG2_ERROR"},
    {3, "SLOG2_WARNING"},
    {4, "SLOG2_NOTICE"},
    {5, "SLOG2_INFO"},
    {6, "SLOG2_DEBUG1"},
    {7, "SLOG2_DEBUG2"},
};

class BufferData
{
public:
    BufferData() = delete;
    BufferData(const BufferData &) = delete;
    void operator=(const BufferData &) = delete;

    BufferData(uint32_t size)
    {
        mData = new uint8_t[size]();
        mDatalen = 0;
        mMaxCapacity = size;
    }
    ~BufferData()
    {
        if (mData)
        {
            delete[] mData;
            mData = nullptr;
        }
    }

    uint32_t unused()
    {
        return mMaxCapacity - mDatalen;
    }

    uint32_t fillLen()
    {
        return mDatalen;
    }

    void setFillLen(uint32_t size)
    {
        mDatalen = size;
    }

    const uint8_t *data()
    {
        return mData;
    }

    void append(const void *data, uint32_t len)
    {
        if (unused() < len)
        {
            return;
        }
        memcpy(mData + mDatalen, data, len);
        mDatalen += len;
    }

private:
    uint8_t *mData;
    uint32_t mDatalen;
    uint32_t mMaxCapacity;
};






void LogFormat(const slog2_packet_info_t *info, void *payload, std::stringstream &log)
{
    // Get seconds
    time_t tick = (time_t)(info->timestamp / 1000000000);
    struct tm *tm = localtime(&tick);
    std::string sTime;
    if (tm == NULL)
    {
        sTime = "Wrong time format ";
    }
    else
    {
        char s[40] = {};
        strftime(s, sizeof(s), "%Y-%m-%d %H:%M:%S", tm);
        sTime += (std::string(s) + "." + std::to_string((info->timestamp / 1000000) % 1000));
    }

    auto search = gServerity.find(info->severity);
    log << sTime << std::setw(30) << info->file_name << std::setw(5) << info->sequence_number
        << std::setw(6) << info->thread_id << std::setw(15) << search->second << "("
        << search->first << ")"
        << " " << std::string(static_cast<char *>(payload)) << "\n";
}

static int sloggerinfo_callback(slog2_packet_info_t *info,
                                void *payload, void *param)
{
    if (disable_type)
    {
        return 0;
    }

    // get name form file_name
    auto d = strchr(info->file_name, '.');
    auto name = std::string(info->file_name).substr(0, d - info->file_name);


    std::stringstream log;
    LogFormat(info, payload, log);
    std::string str(log.str());
    

    if (!str.empty() && !write_file_path.empty() && (param != nullptr))
    {
        ::fwrite(str.c_str(), str.size(), 1, (FILE *)param);
    }

    return 0;
}

int main(int argc, char **argv)
{
    int result;
    while ((result = getopt(argc, argv, "w:r:d:")) != -1)
    {
        switch (result)
        {
        case 'w':
            write_file_path = optarg;
            printf("%s:%d write %s\n", __func__, __LINE__, write_file_path.c_str());
            break;
        case 'r':
            read_type = atoi(optarg);
            printf("%s:%d read_type:%d\n", __func__, __LINE__, read_type);
            break;
        case 'd':
            disable_type = atoi(optarg);
            printf("%s:%d disable_type:%d\n", __func__, __LINE__, disable_type);
            break;
        default:
            break;
        }
    }

    std::vector<FILE *> fp_vec;
    switch (read_type)
    {
    case 0:
    {
        auto ret_async = std::async(std::launch::async,
                                    [&]()
                                    {
                                        FILE *fp = nullptr;
                                        if (!write_file_path.empty())
                                        {
                                            fp = ::fopen(
                                                (write_file_path + "/" + "slog2_test").c_str(),
                                                "wb");
                                            if (fp == nullptr)
                                            {
                                                printf("fp:null:%s\n", write_file_path.c_str());
                                            }
                                        }
                                        fp_vec.emplace_back(fp);
                                        printf("enter slog2_parse_all\n");
                                        pthread_setname_np(pthread_self(), "slog2_test");
                                        slog2_packet_info_t packet_info
                                            = SLOG2_PACKET_INFO_INIT;
                                        slog2_parse_all(SLOG2_PARSE_FLAGS_DYNAMIC, NULL, NULL,
                                                        &packet_info, sloggerinfo_callback,
                                                        fp);
                                        printf("exit slog2_parse_all\n");
                                    });
        ret_async.get();

        break;
    }
    default:
        printf("%s:%d not identify read_type:%d\n", __func__, __LINE__, read_type);
        break;
    }

    for (auto fp : fp_vec)
    {
        ::fclose(fp);
    }

    return 0;
}