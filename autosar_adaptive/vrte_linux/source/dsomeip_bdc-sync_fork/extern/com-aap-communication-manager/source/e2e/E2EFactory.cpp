#include "e2e/E2EFactory.hpp"

#include "Profile04_Checker.hpp"
#include "Profile04_Protector.hpp"
#include "Profile04m_Checker.hpp"
#include "Profile04m_Protector.hpp"
#include "Profile05_Checker.hpp"
#include "Profile05_Protector.hpp"
#include "Profile06_Checker.hpp"
#include "Profile06_Protector.hpp"
#include "Profile07_Checker.hpp"
#include "Profile07_Protector.hpp"
#include "Profile11_Checker.hpp"
#include "Profile11_Protector.hpp"
#include "ProfileDisabled_Checker.hpp"
#include "ProfileDisabled_Protector.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
IE2EProtector* getE2EProtector(const ProfileConfig& cde)
{
    IE2EProtector* retValue = nullptr;

    utils::Logger::GetInstance().LogDebug() << "GetE2EProtector: ProfileId: " << static_cast<uint32_t>(cde.type);

    switch (cde.type)
    {
    case ProfileType::PROFILE_04:
    {
        const ProfileConfig_04& p4 = static_cast<const ProfileConfig_04&>(cde);
        if (profile04::isConfigValid(p4))
        {
            retValue = new profile04::Protector(p4);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "GetE2EProtector: Profile 4 config NOK!";
        }
    }
    break;
    case ProfileType::PROFILE_05:
    {
        const ProfileConfig_05& p5 = static_cast<const ProfileConfig_05&>(cde);
        if (profile05::isConfigValid(p5))
        {
            retValue = new profile05::Protector(p5);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "GetE2EProtector: Profile 5 config NOK!";
        }
    }
    break;
    case ProfileType::PROFILE_06:
    {
        const ProfileConfig_06& p6 = static_cast<const ProfileConfig_06&>(cde);
        if (profile06::isConfigValid(p6))
        {
            retValue = new profile06::Protector(p6);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "GetE2EProtector: Profile 6 config NOK!";
        }
    }
    break;
    case ProfileType::PROFILE_07:
    {
        const ProfileConfig_07& p7 = static_cast<const ProfileConfig_07&>(cde);
        if (profile07::isConfigValid(p7))
        {
            retValue = new profile07::Protector(p7);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "GetE2EProtector: Profile 7 config NOK!";
        }
    }
    break;
    case ProfileType::PROFILE_11:
    {
        const ProfileConfig_11& p11 = static_cast<const ProfileConfig_11&>(cde);
        if (profile11::isConfigValid(p11))
        {
            retValue = new profile11::Protector(p11);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "GetE2EProtector: Profile 11 config NOK!";
        }
    }
    break;
    case ProfileType::PROFILE_04M:
    {
        const ProfileConfig_04m& p4m = static_cast<const ProfileConfig_04m&>(cde);
        if (profile04m::isConfigValid(p4m))
        {
            retValue = new profile04m::Protector(p4m);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "GetE2EProtector: Profile 4m config NOK!";
        }
    }
    break;
    case ProfileType::PROFILE_DISABLED:
        retValue = new profile_disabled::Protector();
        break;
    default:
        utils::Logger::GetInstance().LogError()
            << "GetE2EProtector: Unsupported profile (" << static_cast<uint32_t>(cde.type) << ")!";
        break;
    }

    if (retValue == nullptr)
    {
        retValue = new profile_disabled::Protector();
    }

    return retValue;
}

IE2EChecker* getE2EChecker(const ProfileConfig& cde)
{
    IE2EChecker* retValue = nullptr;

    utils::Logger::GetInstance().LogDebug() << "GetE2EChecker: ProfileId: " << static_cast<uint32_t>(cde.type);

    if ((cde.type == ProfileType::PROFILE_DISABLED) || (StateMachine::isConfigValid(cde.smConfig)))
    {
        switch (cde.type)
        {
        case ProfileType::PROFILE_04:
        {
            const ProfileConfig_04& p4 = static_cast<const ProfileConfig_04&>(cde);
            if (profile04::isConfigValid(p4))
            {
                retValue = new profile04::Checker(p4);
            }
            else
            {
                utils::Logger::GetInstance().LogError() << "GetE2EChecker: Profile 4 config NOK!";
            }
        }
        break;
        case ProfileType::PROFILE_05:
        {
            const ProfileConfig_05& p5 = static_cast<const ProfileConfig_05&>(cde);
            if (profile05::isConfigValid(p5))
            {
                retValue = new profile05::Checker(p5);
            }
            else
            {
                utils::Logger::GetInstance().LogError() << "GetE2EChecker: Profile 5 config NOK!";
            }
        }
        break;
        case ProfileType::PROFILE_06:
        {
            const ProfileConfig_06& p6 = static_cast<const ProfileConfig_06&>(cde);
            if (profile06::isConfigValid(p6))
            {
                retValue = new profile06::Checker(p6);
            }
            else
            {
                utils::Logger::GetInstance().LogError() << "GetE2EChecker: Profile 6 config NOK!";
            }
        }
        break;
        case ProfileType::PROFILE_07:
        {
            const ProfileConfig_07& p7 = static_cast<const ProfileConfig_07&>(cde);
            if (profile07::isConfigValid(p7))
            {
                retValue = new profile07::Checker(p7);
            }
            else
            {
                utils::Logger::GetInstance().LogError() << "GetE2EChecker: Profile 7 config NOK!";
            }
        }
        break;
        case ProfileType::PROFILE_11:
        {
            const ProfileConfig_11& p11 = static_cast<const ProfileConfig_11&>(cde);
            if (profile11::isConfigValid(p11))
            {
                retValue = new profile11::Checker(p11);
            }
            else
            {
                utils::Logger::GetInstance().LogError() << "GetE2EChecker: Profile 11 config NOK!";
            }
        }
        break;
        case ProfileType::PROFILE_04M:
        {
            const ProfileConfig_04m& p4m = static_cast<const ProfileConfig_04m&>(cde);
            if (profile04m::isConfigValid(p4m))
            {
                retValue = new profile04m::Checker(p4m);
            }
            else
            {
                utils::Logger::GetInstance().LogError() << "GetE2EChecker: Profile 4m config NOK!";
            }
        }
        break;
        case ProfileType::PROFILE_DISABLED:
            retValue = new profile_disabled::Checker();
            break;
        default:
            utils::Logger::GetInstance().LogError()
                << "GetE2EChecker: Unsupported profile (" << static_cast<uint32_t>(cde.type) << ")!";
            break;
        }
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "GetE2EChecker: State Machine config NOK!";
    }

    if (retValue == nullptr)
    {
        retValue = new profile_disabled::Checker();
    }

    return retValue;
}

} // namespace e2e
} // namespace com
