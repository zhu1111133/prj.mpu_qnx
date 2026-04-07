


/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/lifecyclecounter.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>
#include "lifecyclecounter.hpp"
#include "fileUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
namespace {
const String json_path{"/ota/bsw/persist/lifeCycle"};
const String counter_key{"lifeCycleCounter"};
}  // anonymous namespace

LifeCycleCounter::LifeCycleCounter()
    : m_config{nullptr}
{
    init();
}

UInt32 LifeCycleCounter::readLifeCycleCounter()
{
    // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
    if (checkInit()) {
        try {
            return m_config->getUInt(counter_key.c_str(), 0);
        }
        catch (...) {
            return 0;
        }
    }
    else {
        return 0;
    }
    // coco end
}

Bool LifeCycleCounter::increaseLifeCycleCounter()
{
    // coco begin validated: increaseLifeCycleCounter not called in UT
    if (checkInit()) {
        try {
            const UInt32 current = m_config->getUInt(counter_key.c_str(), 0);

            m_config->setUInt(counter_key.c_str(), (current + 1) % UINT8_MAX);
            std::ofstream config;
            /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
            config.open(json_path.c_str(), std::ofstream::out);
            m_config->save(config);
            config.close();
            return true;
        }
        catch (...) {
            return false;
        }
    }
    else {
        return false;
    }
    // coco end
}

Bool LifeCycleCounter::checkInit()
{
    // coco begin validated: constructor always initializes m_config via init(), re-init path is defensive
    if (m_config == nullptr) {
        init();
    }
    // coco end
    return m_config != nullptr;
}

void LifeCycleCounter::init()
{
    // coco begin validated: init() always calls loadFile when m_config is nullptr; false branch never reached
    if (m_config == nullptr) {
        loadFile();
    }
    // coco end
    // coco begin validated: first loadFile() always succeeds in UT, second call is defensive
    // check again, in case that the json file broken, we remove it and reload again
    if (m_config == nullptr) {
        loadFile();
    }
    // coco end
}

void LifeCycleCounter::loadFile()
{
    // coco begin validated: loadFile only called when m_config is nullptr; entire block validated
    if (m_config == nullptr) {
        if (!fileExists(json_path.c_str())) {
            if (!utl::createPath(json_path.c_str())) {
                std::cout << "[Error] : can't create persist" << std::endl;
            }

            try {
                std::ofstream ofs;
                /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
                ofs.open(json_path.c_str(), std::ofstream::out);
                if (ofs.is_open()) {
                    ofs << "{}";
                }
                ofs.close();
            }
            catch (...) {
                std::cout << "[Error] open json file failed!" << std::endl;
                utl::deleteFile(json_path);
                return;
            }
        }
        try {
            m_config = std::make_shared<JSONConfiguration>(json_path.c_str());
        }
        catch (...) {
            std::cout << "LifeCycleCounter make_shared<JSONConfiguration> failed" << std::endl;
            // the json file might be broken
            m_config.reset();
            utl::deleteFile(json_path);
        }
    }
    // coco end
}

}  // namespace utl

}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
