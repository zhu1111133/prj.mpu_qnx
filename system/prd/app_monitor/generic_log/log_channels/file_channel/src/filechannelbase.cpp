#include "filechannelbase.hpp"
#include "logger.hpp"
#include "fileUtility.hpp"
namespace generic
{
namespace log
{

void FileChannelBase::write(const std::shared_ptr<LogContext> &ctx)
{
    if (level_ > ctx->getLogLevel()) {
        return;
    }
    if (!fstream_.is_open()) {
        this->open();
    }

    format(fstream_, ctx, false);
    fstream_ << std::flush;
}
const String& FileChannelBase::getPath() const
{
    return path_;
}
void FileChannelBase::setPath(const String &path)
{
    path_ = path;
    this->open();
}
FileChannelBase::FileChannelBase(const String &name, const String &path, const LogLevel level)
    : LogChannel(name, level)
    , path_(path)
{
}
Bool FileChannelBase::open()
{
    if (path_.empty()) {
        throw std::runtime_error("Log file path must be set"); /*PRQA S 3501 ++ #RB_DEVIATION_PJ-W3_qacpp_3501*/
    }
    // create the path
    fstream_.close();

    if (not utl::createPath(path_.c_str())) {
        throw std::runtime_error("can't create log path"); /*PRQA S 3501 ++ #RB_DEVIATION_PJ-W3_qacpp_3501*/
    }
    fstream_.open(FileChannelBase::path_.c_str(), std::ios::out | std::ios::app);
    if (fstream_.is_open()) {
        return true;
    }
    else {
        return false;
    }
}
void FileChannelBase::close()
{
    fstream_.close();
}
UInt64 FileChannelBase::size()
{
    return (fstream_ << std::flush).tellp();
}
FileChannelBase::~FileChannelBase()
{
    FileChannelBase::close();
}
}  // namespace log
}  // namespace generic
