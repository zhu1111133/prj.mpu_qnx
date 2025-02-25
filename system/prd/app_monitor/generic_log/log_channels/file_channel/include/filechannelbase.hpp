#ifndef FILECHANNELBASE_HPP
#define FILECHANNELBASE_HPP

#include <fstream>
#include "logchannel.hpp"

namespace generic
{
namespace log
{
class FileChannelBase : public LogChannel
{
public:
    using Ptr = std::shared_ptr<FileChannelBase>;


    explicit FileChannelBase(const String &name = "FileChannelBase", const String &path = "FileChannelBase.log", const LogLevel level = LogLevel::LTrace);

    /// Copy Semantics
    FileChannelBase(const FileChannelBase&) = delete;
    /// Move Semantics
    FileChannelBase(FileChannelBase&& that) noexcept = delete;
    /// Copy Semantics
    FileChannelBase& operator=(const FileChannelBase& that) = delete;
    /// Move Semantics
    FileChannelBase& operator=(FileChannelBase&&) = delete;

    ~FileChannelBase() override;

    void write(const std::shared_ptr<LogContext> &ctx) override;

    const String& getPath() const;
    void setPath(const String &path);

protected:
    virtual Bool open();
    virtual void close();
    virtual UInt64 size();

private:
    String path_{""};
    std::fstream fstream_{};
};

}  // namespace log
}  // namespace generic

#endif  //FILECHANNELBASE_HPP
