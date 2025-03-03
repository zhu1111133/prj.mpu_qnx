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

#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_proxy.h"

#include <cstdlib>  // EXIT_FAILURE

static constexpr char c_AppName[]       = "/ara-ecureqapp";
static constexpr char c_aralogContext[] = "ECUR";

// @todo: There is no reason this example app is using a file watcher. It could be started with the
//        Reset reason as argument and then terminate immediately.

int main()
{
    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    using proxy_t = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy;
    LOG_INFO()
        << "ConnectSync<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy>()";
    auto     proxy      = ConnectSync_WithRetries<proxy_t>(ara::com::InstanceIdentifier("Any"));
    uint32_t request_id = 1U;

    CFileWatcher fwEcuReset("ecureset");
    fwEcuReset.start([&](const std::string& f_content) {
        using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;

        static const std::string instanceIdString{
            "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_ecureset/PP_EcuResetRequest"};
        const ara::core::Vector<uint8_t>            instanceId{instanceIdString.begin(), instanceIdString.end()};
        static const std::map<std::string, uint8_t> s_command2id = {
            {"Hard", 1U}, {"Key", 2U}, {"Soft", 3U}, {"Custom", 4U}};

        auto it = s_command2id.find(f_content);
        if (it != s_command2id.end())
        {
            auto future =
                proxy->process(instanceId, request_id, UdsServiceRequestType::EcuResetRequest, {it->second}, {});
            if (future.valid())
            {
                future.wait();
                auto result = future.GetResult();
                if (result.HasValue())
                {
                    auto        info = result.Value().response_data;
                    auto        code = result.Value().response_code;
                    std::string infoStr(info.begin(), info.end());
                    LOG_INFO() << "ServiceHandlerProxy::process() finished: (data: " << quote(infoStr)
                               << ", code: " << static_cast<uint32_t>(code) << ")";
                }
                else
                {
                    auto error = result.Error().Value();
                    LOG_ERROR() << "ServiceHandlerProxy::process() failed: " << error;
                }
            }
            else
            {
                LOG_ERROR() << "Invalid future response";
            }
        }
        else if (f_content == "Execute")
        {
            // ignore returned future object.
            static_cast<void>(
                proxy->process(instanceId, request_id, UdsServiceRequestType::ExecuteReset, {it->second}, {}));
            LOG_INFO() << "ServiceHandlerProxy::process() finished";
        }
        else
        {
            LOG_ERROR() << "Reset type or command not supported: " << quote(f_content);
        }
    });

    LOG_INFO() << c_aralogContext << ": startup complete";

    app.waitForSigterm();

    return app.deinit();
}
