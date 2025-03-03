#ifndef FILECHANNEL_HPP
#define FILECHANNEL_HPP

#include "filechannelbase.hpp"

namespace generic
{
namespace log
{

class FileChannel : public FileChannelBase
{
public:
    using Ptr = std::shared_ptr<FileChannel>;

    /// Explicit parameterized constructor
    explicit FileChannel() noexcept = default;

    explicit FileChannel(const String& _name = "FileChannel", const String& _path = "FileChannel.log", const LogLevel _level = LogLevel::LTrace, UInt64 max_size_single_file = 1024 * 1024 *5);

    /// Copy Semantics
    FileChannel(const FileChannel&) = delete;
    /// Move Semantics
    FileChannel(FileChannel&& that) noexcept = delete;
    /// Copy Semantics
    FileChannel& operator=(const FileChannel& that) = delete;
    /// Move Semantics
    FileChannel& operator=(FileChannel&&) = delete;

    /// Virtual destructor
    ~FileChannel() override = default;

private:
    UInt64 m_max_single_file_size{0};

};

}  // namespace log
}  // namespace generic

#endif  //FILECHANNEL_HPP
