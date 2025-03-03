#include <iostream>
#include "inc_protocol/inc_logger.h"


class logger : public platform::inc::inc_logger
{
public:
    logger(){}
    virtual ~logger(){}
    void logout(platform::inc::LogLevel level, std::string logstr) override
    {
        std::cout << "LogLevel [" << static_cast<int32_t>(level) << "]" << logstr << std::endl;
    }
};