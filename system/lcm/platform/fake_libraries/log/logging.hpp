#ifndef FAKE_LIBRARIES_LOG_LOGGING_HPP
#define FAKE_LIBRARIES_LOG_LOGGING_HPP
#include <cstdarg>
#include <stdint.h>
#include <cstdio>
#include <string>
#include <iostream>

class ScopedCout
{
public:
    ScopedCout(
        const std::string &filename,
        int line_num,
        const std::string &func_name)
    : os(std::cout)
    , _filename{filename}
    , _line_num{line_num}
    , _func_name{func_name}
    {
        auto pos = filename.rfind("/");
        if (pos != std::string::npos) {
            _filename = filename.substr(pos+1);
        }
    }

    template<typename T>
    ScopedCout& operator<<(const T& value) {
        if (_has_content == false) {
            _has_content = true;
            os << _filename << "[" << _line_num << "]" << ":" << _func_name << "() - ";
        }
        os << value;
        return *this;
    }

    ~ScopedCout() {
        if (_has_content) {
            os << std::endl;
        }
    }

private:
    std::ostream& os;
    bool _has_content{false};
    std::string _filename;
    int32_t _line_num;
    std::string _func_name;
};

#define LOG_FATAL ScopedCout(__FILE__, __LINE__, __FUNCTION__)
#define LOG_ERROR ScopedCout(__FILE__, __LINE__, __FUNCTION__)
#define LOG_WARN ScopedCout(__FILE__, __LINE__, __FUNCTION__)
#define LOG_INFO ScopedCout(__FILE__, __LINE__, __FUNCTION__)
#define LOG_DEBUG ScopedCout(__FILE__, __LINE__, __FUNCTION__)

#endif
