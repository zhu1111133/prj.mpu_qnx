//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FuncGroupChecker.cpp
/// @brief     Definition of FuncGroupChecker
/// @copyright Robert Bosch GmbH  2018
/// @author    Anjana Devi Narayanan

#include "cfgldr/FuncGroupChecker.hpp"
#include "utils/Array.hpp"
#include "utils/String.hpp"

namespace exm
{
namespace cfgldr
{

FuncGroupChecker::FuncGroupChecker(cfgldr::IConfigLoaderDriver& cfgDrv_)
    : cfgDrv(cfgDrv_)
{
}

FuncGroupChecker::~FuncGroupChecker() {}

StdReturnType FuncGroupChecker::TryExtractNameFromPath(const char* fg_path, IConfigLoaderDriver::ShortName& short_name)
{
    ::exm::utils::String<utils::MAX_LENGTH_OF_PATH> fg_pathString;
    TRY(fg_pathString.TrySetNonEmptyStr(fg_path));

    // Use pathSepString as an array reference to enable indexing without MISRA warnings
    const char* reverseStr = fg_pathString.TryFindReverse('/');
    
    if (nullptr == reverseStr)
    {
        TRY(short_name.TrySetNonEmptyStr(fg_path));
    }
    else
    {
        // pathSepString points to a string that starts with '/',
        // so the short name starts at the next character.
        auto& pathSepString = exm::utils::PtrToArrayRef(reverseStr); // '/' being the path separator
        const char* nameString = &pathSepString[1];
        TRY(short_name.TrySetNonEmptyStr(nameString));
    }

    return StdReturnType::OK;
}

StdReturnType FuncGroupChecker::TrySearchInShortNames(IConfigLoaderDriver::ShortName& short_name, IConfigLoaderDriver::ShortNames& short_names)
{
    for (auto iter : short_names)
    {
        if (iter.Eq(short_name.AsStr()))
        {
            return StdReturnType::OK;
        }
    }

    return StdReturnType::INVALID_STATE;
}

StdReturnType FuncGroupChecker::TryExtractFgNameIfExists(const char* fg_path, IConfigLoaderDriver::ShortName& short_name)
{
    TRY(TryExtractNameFromPath(fg_path, short_name)); //PRQA S 4127 #No further check required for arguments with TRY statement

    IConfigLoaderDriver::ShortNames short_names;
    TRY(cfgDrv.getModeGroupShortnames(short_names));

    TRY(TrySearchInShortNames(short_name, short_names)); //PRQA S 4127 #No further check required for arguments with TRY statement
    
    return StdReturnType::OK;
}

StdReturnType FuncGroupChecker::TryValidateFGStateForGrp(const char* metaModelIdStr, IConfigLoaderDriver::ShortName& state_name, const char* fgName)
{
    TRY(TryExtractNameFromPath(metaModelIdStr, state_name)); //PRQA S 4127 #No further check required for arguments with TRY statement

    IConfigLoaderDriver::ShortNames short_names;
    TRY(cfgDrv.getModeGroupShortnames(short_names));

    ::exm::utils::String<::exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME> fg_name;

    ::exm::utils::String<utils::MAX_LENGTH_OF_PATH> fgName_String; // The fg_name may contain a '/' in front, so we shall get rid of it
    TRY(fgName_String.TrySetNonEmptyStr(fgName));

    // Use pathSepString as an array reference to enable indexing without MISRA warnings
    const char* reverseStr = fgName_String.TryFindReverse('/');
    
    if (nullptr == reverseStr)
    {
        TRY(fg_name.TrySetNonEmptyStr(fgName_String));
    }
    else
    {
        // pathSepString points to a string that starts with '/',
        // so the short name starts at the next character.
        auto& pathSepString = exm::utils::PtrToArrayRef(reverseStr); // '/' being the path separator
        const char* nameString = &pathSepString[1];
        TRY(fg_name.TrySetNonEmptyStr(nameString));
    }

    IConfigLoaderDriver::ShortNames funcGroupStateShortNames;
    TRY(cfgDrv.getModeDeclarationsOfModeGroup(fg_name, funcGroupStateShortNames));

    TRY(TrySearchInShortNames(state_name, funcGroupStateShortNames)); //PRQA S 4127 #No further check required for arguments with TRY statement
    
    return StdReturnType::OK;
}
} // namespace cfgldr
} // namespace exm
