//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      IConfigGetter.hpp
/// @brief     Declaration/Definition of IConfigGetter
/// @author    Arnaud Riess
//=============================================================================
#ifndef ICONFIGGETTER_HPP_
#define ICONFIGGETTER_HPP_

#include "utils/StdReturnType.hpp"
#include "utils/Dependency.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/ProcessStaticAttributes.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"

namespace exm
{

/// @brief    Get configuration from ecucfg
class IConfigGetter
{
public:

    virtual ~IConfigGetter()
    {
    } // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IConfigGetter() = default;
    IConfigGetter(const IConfigGetter&) = delete;
    IConfigGetter(IConfigGetter&&) = delete;
    IConfigGetter& operator=(const IConfigGetter&) = delete;
    IConfigGetter& operator=(IConfigGetter&&) = delete;

    /// Get the Application Dependencies
    ///
    /// @param[in]    process_name            Process name
    /// @param[out]   dependencies Reference to Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppDependencies(const cfgldr::IConfigLoaderDriver::ShortName& process_name, cfgldr::DependenciesWithShortName& dependencies, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState) = 0;

    ///  Get the Application Resolvers
    ///
    /// @param[in]    process_name            Process name
    /// @param[out]   resolvers Reference to the Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppResolvers(const cfgldr::IConfigLoaderDriver::ShortName& process_name, cfgldr::ResolversWithShortName& resolvers, const cfgldr::IConfigLoaderDriver::ShortName& fggroup, const cfgldr::IConfigLoaderDriver::ShortName& fgstate) = 0;

    ///  Get the Application Info
    ///
    /// @param[in]    process_name            Process name
    /// @param[out]   appInfo                 Reference to an Application Information object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppInfo(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ApplicationInfo& appInfo, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState) = 0;

    /// @brief Get the Application instance attribute
    /// @param[in]    process_name            Process name
    /// @param[out]   attributes              Process attribute info
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetStaticAttr(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ProcessStaticAttributes& attributes, const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState) = 0;

};

}  // namespace exm

#endif 
