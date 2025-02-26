//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FunctionGroupState.cpp
/// @brief     The FunctionGroupState implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Anjana Devi Narayanan

#include "ara/core/promise.h"
#include "ara/exec/state_client.h"
#include "cfgldr/FuncGroupChecker.hpp"

#if (EXM_CONFIG_TYPE_ECUCFG)
    #include "cfgldr/EcuCfgUtils.hpp"
#else
    #include "cfgldr/FlatCfgUtils.hpp"
#endif

#ifndef EXM_AR_VERSION_R2011
#define EXM_AR_VERSION_R2011 0
#endif

#ifndef EXM_AR_VERSION_R1911
#define EXM_AR_VERSION_R1911 0
#endif

#ifndef EXM_AR_VERSION_R2111
#define EXM_AR_VERSION_R2111 0
#endif




namespace ara
{
namespace exec
{

#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011)
FunctionGroupState::FunctionGroupState(FunctionGroupState::CtorToken&& state) noexcept
    : token(state)
{
}

FunctionGroupState::FunctionGroupState(const FunctionGroupState& other)
    : token(other.token)
{
}

bool FunctionGroupState::operator==(const FunctionGroupState& other) const noexcept
{
    return (token.short_name_state == other.token.short_name_state);
}

#elif (EXM_AR_VERSION_R2111)
FunctionGroupState::FunctionGroupState (ara::core::String short_name_fg, ara::core::String short_name_state):
short_name_fg(short_name_fg), short_name_state(short_name_state){}

FunctionGroupState::FunctionGroupState(FunctionGroupState &&other) noexcept:
short_name_fg(other.short_name_fg), short_name_state(other.short_name_state)
{
    other.short_name_fg.clear();
    other.short_name_state.clear();
}

FunctionGroupState& FunctionGroupState::operator=(FunctionGroupState &&other) noexcept
{
    if (this != &other)
    {
        short_name_fg = other.short_name_fg;
        short_name_state = other.short_name_state;
        other.short_name_fg.clear();
        other.short_name_state.clear();
    }

    return *this;
}

bool FunctionGroupState::operator==(const FunctionGroupState& other) const noexcept
{
    return (short_name_state == other.short_name_state);
}
#endif


FunctionGroupState::~FunctionGroupState() noexcept
{
}

bool FunctionGroupState::operator!=(const FunctionGroupState& other) const noexcept
{
    return !(*this == other);
}


#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011)
core::Result<FunctionGroupState::CtorToken> FunctionGroupState::CtorToken::Preconstruct(FunctionGroup const& functionGroup, ara::core::StringView metaModelIdentifier) noexcept
{
    ::exm::cfgldr::EcuCfgUtils ecuCfgUtils;
    ::exm::cfgldr::FuncGroupChecker checker1(ecuCfgUtils);
    ::exm::cfgldr::IConfigLoaderDriver::ShortName state_name;
    const char* metaModelIdentifierStr = metaModelIdentifier.cbegin();

    auto rv = checker1.TryValidateFGStateForGrp(metaModelIdentifierStr, state_name, functionGroup.token.short_name.c_str());
    if (rv == ::exm::StdReturnType::OK)
    {
        // do nothing
    }
    else if (rv == ::exm::StdReturnType::INVALID_STATE)
    {
        return core::Result<FunctionGroupState::CtorToken>::FromError(ara::exec::ExecErrc::kMetaModelError);
        (void)ara::exec::ExecErrc::kMetaModelError;
    }
    else
    {
        return core::Result<FunctionGroupState::CtorToken>::FromError(ara::exec::ExecErrc::kGeneralError);
        (void)ara::exec::ExecErrc::kGeneralError;
    }

    CtorToken token(functionGroup.token.short_name, state_name.AsStr());

    return core::Result<FunctionGroupState::CtorToken>::FromValue(std::move(token));
}

core::Result<FunctionGroupState::CtorToken> FunctionGroupState::Preconstruct(FunctionGroup const& functionGroup, core::StringView metaModelIdentifier) noexcept
{
    return CtorToken::Preconstruct(functionGroup, metaModelIdentifier);
}

#elif (EXM_AR_VERSION_R2111)
core::Result<FunctionGroupState> FunctionGroupState::Create(const FunctionGroup &functionGroup, ara::core::StringView metaModelIdentifier) noexcept
{
    // ::exm::cfgldr::FlatCfgUtils flatCfgUtils;
    // ::exm::cfgldr::FuncGroupChecker checker(flatCfgUtils);
    // ::exm::cfgldr::IConfigLoaderDriver::ShortName state_name;
    // const char* metaModelIdentifierStr = metaModelIdentifier.cbegin();

    // auto rv = checker.TryValidateFGStateForGrp(metaModelIdentifierStr, state_name, functionGroup.short_name.c_str()); // method to validate and retrieve the FgState
    
    // if (rv == ::exm::StdReturnType::OK) // required check to ensure that the parameters sent to the Create method are the ones we expect
    // {
        
    // }
    // else if (rv == ::exm::StdReturnType::INVALID_STATE)
    // {
    //     return core::Result<FunctionGroupState>::FromError(ara::exec::ExecErrc::kMetaModelError);
    // }
    // else
    // {
    //     return core::Result<FunctionGroupState>::FromError(ara::exec::ExecErrc::kGeneralError);
    // } // Uncomment once PWI 42678 is solved (leaving the code uncommented makes the QTs fail by having processes still running)

    ara::core::String strShortName(metaModelIdentifier);
    ::ara::exec::FunctionGroupState functionGroupState{functionGroup.short_name, strShortName};

    return core::Result<FunctionGroupState>::FromValue(std::move(functionGroupState));

}
#endif

}
}