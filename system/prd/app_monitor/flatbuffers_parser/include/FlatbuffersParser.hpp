#ifndef INCLUDE_FLATBUFFERS_PARSER_HPP_
#define INCLUDE_FLATBUFFERS_PARSER_HPP_

#include <memory>
#include <vector>
#include <string>
#include <fstream>

namespace prd
{
namespace fbs
{

class FlatbuffersParser
{
public:
    /// @brief specify the directory where prd confile file set locate
    /// @param dir like /etc/system/config/prd/
    explicit FlatbuffersParser(
        const std::string &dir,
        const std::string &config_file_regex_module_name = "prd_(.*)_flatcfg\\.bin")
    : dir_(dir)
    , config_file_regex_module_name_(config_file_regex_module_name)
    {
    }

    virtual void error_handle() {}
    static std::unique_ptr<char[]> load(const std::string &full_path)
    {
        std::ifstream infile;
        return load(full_path, infile);
    }

    void get_config_files(std::vector<std::string> &file_list) const;

private:
    template<typename IFStreamT>
    static std::unique_ptr<char[]> load(const std::string &full_path, IFStreamT &infile) /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        // Open binary file as input with AtTheEnd flag, to easily get the file size
        infile.open(full_path.data(), std::ios::binary | std::ios::in | std::ifstream::ate);
        if (!infile.is_open()) {
            return std::unique_ptr<char[]>();
        }

        // Get the file size
        const size_t file_size = infile.tellg();
        if (infile.bad() || 0 == file_size) {
            infile.close();
            return std::unique_ptr<char[]>();
        }

        // Seek to beginning prior to read
        auto& ignored = infile.seekg(0, std::ios::beg);
        static_cast<void>(ignored);
        if (infile.bad()) {
            infile.close();
            return std::unique_ptr<char[]>();
        }

        std::unique_ptr<char[]> buffer{new char[file_size]};
        {
            auto& ignored = infile.read(buffer.get(), static_cast<std::streamsize>(file_size));
            static_cast<void>(ignored);
        }

        // Ignore error handling for close(), we got what we need
        infile.close();
        return std::move(buffer);
    }

    std::string dir_;
    std::string config_file_regex_module_name_;    
};

} // namespace fbs
} // namespace prd

#endif /* _INCLUDE_FLATBUFFERS_PARSER_HPP_ */
