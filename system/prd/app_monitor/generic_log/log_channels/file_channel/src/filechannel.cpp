#include "filechannel.hpp"
#include "fileUtility.hpp"

namespace generic
{
namespace log
{

FileChannel::FileChannel(const String& _name, const String& _path, const LogLevel _level, UInt64 max_size_single_file)
    : FileChannelBase(_name, _path, _level)
    , m_max_single_file_size{max_size_single_file}
{

    UInt64 size = utl::fileGetSize(_path);
    if ( size > m_max_single_file_size)
    {
        String new_name {""};

        for (UInt32 filename_index = 0; filename_index < 10; ++filename_index)
        {
            new_name =_path + "_" + std::to_string(filename_index);
            if (!utl::fileExists(new_name))
            {
                break;
            }
        }

        std::rename(_path.c_str(), new_name.c_str());
    }
}
}  // namespace log
}  // namespace generic

