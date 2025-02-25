#ifndef CFGLDR_XMLCFGUTILS_HPP_INCLUDED
#define CFGLDR_XMLCFGUTILS_HPP_INCLUDED
#include <string>
#include <memory>

#include "node_parser/node.hpp"
#include "utils/AppInstId.hpp"
#include "log/IGetProcessName.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "IGetOptHelper.hpp"

#include "prd_node.hpp"

namespace prd
{
class INodeParser;
class INodeDepAdjuster;
class INodeChecker;
class IGetOptHelper;
namespace node_parser
{
class PrdCfgUtils : public log::IGetProcessName
{
public:
    PrdCfgUtils();
    ~PrdCfgUtils() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }
    PrdCfgUtils(const PrdCfgUtils& other) = delete;
    PrdCfgUtils& operator=(const PrdCfgUtils& other) = delete;

    bool parse_arguments(const int32_t argc, char* const argv[]);

    /// @brief get and check prd nodes read from configuration files
    /// @param parser concrete parse class
    /// @param adjuster used to handle the raw node info
    /// @param checker  used to check if the raw node valid or not
    /// @param config_path configuration files path
    bool load_configuration(
        INodeParser &parser,
        INodeDepAdjuster &adjuster,
        INodeChecker &checker,
        const std::string &config_path);

    void add_crash_flag(AppInstId app_id);

    bool get_process_name(AppInstId app_id, const char** process_name) const override;

    bool get_number_of_restart_attempts(AppInstId app_id, int32_t& attempts);
    void get_list_of_to_be_start_appids(AppInstIds &app_ids);

    bool get_exec_attrs(AppInstId app_id, utils::ExecInstanceAttr &attrs);

    const Nodes& get_nodes() const { return root_nodes_; }
    std::size_t size() const { return root_nodes_.size(); }
    
    const std::string& config_file() const { return config_path_; } 
    bool is_first_time() const;
private:
    bool sanity_check();
    void set_default_value();

    const prd::EnvironmentMap& get_default_env_map() const { return default_env_map_; }
private:
    std::unique_ptr<IGetOptHelper> getopt_helper_;
    prd::EnvironmentMap default_env_map_{};

    // INFO: 1. if monitor_only_mode is enabled, then always set is_first_time_ to FALSE 
    // to force to enter into monitor mode, no matter the "--crashed" argument existed
    // or not
    //       2. even if <launched_by>EM<launched_by> is configured in xml, exmd will
    // NOT spawn it in this work mode.
#ifdef WORK_MODE_MONITOR_ONLY_ENABLED
    const bool is_first_time_{false};
#else
    bool is_first_time_{true};
#endif    
    std::string config_path_{&utils::DEFAULT_CONFIG_PATH[0]};

    Nodes root_nodes_{};

};

} /* namespace node_parser */
} /* namespace prd */
#endif
