#include <iostream>

#include <algorithm>

#include "node.h"
#include "SLMXmlPatcher.h"

using std::cout;
using std::cerr;
using std::endl;

void SLMXmlPatcher::patch_command()
{
    for (auto& node : parser_.get_nodes()) {
        auto& command = node.command;
        // full path, no need to further handle
        if (command[0] == '/')
            continue;
        auto iter = std::find_if(command_path_maps.begin(), command_path_maps.end(), [&command](auto& pair){return pair.first == command;});
        if (iter == command_path_maps.end())
            continue;
        command = iter->second;
    }
}

// eg.
// <command>/bin/touch</command>
// <args>/tmp/slm_early_ready</args>
// <waitfor wait="pathname" polltime="10:10000">/tmp/slm_early_ready</waitfor>
//
// tranlate to if: 
//  1. /bin/touch
//  2. args'content == waitfor'content
//  3. waitfor wait == pathname
// 
// <command>/bin/touch</command>
// <args>/tmp/slm_early_ready</args>
// <waitfor wait="exits" polltime="10:10000"></waitfor>
void SLMXmlPatcher::patch_touch_cmd_with_waitfor()
{
    for (auto& node : parser_.get_nodes()) {
        auto& command = node.command;
        if (command != BIN_TOUCH)
            continue;

        for (auto& waitfor : node.waitfors) {
            if (waitfor.type == WaitType::PATHNAME && waitfor.value == node.arguments) {
                waitfor.type = WaitType::EXITS;
                waitfor.value.clear();
            }
        }  
    }  
}

void SLMXmlPatcher::patch_waitfor_pathname_is_none()
{
    for (auto& node : parser_.get_nodes()) {
        for (auto iter = node.waitfors.begin(); iter != node.waitfors.end(); ++iter) {
            if (iter->type == WaitType::PATHNAME && iter->value.empty()) {
                iter = node.waitfors.erase(iter);
                --iter;
            }
        }  
    }  
}

void SLMXmlPatcher::patch_command_is_none_without_waitfor()
{
    for (auto iter = parser_.get_nodes().begin(); iter != parser_.get_nodes().end(); ++iter) {
        if (iter->command == reinterpret_cast<const char*>(NO_OP) && iter->waitfors.empty()) {
            iter = parser_.get_nodes().erase(iter);
            --iter;
        }
    }  
}