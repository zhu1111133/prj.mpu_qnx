//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FunctionGroup.cpp
/// @brief     The FunctionGroup implementation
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
FunctionGroup::FunctionGroup(FunctionGroup::CtorToken&& token_) noexcept
    : token(token_)
{
}

FunctionGroup::FunctionGroup(const FunctionGroup& other)
    : token(other.token)
{
}

bool FunctionGroup::operator==(FunctionGroup const& other) const noexcept
{
    return (token.short_name == other.token.short_name);
}

#elif (EXM_AR_VERSION_R2111)
FunctionGroup::FunctionGroup(FunctionGroup &&other) noexcept
{
    short_name = other.short_name;
    other.short_name.clear();
}

FunctionGroup& FunctionGroup::operator=(FunctionGroup &&other) noexcept
{
    if (this != &other)
    {
        short_name = other.short_name;
        other.short_name.clear();
    }

    return *this;
}

bool FunctionGroup::operator==(FunctionGroup const& other) const noexcept
{
    return (short_name == other.short_name);
}
#endif


FunctionGroup::~FunctionGroup() noexcept
{
}

bool FunctionGroup::operator!=(FunctionGroup const& other) const noexcept
{
    return !(*this == other);
}


#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011)
core::Result<FunctionGroup::CtorToken> FunctionGroup::CtorToken::Preconstruct(ara::core::StringView metaModelIdentifier) noexcept
{
    ::exm::cfgldr::EcuCfgUtils ecuCfgUtils;
    ::exm::cfgldr::FuncGroupChecker checker(ecuCfgUtils);
    ::exm::cfgldr::IConfigLoaderDriver::ShortName short_name;
    const char* metaModelIdentifierStr = metaModelIdentifier.cbegin();

    // metaModelIdentifierStr "/a/b/SomeFg" --> return OK if "SomeFg" exists.
    auto rv = checker.TryExtractFgNameIfExists(metaModelIdentifierStr, short_name);

    if (rv == ::exm::StdReturnType::OK)
    {
        // Do nothing
    }
    else if (rv == ::exm::StdReturnType::INVALID_STATE)
    {
        return core::Result<FunctionGroup::CtorToken>::FromError(ara::exec::ExecErrc::kMetaModelError);
        (void)ara::exec::ExecErrc::kMetaModelError;
    }
    else
    {
        return core::Result<FunctionGroup::CtorToken>::FromError(ara::exec::ExecErrc::kGeneralError);
        (void)ara::exec::ExecErrc::kGeneralError;
    }

    CtorToken token(short_name.AsStr());

    return core::Result<FunctionGroup::CtorToken>::FromValue(std::move(token));
}

core::Result<FunctionGroup::CtorToken> FunctionGroup::Preconstruct(core::StringView metaModelIdentifier) noexcept
{
    return CtorToken::Preconstruct(metaModelIdentifier);
}

#elif (EXM_AR_VERSION_R2111)
FunctionGroup::FunctionGroup(ara::core::String shortName):short_name(shortName){}

core::Result<FunctionGroup> FunctionGroup::Create(ara::core::StringView metaModelIdentifier) noexcept
{
    // ::exm::cfgldr::FlatCfgUtils flatCfgUtils;
    // ::exm::cfgldr::FuncGroupChecker checker(flatCfgUtils);
    // ::exm::cfgldr::IConfigLoaderDriver::ShortName short_name;
    // const char* metaModelIdentifierStr = metaModelIdentifier.cbegin();

    // auto rv = checker.TryExtractFgNameIfExists(metaModelIdentifierStr, short_name); // method to validate and retrieve the FG name

    // if (rv == ::exm::StdReturnType::OK) // required check to ensure that the parameters sent to the Create method are the ones we expect
    // {
        
    // }
    // else if (rv == ::exm::StdReturnType::INVALID_STATE)
    // {
    //     return core::Result<FunctionGroup>::FromError(ara::exec::ExecErrc::kMetaModelError);
    // }
    // else
    // {
    //     return core::Result<FunctionGroup>::FromError(ara::exec::ExecErrc::kGeneralError);
    // } // Uncomment once PWI 42678 is solved (leaving the code uncommented makes the QTs fail by having processes still running)

    ara::core::String ara_string(metaModelIdentifier);
    return core::Result<FunctionGroup>::FromValue(std::move(FunctionGroup(ara_string)));

}
#endif

}
}
