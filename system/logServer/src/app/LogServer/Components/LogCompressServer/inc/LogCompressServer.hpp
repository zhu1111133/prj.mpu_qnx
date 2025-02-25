#ifndef LOG_COMPRESS_SERVER_H_
#define LOG_COMPRESS_SERVER_H_

#include<iostream>
#include<sys/types.h>
#include<unistd.h>
#include<stdint.h>
#include<vector>
#include<signal.h>

namespace log{

class LogCompress
{
public:
    static LogCompress& getInstance()
    {
        static LogCompress logcompress_;  
        return logcompress_;
    }
    int32_t SystemCmdExecution(const char* cmd);
private:
    LogCompress(){}
    ~LogCompress(){}
    LogCompress(const LogCompress&) = delete;
    LogCompress& operator=(const LogCompress&) = delete;
};

}/*namespace log*/
#endif /*LOG_COMPRESS_SERVER_H_*/