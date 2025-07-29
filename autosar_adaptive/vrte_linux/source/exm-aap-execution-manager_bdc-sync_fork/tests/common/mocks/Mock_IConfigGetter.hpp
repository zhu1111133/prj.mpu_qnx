//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     Interface Mock: REP <-> Any other component
 *  \copyright Robert Bosch GmbH  2018
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef MOCK_ICONFIGGETTER_HPP
#define MOCK_ICONFIGGETTER_HPP

#include "mfe/IConfigGetter.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_IConfigGetter : public exm::IConfigGetter
{
public:

MOCK_METHOD3(GetAppDependencies, 
    StdReturnType(const cfgldr::IConfigLoaderDriver::ShortName& process_name, cfgldr::DependenciesWithShortName& dependencies, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));

MOCK_METHOD3(GetAppResolvers, StdReturnType(const cfgldr::IConfigLoaderDriver::ShortName& process_name, cfgldr::ResolversWithShortName& resolvers, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));

MOCK_METHOD3(GetAppInfo, StdReturnType(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ApplicationInfo& appInfo, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));

MOCK_METHOD3(GetStaticAttr, StdReturnType(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ProcessStaticAttributes& attributes, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));
};

}
}

#endif