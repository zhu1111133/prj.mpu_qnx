#ifndef INCLUDE_FLATBUFFERS_PARSER_HELPER_HPP_
#define INCLUDE_FLATBUFFERS_PARSER_HELPER_HPP_

#include <memory>
#include <vector>
#include <string>
#include <iostream>

#include "prd_node.hpp"

#include "FlatbuffersParser.hpp"
#include "log/Log.hpp"

#include "FlatbuffersParserHelper.hpp"
#include "prd_flatcfg_generated.h"

namespace prd
{  
namespace fbs
{

template<typename ParseT>
class FlatbuffersParserHelper 
{
public:
    /// @brief specify the directory where prd confile file set locate
    /// @param dir like /etc/system/config/prd/
    /// @param nodes
    FlatbuffersParserHelper(const std::string &dir, PrdNodes &nodes)
        : parser_(dir)
        , nodes_(nodes)
    {
    }

    bool parse()
    {
        bool at_least_one_ok{false};
        std::vector<std::string> file_list;
        parser_.get_config_files(file_list);
        for (auto& file : file_list) {
            const auto buffer = parser_.load(file);
            const bool succ = parse(buffer.get());
            if (succ) {
                at_least_one_ok = true;
            }
        }
        return at_least_one_ok;
    }
private:
    bool parse(char *buf)
    {
        if (buf == nullptr) {
            return false;
        }
        
        // as the offset of buf, no opportunity to be nullptr
        const auto prd_cfg = PrdFlatBuffer::GetPrdCfg(buf);
        const auto pcomponents = prd_cfg->components();
        if (pcomponents == nullptr) {
            PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() pcomponents is nullptr");
            return false;
        }

        // PRD_Log(Severity::INFO, "FlatbuffersParserHelper::parse() components size: %d", pcomponents->size());
        for (auto iter = pcomponents->begin(); iter != pcomponents->end(); ++iter) { /*PRQA S 4687 ++ #RB_DEVIATION_PJ-W3_qacpp_4687*/
    
            if (iter->component() == nullptr) {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() component is nullptr");
                continue;
            }

            PrdNode node;
            node.component = iter->component()->str(); 

            if (iter->command() == nullptr) {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() command is nullptr");
                continue;
            } else {
                node.command = iter->command()->str(); 
            }        
    
            if (iter->arguments() != nullptr) {
                node.arguments = iter->arguments()->str();
            }
            const auto penvironment = iter->environment();
            if (penvironment != nullptr) {
                const auto penvvar = penvironment->envvar();
                if (penvvar != nullptr) {
                    node.environment.envvar = penvvar->str();
                }
                if (penvironment->clear() == PrdFlatBuffer::Clear::Clear_ALL) {
                    node.environment.clear = prd::Environment::Clear::ALL;
                } else if (penvironment->clear() == PrdFlatBuffer::Clear::Clear_NONE) {
                    node.environment.clear = prd::Environment::Clear::NONE;
                } else {
                    PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() environment clear unknown");
                    continue;                
                }
            }

            node.oneshot = iter->oneshot();

            if (const auto pdependencies = iter->dependencies()) {
                // cout << "pdependencies->size: " << pdependencies->size() << endl;
                for (auto dep_iter = pdependencies->begin(); dep_iter != pdependencies->end(); ++dep_iter) { /*PRQA S 4687 ++ #RB_DEVIATION_PJ-W3_qacpp_4687*/
                    Dependency::Type type{Dependency::Type::NOT_INIT};
                    if (dep_iter->type() == PrdFlatBuffer::DependencyType::DependencyType_RUNNING) {
                        type = Dependency::Type::RUNNING;
                    } else if (dep_iter->type() == PrdFlatBuffer::DependencyType::DependencyType_TERMINATED) {
                        type = Dependency::Type::TERMINATED;
                    } else {
                        PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends type unknown");
                        continue;
                    }

                    Dependency::State state{Dependency::State::STATELESS};
                    if (dep_iter->state() == PrdFlatBuffer::DependencyState::DependencyState_STATELESS) {
                        state = Dependency::State::STATELESS;
                    } else if (dep_iter->state() == PrdFlatBuffer::DependencyState::DependencyState_SESSION) {
                        state = Dependency::State::SESSION;
                    } else {
                        PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends state unknown");
                        continue;
                    }

                    if (dep_iter->component() == nullptr || dep_iter->component()->size() == 0) {
                        PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends component name unknown");
                        continue;
                    }
                    Dependency dependency{dep_iter->component()->str(), type, state};
                    node.dependencies.push_back(std::move(dependency));
                }
            }

            node.attempts = iter->attempts();

            if (iter->reset_level() == PrdFlatBuffer::ResetLevel::ResetLevel_SOC) {
                node.reset_level = ResetLevel::SOC;
            } else if (iter->reset_level() == PrdFlatBuffer::ResetLevel::ResetLevel_SERVICE_ONLY) {
                node.reset_level = ResetLevel::SERVICE_ONLY;
            } else if (iter->reset_level() == PrdFlatBuffer::ResetLevel::ResetLevel_NO_RST) {
                node.reset_level = ResetLevel::NO_RST;
            } else {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends reset_level unknown");
                continue;
            }

            if (iter->launched_by() == PrdFlatBuffer::LaunchedBy::LaunchedBy_EM) {
                node.launched_by = LaunchedBy::EM;
            } else if (iter->launched_by() == PrdFlatBuffer::LaunchedBy::LaunchedBy_Others) {
                node.launched_by = LaunchedBy::Others;
            } else {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends launched_by unknown");
                continue;
            }

            if (iter->shutdown_type() == PrdFlatBuffer::ShutdownType::ShutdownType_SELF) {
                node.shutdown_type = ShutdownType::SELF;
            } else if (iter->shutdown_type() == PrdFlatBuffer::ShutdownType::ShutdownType_KILL) {
                node.shutdown_type = ShutdownType::KILL;
            } else {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends shutdown_type unknown");
                continue;
            }    

            if (iter->monitored_keyword() != nullptr) {
                node.monitored_keyword = iter->monitored_keyword()->str();
            }  

            if (iter->monitor_timeout() == PrdFlatBuffer::MonitorTimeout::MonitorTimeout_MONITOR_PROCESS_DONE) {
                node.monitor_timeout = MonitorTimeout::MONITOR_PROCESS_DONE;
            } else if (iter->monitor_timeout() == PrdFlatBuffer::MonitorTimeout::MonitorTimeout_COLLECT_ONCE) {
                node.monitor_timeout = MonitorTimeout::COLLECT_ONCE;
            } else {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends monitor_timeout unknown");
                continue;
            }

            if (iter->monitor_timeout_action() == PrdFlatBuffer::MonitorTimeoutAction::MonitorTimeoutAction_NO_ACTION) {
                node.monitor_timeout_action = MonitorTimeoutAction::NO_ACTION;
            } else if (iter->monitor_timeout_action() == PrdFlatBuffer::MonitorTimeoutAction::MonitorTimeoutAction_FOLLOW_RESET_LEVEL) {
                node.monitor_timeout_action = MonitorTimeoutAction::FOLLOW_RESET_LEVEL;
            } else {
                PRD_Log(Severity::ERROR, "FlatbuffersParserHelper::parse() depends monitor_timeout_action unknown");
                continue;
            }

            node.runmask = iter->runmask();

            if (iter->user_group() != nullptr) {
                node.user_group = iter->user_group()->str();
            }

            if (iter->secpol_type() != nullptr) {
                node.secpol_type = iter->secpol_type()->str();
            }

            node.priority = iter->priority();

            const auto sched_policy = iter->policy();
            if (sched_policy == PrdFlatBuffer::PolicySched::PolicySched_SCHED_FIFO) {
                node.sched_policy = SCHED_FIFO;
            } else if (sched_policy == PrdFlatBuffer::PolicySched::PolicySched_SCHED_RR) {
                node.sched_policy = SCHED_RR;
            } else if (sched_policy == PrdFlatBuffer::PolicySched::PolicySched_SCHED_OTHER) {
                node.sched_policy = SCHED_OTHER;
            } else {
                node.sched_policy = -1;
            }

            node.enter = iter->enter();
            node.exit = iter->exit();

            node.limits.memory = iter->memory();
            node.limits.heap = iter->heap();
            node.limits.stack = iter->stack();
            node.limits.cpu = iter->cpu();

            nodes_.push_back(std::move(node)); /*PRQA S 2976 ++ #RB_DEVIATION_PJ-W3_qacpp_2976*/
        }

        return true;
    }

    ParseT parser_;
    PrdNodes &nodes_;
};

} // namespace fbs
} // namespace prd

#endif /* _INCLUDE_FLATBUFFERS_PARSER_HELPER_HPP_ */
