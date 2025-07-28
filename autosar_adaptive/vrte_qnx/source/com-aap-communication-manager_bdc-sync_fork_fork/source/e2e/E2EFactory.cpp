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
// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EProtector> getE2EProtector(const ProfileConfig& cde)
{
    std::unique_ptr<IE2EProtector> retValue{};

    utils::Logger::GetInstance().LogDebug() << "GetE2EProtector: ProfileId: " << static_cast<uint32_t>(cde.type);

    switch (cde.type)
    {
    case ProfileType::PROFILE_04:
    {
        retValue = profile04::createE2EProtector(cde);
    }
    break;
    case ProfileType::PROFILE_05:
    {
        retValue = profile05::createE2EProtector(cde);
    }
    break;
    case ProfileType::PROFILE_06:
    {
        retValue = profile06::createE2EProtector(cde);
    }
    break;
    case ProfileType::PROFILE_07:
    {
        retValue = profile07::createE2EProtector(cde);
    }
    break;
    case ProfileType::PROFILE_11:
    {
        retValue = profile11::createE2EProtector(cde);
    }
    break;
    case ProfileType::PROFILE_04M:
    {
        retValue = profile04m::createE2EProtector(cde);
    }
    break;
    case ProfileType::PROFILE_DISABLED:
        retValue = std::make_unique<profile_disabled::Protector>();
        break;
    default:
        utils::Logger::GetInstance().LogError()
            << "GetE2EProtector: Unsupported profile (" << static_cast<uint32_t>(cde.type) << ")!";
        break;
    }

    if (retValue == nullptr)
    {
        retValue = std::make_unique<profile_disabled::Protector>();
    }

    return retValue;
}

// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EChecker> getE2EChecker(const ProfileConfig& cde)
{
    std::unique_ptr<IE2EChecker> retValue{};

    utils::Logger::GetInstance().LogDebug() << "GetE2EChecker: ProfileId: " << static_cast<uint32_t>(cde.type);

    if ((cde.type == ProfileType::PROFILE_DISABLED) || (StateMachine::isConfigValid(cde.smConfig)))
    {
        switch (cde.type)
        {
        case ProfileType::PROFILE_04:
        {
            retValue = profile04::createE2EChecker(cde);
        }
        break;
        case ProfileType::PROFILE_05:
        {
            retValue = profile05::createE2EChecker(cde);
        }
        break;
        case ProfileType::PROFILE_06:
        {
            retValue = profile06::createE2EChecker(cde);
        }
        break;
        case ProfileType::PROFILE_07:
        {
            retValue = profile07::createE2EChecker(cde);
        }
        break;
        case ProfileType::PROFILE_11:
        {
            retValue = profile11::createE2EChecker(cde);
        }
        break;
        case ProfileType::PROFILE_04M:
        {
            retValue = profile04m::createE2EChecker(cde);
        }
        break;
        case ProfileType::PROFILE_DISABLED:
            retValue = std::make_unique<profile_disabled::Checker>();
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
        retValue = std::make_unique<profile_disabled::Checker>();
    }

    return retValue;
}

} // namespace e2e
} // namespace com
