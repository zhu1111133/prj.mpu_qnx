//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "xaap/exm/psc/IProcessDataBaseClient.hpp"

#include <numeric>

#include "ara/core/map.h"

namespace xaap
{
namespace exm
{
namespace psc
{

namespace
{
// Those members below are explicitly shared across instances
// to make the mapping information also accessible within the IProcessStateClient

int16_t lastUsedId{-1};
ara::core::Map<ara::core::String, std::int16_t> asrPathToExmId;

int16_t getExmId(const ara::core::String& asrPath)
{
    if (asrPathToExmId.find(asrPath) == asrPathToExmId.end())
    {
        // We assign a new Id, this is the first time we encounter the ASR Path
        asrPathToExmId[asrPath] = ++lastUsedId;
    }
    return asrPathToExmId.at(asrPath);
}
}  // namespace

IProcessDataBaseClient::IProcessDataBaseClient() noexcept
{
}

ara::core::Result<void> IProcessDataBaseClient::Init() const noexcept
{
    return ara::core::Result<void>{};
}

ara::core::Vector<int16_t> IProcessDataBaseClient::GetFunctionGroupStateIdsByNames(
    const ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    ara::core::Vector<int16_t> mappedIds;
    mappedIds.reserve(f_listFgStateNames.size());

    std::transform(std::begin(f_listFgStateNames), std::end(f_listFgStateNames), std::back_inserter(mappedIds),
                   [](const auto& fgStateName) { return getExmId(fgStateName); });

    return mappedIds;
}

ara::core::Vector<int16_t> IProcessDataBaseClient::GetProcessIdsByNames(
    const ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    ara::core::Vector<int16_t> mappedIds;
    mappedIds.reserve(f_listProcessNames.size());

    std::transform(std::begin(f_listProcessNames), std::end(f_listProcessNames), std::back_inserter(mappedIds),
                   [](const auto& fgStateName) { return getExmId(fgStateName); });

    return mappedIds;
}

int16_t IProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    return getExmId(f_processPath);
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap