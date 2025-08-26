#include "CommonFuncs.h"

#include "ara/nm/networkstate_proxy.h"

#include <gtest/gtest.h>

bool getTimerId(const std::string file_path,
                const char* prefix,
                const char* pncId,
                std::string& timerId,
                uint32_t pass /* = 0*/)
{
    bool ret = false;

    std::ifstream ifs(file_path, std::ios::in);
    if (ifs.fail() == false)
    {
        std::size_t pos = 0;
        std::string str;
        while (getline(ifs, str))
        {
            pos = str.find(prefix);
            if (pos != std::string::npos)
            {
                std::string id = str.substr(pos, str.length() - pos);
                std::stringstream ss(id);
                std::string temp;
                int32_t i;
                for (i = 0; i < 8; ++i)
                {
                    if (!std::getline(ss, temp, ' '))
                    {
                        std::cout << "getline error1" << std::endl;
                        break;
                    }
                }
                if (i == 8)
                {
                    if (std::string(pncId) != temp)
                    {
                        // std::cout << "nomatch pncID:" << pncId << " temp:" << temp << std::endl;
                        continue;
                    }
                }
                std::stringstream ss2(id);
                for (i = 0; i < 6; ++i)
                {
                    if (!std::getline(ss2, temp, ' '))
                    {
                        std::cout << "getline error2" << std::endl;
                        break;
                    }
                }
                if (i == 6)
                {
                    if (pass > 0)
                    {
                        --pass;
                        std::cout << "pass pncId:" << pncId << " timerId:" << timerId << std::endl;
                        continue;
                    }
                    timerId = temp;
                    std::cout << "pncId:" << pncId << " timerId:" << timerId << std::endl;
                    ret = true;
                    break;
                }
            }
        }
    }
    return ret;
}
void getStartStopTime(const std::string file_path,
                      std::size_t pos,
                      const std::string& start_target,
                      const std::string& end_target,
                      uint32_t& start_time,
                      uint32_t& end_time,
                      bool reverse /* = false*/,
                      uint32_t pass /* = 0*/)
{
    std::ifstream ifs(file_path, std::ios::in);
    if (ifs.fail() == false)
    {
        auto foundPos          = ifs.tellg();
        std::string str_first  = "";
        std::string str_second = "";
        std::string str;
        if (pos > 0)
        {
            ifs.seekg(pos, std::ios::beg);
        }
        pos = 0;
        while (getline(ifs, str))
        {
            // 2021/12/13 XX:XX:XX.XXXXXX
            if (str_first.empty())
            {
                if (reverse == false)
                {
                    pos = str.find(start_target, pos + 1);
                }
                else
                {
                    pos = str.find(end_target, pos + 1);
                }
                if (pos != std::string::npos)
                {
                    if (pass > 0)
                    {
                        --pass;
                        continue;
                    }
                    if (reverse != false)
                    {
                        foundPos = ifs.tellg();
                        // std::cout << "foundPos " << foundPos << std::endl;
                        ifs.seekg(0, std::ios::beg);
                    }
                    str_first = str.substr(11, 12) + ":";
                    str_first.replace(8, 1, ":");
                    // std::cout << "str_first " << str_first << std::endl;
                }
            }
            else if (str_second.empty() || reverse != false)
            {
                if (reverse == false)
                {
                    pos = str.find(end_target, pos + 1);
                    if (pos != std::string::npos)
                    {
                        str_second = str.substr(11, 12) + ":";
                        str_second.replace(8, 1, ":");
                        // std::cout << "str_second " << str_second << std::endl;
                        break;
                    }
                }
                else
                {
                    pos = str.find(start_target, pos + 1);
                    if (pos != std::string::npos)
                    {
                        if (ifs.tellg() > foundPos)
                        {
                            if (str_second.empty())
                            {
                                str_second = str.substr(11, 12) + ":";
                                str_second.replace(8, 1, ":");
                                // std::cout << "str_secondB " << str_second << std::endl;
                            }
                            break;
                        }
                        else
                        {
                            str_second = str.substr(11, 12) + ":";
                            str_second.replace(8, 1, ":");
                            // std::cout << "str_secondA " << str_second << std::endl;
                        }
                    }
                }
            }
        }
        if ((str_first.empty()) || (str_second.empty()))
        {
            std::cout << "str_first or str_second is empty." << std::endl;
            return;
        }
        else
        {
            end_time = 0;
            std::stringstream ss_first(str_first);
            std::stringstream ss_second(str_second);

            try
            {
                uint32_t msec;
                std::string temp;
                start_time = 0;
                for (msec = 60 * 60 * 1000; std::getline(ss_first, temp, ':');
                     (msec != 1000) ? (msec /= 60) : (msec = 1))
                {
                    start_time += std::stoi(temp) * msec;
                }
                end_time = 0;
                for (msec = 60 * 60 * 1000; std::getline(ss_second, temp, ':');
                     (msec != 1000) ? (msec /= 60) : (msec = 1))
                {
                    end_time += std::stoi(temp) * msec;
                }
                if (reverse != false)
                {
                    start_time ^= end_time;
                    end_time ^= start_time;
                    start_time ^= end_time;
                }
                std::cout << "interval :" << end_time - start_time << std::endl;
            }
            catch (const std::invalid_argument& e)
            {
                std::cout << e.what() << "stoi() error." << std::endl;
            }
        }
    }
    else
    {
        std::cout << "ifstream Failed." << file_path << std::endl;
    }
}

void getStartStopTime(const std::string file_path,
                      std::size_t pos,
                      const std::string& target,
                      uint32_t& start_time,
                      uint32_t& end_time,
                      bool reverse /* = false*/,
                      uint32_t pass /* = 0*/)
{
    getStartStopTime(file_path, pos, target, target, start_time, end_time, reverse, pass);
}

void makeFatalBt(const char* errLog)
{
    KILL_NM();
    SYNC_LOG();
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_NOT_FOUND,
            NM_ABORTED,
            std::string(errLog),
            NM_CONFIG_FATAL_ENDLOG,
        };

        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        bool bNotFound  = false;
        for (const auto& stateLog : stateList)
        {
            if (bNotFound == false)
            {
                if (stateLog.find(NM_NOT_FOUND) != std::string::npos)
                {
                    bNotFound = true;
                    continue;
                }
                std::cout << "find " << stateLog << std::endl;
                pos = str.find(stateLog, pos + 1);
                EXPECT_NE(pos, std::string::npos);
            }
            else
            {
                std::cout << "not find " << stateLog << std::endl;
                EXPECT_EQ(str.find(stateLog, pos + 1), std::string::npos);
                bNotFound = false;
            }
        }
    }
}
