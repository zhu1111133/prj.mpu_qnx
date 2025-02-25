#include <sys/stat.h>
#include <sys/types.h>

#include <fcntl.h>
#include <unistd.h>

#include <algorithm>
#include <set>
#include <iostream>
#include <cstring>
#include <string>

#include "slm2prd_transition_node.h"
#include "Slm2InnerXmlParser.h"
#include "InnerXmlPatcher.h"

#include "tools_common.h"

#include "monitored_services.h"

using std::cout;
using std::cerr;
using std::endl;

void InnerXmlPatcher::remove_oneshot_true()
{
    for (auto iter = parser_.get_nodes().begin(); iter != parser_.get_nodes().end(); ++iter) {
        if (iter->oneshot == true) {
            iter = parser_.get_nodes().erase(iter);
            --iter;
        }
    }    
}

// TODO: refactor when more than 2
void InnerXmlPatcher::remove_useless_components()
{  
    for (auto iter = parser_.get_nodes().begin(); iter != parser_.get_nodes().end(); ++iter) {
        if (iter->component == "qvm_ready" && (iter->filename.find("Recovery") != std::string::npos)) {
            iter = parser_.get_nodes().erase(iter);
            --iter;
        }
    }
}

void InnerXmlPatcher::fix_dependencies()
{
    for (auto& node : parser_.get_nodes()) {
        if (!node.oneshot)
            continue;
        
        for (auto& node2 : parser_.get_nodes()) {
            if (&node == &node2)
                continue;
            auto iter = std::find_if(node2.dependencies.begin(), node2.dependencies.end(),
                [&node](const prd::Dependency &dep){ return dep.component_ == node.component;});
            if (iter == node2.dependencies.end())
                continue;
            if (iter->type_ == prd::Dependency::Type::RUNNING) {
                printf("node.oneshot is TRUE, but node.type is RUNNING\n");
                continue;
            }
            iter->type_ = prd::Dependency::Type::TERMINATED;
        }
    }
}

void InnerXmlPatcher::remove_nonexist_dependencies()
{
    for (auto& node : parser_.get_nodes()) {
        for (auto iter = node.dependencies.begin(); iter != node.dependencies.end(); ++iter) {
            bool is_find = false;
            for (auto& node2 : parser_.get_nodes()) {
                if (&node == &node2)
                    continue;
                if (iter->component_ == node2.component) {
                    is_find = true;
                    break;
                }
            }
            if (!is_find) {
                iter = node.dependencies.erase(iter);
                --iter;
            }
        }
    }
}

/*** 
 * sample code: 
 * 
 * <component name="__SLM_DispCtrl_pathname_tmp_dtc_irq">
 *     <oneshot>true</oneshot>
 * </component>
 * 
 * <component name="dispctrl"> 
 *     <depend type="terminated">__SLM_DispCtrl_pathname_tmp_dtc_irq</depend>
 * </component>
 * 
 * <component name="dispirq">
 *     <depend type="running">dispctrl</depend>
 * </component>
 *
 * ******************************TO******************************
 * 
 * <component name="__SLM_DispCtrl_pathname_tmp_dtc_irq">
 *     <oneshot>true</oneshot>
 *     <depend type="runnning">dispctrl</depend>
 * </component>
 * 
 * <component name="dispctrl"> 
 *     
 * </component>
 * 
 * <component name="dispirq">
 *     <depend type="terminated">__SLM_DispCtrl_pathname_tmp_dtc_irq</depend>
 * </component>
***/
void InnerXmlPatcher::update_dependencies_manually()
{
    std::map<std::string, std::string> update_deps{
        {"dispctrl", "__SLM_DispCtrl_pathname_tmp_dtc_irq"},
        {"SerializerDiagnostics", "__SLM_SerializerDiagnostics_pathname_tmp_fusa_msg"},
        {"sm52inc-dispatcher", "__SLM_SM52IncDispatcher_pathname_tmp_sync_sm52inc-dispatcher"},
        {"qgptp", "__SLM_Qgptp_pathname_dev_qgptp"}};

    // for that existed in normal xml config but not existed in recovery xml
    // see details on [swupmgr] launched in recovery mode
    std::map<std::string, std::string> excludes{
        {"dispctrl", "swupmgr"}
    };

    for (auto iter = update_deps.begin(); iter != update_deps.end(); ++iter)
    {
        bool found = false;
        for (auto &node : parser_.get_nodes())
        {
            if (node.component == iter->second)
            {
                found = true;
                return;
            }
        }
        if(!found){
            iter = update_deps.erase(iter);
            --iter;
        }
    }
    
    // 1. remove dependency
    for (auto& node : parser_.get_nodes()) {
        auto iter = std::find_if(update_deps.begin(), update_deps.end(), [&node](auto& update_dep) { return node.component == update_dep.first; });
        if (iter == update_deps.end()) {
            continue;
        }

        for (auto iter2 = node.dependencies.begin(); iter2 != node.dependencies.end(); ++iter2) {
            if (iter2->component_ == iter->second && iter2->type_ == prd::Dependency::Type::TERMINATED) {
                // delete and break won't kill the for loop
                node.dependencies.erase(iter2);
                break;
            }
        }
    }

    // 2. update dependency 
    //     from process name to file
    //     from running to terminated
    for (auto& node : parser_.get_nodes()) {
        for (auto& dep : node.dependencies) {
            auto iter = std::find_if(update_deps.begin(), update_deps.end(),
                [&dep](auto& update_dep) { return dep.component_ == update_dep.first; });
            
            if (iter != update_deps.end()) {
                // confirm whether should be updated or not on [excludes]
                auto iter2 = std::find_if(excludes.begin(), excludes.end(), [&iter](auto& exclude) { return iter->first == exclude.first; });
                if (iter2->second == node.component)
                    continue;

                if (dep.type_ == prd::Dependency::Type::RUNNING) {
                    dep.component_ = iter->second;
                    dep.type_ = prd::Dependency::Type::TERMINATED;
                }
            }
        }
    }

    // 3. add dependency as opposed to step1 
    for (auto& node : parser_.get_nodes()) {
        auto iter = std::find_if(update_deps.begin(), update_deps.end(), [&node](auto& update_dep) { return node.component == update_dep.second; });
        if (iter != update_deps.end()) {
            prd::Dependency dep{iter->first, prd::Dependency::Type::RUNNING};
            node.dependencies.push_back(dep);
        }
    }     
}

void InnerXmlPatcher::fix_dev_mq_path_issue()
{
    // component name
    std::vector<std::string> launchedByOn{
        "soc_bootmode_sender"};

    for (auto& node : parser_.get_nodes()) {
        auto iter = std::find_if(launchedByOn.begin(), launchedByOn.end(), [&node](auto& com_name) { return node.component == com_name; });
        if (iter != launchedByOn.end()) {
            if (node.arguments.empty()) {
                node.arguments = node.command; 
            } else {
                node.arguments = node.command + " " + node.arguments;
            }
            node.command = "/bin/on";
        }
    }
}

void InnerXmlPatcher::add_dependencies_manually()
{
    prd::Dependencies dependencies{
        {"avbstack", prd::Dependency::Type::RUNNING},
        {"dispctrl", prd::Dependency::Type::RUNNING},
        {"log_storage", prd::Dependency::Type::RUNNING},
        {"dispctrl", prd::Dependency::Type::RUNNING},
        {"tinyui", prd::Dependency::Type::RUNNING},
        {"diag_server", prd::Dependency::Type::RUNNING},
        {"inc_server_ivi", prd::Dependency::Type::RUNNING},
        {"sm52inc-dispatcher", prd::Dependency::Type::RUNNING},
        {"inc_server_debug", prd::Dependency::Type::RUNNING}
    };

    for (auto& node : parser_.get_nodes()) {
        for (auto& dep : node.dependencies) {
            auto iter = std::find_if(dependencies.begin(), dependencies.end(),
                [&dep](auto& static_dep) { return dep.component_ == static_dep.component_; });
            if (iter != dependencies.end()) {
                if (dep.type_ != prd::Dependency::Type::NOT_INIT) {
                    cerr << "manually dependency is not based on NOT_INIT state, please check" << endl;
                } else {
                    dep.type_ = iter->type_;
                }
            }
        }
    }
}

void InnerXmlPatcher::add_oneshot_manually()
{
    std::vector<std::string> names{
        "pfctl"};

    for (auto& node : parser_.get_nodes()) {
        auto iter = std::find_if(names.begin(), names.end(), [&node](auto& name) { return name == node.component; });
        if (iter != names.end()) {
            node.oneshot = true;
        }
    }
}

void InnerXmlPatcher::fix_reset_level_value()
{
    std::set<std::string> not_keys;
    for (auto& node : parser_.get_nodes()) {
        if (node.oneshot == true) {
            node.reset_level = prd::ResetLevel::NO_RST;
        }
        for (auto& dep : node.dependencies) {
            if (dep.type_ == prd::Dependency::Type::TERMINATED)
                not_keys.insert(dep.component_);
        }
    }

    // if the dependent one is TERM type, then its reset level shouldn't be set
    for (auto& comp_name : not_keys) {
        auto iter = std::find_if(parser_.get_nodes().begin(), parser_.get_nodes().end(), 
            [&comp_name](auto& node) { return comp_name == node.component; });
        if (iter != parser_.get_nodes().end()) {
            iter->reset_level = prd::ResetLevel::NO_RST;
        }
    }
}

void InnerXmlPatcher::error_handle()
{
    abort(); // trigger compile error if xml is not in good format
}

bool InnerXmlPatcher::prefix_slm2prd(const std::string& old_filename, std::string& new_filename)
{
    constexpr const char FILE_SLM_PREFIX[] = "SLM";
    constexpr const int SUBPOS = sizeof(FILE_SLM_PREFIX) / sizeof(FILE_SLM_PREFIX[0]) - 1;

    if (old_filename.substr(0, SUBPOS) == FILE_SLM_PREFIX) {
        new_filename.append(FILE_PRD_PREFIX);
        new_filename.append(old_filename, SUBPOS);
    } else if (old_filename.substr(0, SUBPOS) == FILE_PRD_PREFIX) {
        new_filename.append(old_filename);
    } else {
        cerr << "SUBPOS: " << SUBPOS << endl;
        cerr << "sizeof(FILE_SLM_PREFIX): " << sizeof(FILE_SLM_PREFIX) << endl;
        cerr << "FILE_SLM_PREFIX[0]: " << FILE_SLM_PREFIX[0] << endl;
        cerr << "filename is not PREFIX as SLM: " << old_filename.substr(0, SUBPOS) << endl;
        error_handle();
        return false;
    }
    return true;
}

void InnerXmlPatcher::fix_filename_prefix_from_slm_to_prd()
{
    for (auto& node : parser_.get_nodes()) {
        std::string filename;
        bool succ = prefix_slm2prd(node.filename, filename);
        if (succ) {
            node.filename = filename;
        }
    }
}

void InnerXmlPatcher::fix_entity_name_prefix_from_slm_to_prd(Entities &entities)
{
    for (auto& entity : entities.index) {
        std::string filename;
        bool succ = prefix_slm2prd(entities.map[entity], filename);
        if (succ) {
            entities.map[entity] = filename;
        }
    }
}