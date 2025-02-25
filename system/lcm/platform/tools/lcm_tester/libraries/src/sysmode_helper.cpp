#include <vector>
#include "sysmode_helper.hpp"
#include "global_config.hpp"

namespace stm{

using namespace ara::sm;

std::map<SysModeType, std::string> map_string2sysmode1
{
    {SysModeType::kSysModeNormal    ,"On"       },
    {SysModeType::kSysModeHOL       ,"HOL"      },
    {SysModeType::kSysModeHIL       ,"HIL"      },
    {SysModeType::kSysModeSWUpdate  ,"SWUpdate" },
    {SysModeType::kSysModeDV        ,"DV"       },
    {SysModeType::kSysModeCF        ,"CF"       },
    {SysModeType::kSysModeEOL       ,"EOL"      },
    {SysModeType::kSysModeRCM       ,"RCM"      },
    {SysModeType::kSysModeReserved  ,"Reserved" },
};

std::string& CSysModeHelper::SysMode2Str(const SysModeType f_sysmode)
{
    if (map_string2sysmode1.count(f_sysmode) != 0UL) {
        return map_string2sysmode1[f_sysmode];
    } else {
        return map_string2sysmode1[SysModeType::kSysModeReserved];
    }
}


std::ostream& operator<<(std::ostream& out, const std::vector<uint8_t>& payload)
{
    for (auto byte : payload) {
        out <<  static_cast<uint32_t>(byte) << " ";
    }
    return out;
}

std::ostream& operator<<(std::ostream& out,const SysModeType f_sysmode)
{
    out << CSysModeHelper::SysMode2Str(f_sysmode);
    return out;
}

bool operator==(SysModeType x, SysModeType y) 
{
    return (static_cast<std::underlying_type_t<SysModeType>>(x) == static_cast<std::underlying_type_t<SysModeType>>(y)); 
}

}  // namespace stm
