//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      MfeHelper.hpp
/// @brief     MFE Helper Class for testing purposes
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MFEHELPER_HPP_INCLUDED
#define _MFEHELPER_HPP_INCLUDED

#include "apl/IAppInstPropertiesAccessor.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Dependency.hpp"

#include <stdint.h>
#include <stdio.h>
#include <vector>

namespace exm
{
namespace testing
{
class AppContainer
{
public:
    AppContainer(AppInstId id) : appid(id), enterTimeout(0), exitTimeout(0), isReporting(true), isOneShot(false) {}

    AppContainer(AppInstId id, bool isReporting_, bool isOneShot_)
            : appid(id), enterTimeout(0), exitTimeout(0), isReporting(isReporting_), isOneShot(isOneShot_)
    {
    }

    const AppInstId appid;
    const uint32_t enterTimeout;
    const uint32_t exitTimeout;
    const bool isReporting;
    const bool isOneShot;

    std::vector<utils::Dependency<AppInstId>> Dependencies;
    std::vector<utils::Dependency<AppInstId>> Resolvers;

    void DependsOn(AppContainer& dependent_app, utils::DependencyType type)
    {
        utils::Dependency<AppInstId> dependency(dependent_app.appid, type);
        Dependencies.push_back(dependency);

        utils::Dependency<AppInstId> resolver(appid, type);
        dependent_app.Resolvers.push_back(resolver);
    }
};

/*! \brief Helper class to hold static data related to all application
 */
class MfeHelper
{
public:
    MfeHelper() {}

    ~MfeHelper() {}

    void addApp(AppContainer* app)
    {
        apps.push_back(app);
    }

    StdReturnType GetAppInfo(const AppInstId appId, utils::ApplicationInfo& appInfo)
    {
        for (auto app : apps)
        {
            if (app->appid == appId)
            {
                appInfo.isReporting = app->isReporting;
                appInfo.isOneShot = app->isOneShot;
                return StdReturnType::OK;
            }
        }

        return StdReturnType::GENERAL_ERROR;
    }

    StdReturnType GetAppDependencies(const AppInstId appId, DependenciesWithAppId& dependencies)
    {
        for (auto app : apps)
        {
            if (app->appid == appId)
            {
                if (app->Dependencies.size() > dependencies.capacity())
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                for (auto dependency : app->Dependencies)
                {
                    (void)(dependencies.try_push_back(dependency));
                }

                return StdReturnType::OK;
            }
        }

        return StdReturnType::GENERAL_ERROR;
    }

    StdReturnType GetAppResolvers(const AppInstId appId, ResolversWithAppId& resolvers)
    {
        for (auto app : apps)
        {
            if (app->appid == appId)
            {
                if (app->Resolvers.size() > resolvers.capacity())
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                for (auto resolver : app->Resolvers)
                {
                    (void)resolvers.try_push_back(resolver);
                }

                return StdReturnType::OK;
            }
        }

        return StdReturnType::GENERAL_ERROR;
    }

private:
    std::vector<AppContainer*> apps;
};

} // namespace testing
} // namespace exm

#endif
