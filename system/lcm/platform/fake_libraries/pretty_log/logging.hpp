#ifndef FAKE_LIBRARIES_PRETTY_LOG_LOGGING_HPP
#define FAKE_LIBRARIES_PRETTY_LOG_LOGGING_HPP
#include <cstdarg>
#include <stdint.h>
#include <cstdio>
#include <string>
#include <iostream>

namespace stm
{
class ScopedCout
{
public:
    ScopedCout(const std::string &tag_name)
    : _os(std::cout)
    , _tag_name(tag_name)
    {
   
    }

    template<typename T>
    ScopedCout& operator<<(const T& value) {
        if (_has_content == false) {
            _has_content = true;
            if (not _tag_name.empty()) {
                _os << "[" << _tag_name << "] ";
            }
        }
        _os << value;
        return *this;
    }

    ~ScopedCout() {
        if (_has_content) {
            _os << std::endl;
        }
    }

private:
    std::ostream& _os;
    const std::string &_tag_name;
    bool _has_content{false};
};

} // namespace stm

#endif
