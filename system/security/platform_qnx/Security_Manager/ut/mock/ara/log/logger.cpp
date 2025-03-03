#include "logger.h"

namespace ara {
namespace log {

Logger &CreateLogger(std::string process, std::string file, LogLevel level) {
    static Logger sInstance;
    sInstance.setOutputStream(std::cout);
    return sInstance;
}

} // namespace log
} // namespace ara