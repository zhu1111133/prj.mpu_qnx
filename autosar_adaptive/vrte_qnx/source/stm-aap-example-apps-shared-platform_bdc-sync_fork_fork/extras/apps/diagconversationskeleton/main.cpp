//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "stringutils.hpp"

#include "ara/diag/internal/diagnosticconversation_skeleton.h"
#include "ara/diag/internal/impl_type_activitystatustype.h"

#include <cstdlib>  // EXIT_FAILURE
#include <map>

static constexpr char c_AppName[]       = "/ara-diagapp";
static constexpr char c_aralogContext[] = "DIAC";

const std::string c_serviceInstanceIdentifier{"1"};

int main(int argc, const char** argv)
{
    if (argc < 2)
    {
        std::cout << "Usage : " << argv[0] << " <ActivityStatus> [Active, Inactive, Invalid]\n";
        return EXIT_FAILURE;
    }

    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    using skeleton_t = ara::diag::internal::skeleton::DiagnosticConversationSkeleton;

    // The instance identifiers used by rb_stm are currently defined in
    // stm-aap-state-manager-project-shared-platform/include/bosch/vrte/stm/eh/aracominstanceidentifier.hpp
    ara::com::InstanceIdentifier instance(FNV1A32(c_serviceInstanceIdentifier));
    std::unique_ptr<skeleton_t>  skeleton{
        new (std::nothrow) skeleton_t(instance, ara::com::MethodCallProcessingMode::kEventSingleThread)};

    if (!skeleton)
    {
        LOG_FATAL() << "out of memory";
        return EXIT_FAILURE;
    }

    // Fill service with dummy values.
    // Only ActivityStatus currently has a valid element. All other are undefined.
    ara::diag::internal::ActivityStatusType status;
    status.ActivityStatus = ara::diag::internal::ActivityStatusEnumType::kInactive;
    skeleton->ActivityStatus.Update(status);
    skeleton->ConversationIdentifier.Update({});
    skeleton->DiagnosticSession.Update({});
    skeleton->DiagnosticSecurityLevel.Update({});

    skeleton->OfferService();

    static const std::map<std::string, ara::diag::internal::ActivityStatusEnumType> s_name2status = {
        {"Active", ara::diag::internal::ActivityStatusEnumType::kActive},
        {"Inactive", ara::diag::internal::ActivityStatusEnumType::kInactive},
        {"Invalid", static_cast<ara::diag::internal::ActivityStatusEnumType>(0x02)}};

    std::string activityStatus = argv[1];
    auto        it             = s_name2status.find(activityStatus);
    if (it != s_name2status.end())
    {
        LOG_INFO() << "Update ActivityStatus to " << quote(activityStatus);
        status.ActivityStatus = it->second;
    }
    else
    {
        LOG_ERROR() << "Status " << quote(activityStatus) << " does not map to an ID.";
    }

    LOG_INFO() << c_aralogContext << ": startup complete";

    app.execUntilSigterm([&skeleton, &status]() { skeleton->ActivityStatus.Update(status); }, std::chrono::seconds(2));

    skeleton->StopOfferService();

    return app.deinit();
}
