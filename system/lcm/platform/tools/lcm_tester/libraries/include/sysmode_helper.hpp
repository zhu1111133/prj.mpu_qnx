#ifndef BOSCH_VRTE_STM_SYSMODE_HELPER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SYSMODE_HELPER_HPP_INCLUDED

#include "ara/sm/impl_type_sysmodetype.h"
#include "ara/sm/impl_type_vmstatetype.h"

#include <string>
#include <map>
#include <iostream>
#include <vector>

namespace stm{

using namespace ara::sm;

class CSysModeHelper
{
public:
    static std::string& SysMode2Str(const SysModeType f_sysmode);
};

std::ostream& operator<<(std::ostream& out,const SysModeType f_sysmode);

bool operator==(SysModeType x, SysModeType y);

std::ostream& operator<<(std::ostream& out, const std::vector<std::uint8_t>& payload);

const std::map<ara::sm::VMStateType, std::string> g_nv_vm_state_2_str
{
    {ara::sm::VMStateType::NVDVMS_INIT              ,"NVDVMS_INIT"              },
    {ara::sm::VMStateType::NVDVMS_INIT_DONE         ,"NVDVMS_INIT_DONE"         },
    {ara::sm::VMStateType::NVDVMS_OPERATIONAL_START ,"NVDVMS_OPERATIONAL_START" },
    {ara::sm::VMStateType::NVDVMS_OPERATIONAL       ,"NVDVMS_OPERATIONAL"       },
    {ara::sm::VMStateType::NVDVMS_SUSPEND_START     ,"NVDVMS_SUSPEND_START"     },
    {ara::sm::VMStateType::NVDVMS_SUSPEND           ,"NVDVMS_SUSPEND"           },
    {ara::sm::VMStateType::NVDVMS_RESUME_START      ,"NVDVMS_RESUME_START"      },
    {ara::sm::VMStateType::NVDVMS_RESUME            ,"NVDVMS_RESUME"            },
    {ara::sm::VMStateType::NVDVMS_RESUME_DONE       ,"NVDVMS_RESUME_DONE"       },
    {ara::sm::VMStateType::NVDVMS_DEINIT_PREPARE    ,"NVDVMS_DEINIT_PREPARE"    },
    {ara::sm::VMStateType::NVDVMS_DEINIT_START      ,"NVDVMS_DEINIT_START"      },
    {ara::sm::VMStateType::NVDVMS_DEINIT            ,"NVDVMS_DEINIT"            },
    {ara::sm::VMStateType::NVDVMS_DEINIT_REBOOT     ,"NVDVMS_DEINIT_REBOOT"     },
};

}  // namespace stm


#endif  // BOSCH_VRTE_STM_SYSMODE_TYPE_HPP_INCLUDED
