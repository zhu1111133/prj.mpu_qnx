
#include "SMClient.h"

#include "ara/nm/networkstate_proxy.h"

#include <ara/log/logger.h>
#include <gtest/gtest.h>

extern int g_rx_killswitch;

StateMgmtClient::StateMgmtClient(void)
{
    const std::string MQ_APP_NAME = "/SMClient";
    ara::Runtime::GetInstance(MQ_APP_NAME);
    instanceId = "1";
    l_proxy.insert(std::make_pair("1", nullptr));
    l_proxy.insert(std::make_pair("2", nullptr));
    l_proxy.insert(std::make_pair("3", nullptr));
}

StateMgmtClient::StateMgmtClient(std::string inInstanceId)
{
    const std::string MQ_APP_NAME = "/SMClient";
    ara::Runtime::GetInstance(MQ_APP_NAME);
    instanceId = inInstanceId;
    l_proxy.insert(std::make_pair("1", nullptr));
}

StateMgmtClient::StateMgmtClient(std::vector<std::string> instanceIdList)
{
    const std::string MQ_APP_NAME = "/SMClient";
    ara::Runtime::GetInstance(MQ_APP_NAME);
    for (const auto& id : instanceIdList)
    {
        if (id == *(instanceIdList.begin()))
        {
            instanceId = id;
        }
        l_proxy.insert(std::make_pair(id, nullptr));
    }
}

StateMgmtClient::~StateMgmtClient()
{
    unSubscribe();
}

void StateMgmtClient::unSubscribe(char* id /* = nullptr*/)
{
    if (id != nullptr)
    {
        std::string insId = std::string(id);
        auto find_proxy   = l_proxy.find(insId);
        if (find_proxy == l_proxy.end())
        {
            std::cout << "error of instance Id " << insId << std::endl;
            return;
        }
        if (find_proxy->second)
        {
            find_proxy->second->NetworkCurrentState.Unsubscribe();
            find_proxy->second->NetworkRequestedState.Unsubscribe();
        }
    }
    else
    {
        for (auto& proxy : l_proxy)
        {
            if (proxy.second)
            {
                proxy.second->NetworkCurrentState.Unsubscribe();
                proxy.second->NetworkRequestedState.Unsubscribe();
                delete proxy.second;
                proxy.second = nullptr;
            }
        }
    }
}

ara::nm::proxy::NetworkStateProxy* StateMgmtClient::subscribe(char* id /* = nullptr*/)
{
    std::string insId;
    if (id == nullptr)
    {
        insId = instanceId;
    }
    else
    {
        insId = std::string(id);
    }
    ara::com::InstanceIdentifier myIdentifier(insId);
    auto find_proxy = l_proxy.find(insId);
    if (find_proxy == l_proxy.end())
    {
        std::cout << "error of instance Id " << insId << std::endl;
        return nullptr;
    }
    uint32_t nodataCnt = 0;
    while (0 == g_rx_killswitch && !find_proxy->second)
    {
        while (0 == g_rx_killswitch && !find_proxy->second)
        {
            auto l_handleList = ara::nm::proxy::NetworkStateProxy::FindService(
                ara::com::InstanceIdentifier("implicit:any"));
            //            std::cout << "nr of services " << l_handleList.size() << std::endl;
            //            if (0 != l_handleList.size())
            //            {
            //                for (const auto& serviceInstance : l_handleList)
            std::cout << "handlelist HasValue(): " << l_handleList.HasValue() << std::endl;
            if (l_handleList.HasValue() != false)
            {
                for (const auto& serviceInstance : l_handleList.Value())
                {
                    std::cout << "Found Instance " << serviceInstance.GetInstanceId().ToString() << std::endl;

                    if (serviceInstance.GetInstanceId() == myIdentifier)
                    {
                        if (nullptr == find_proxy->second)
                        {
                            find_proxy->second = new ara::nm::proxy::NetworkStateProxy(serviceInstance);
                            find_proxy->second->NetworkCurrentState.Subscribe(std::stoi(insId));
                            find_proxy->second->NetworkRequestedState.Subscribe(std::stoi(insId));

                            // ignore initial event
                            for (uint32_t noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
                            {
                                auto requested_result = find_proxy->second->NetworkCurrentState.GetNewSamples(
                                    [&](ara::com::SamplePtr<NetworkStateType const>) {});
                                if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
                                {
                                    break;
                                }
                                std::this_thread::sleep_for(std::chrono::milliseconds(100u));
                            }

                            for (uint32_t noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
                            {
                                auto requested_result = find_proxy->second->NetworkRequestedState.GetNewSamples(
                                    [&](ara::com::SamplePtr<NetworkStateType const>) {});
                                if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
                                {
                                    break;
                                }
                                std::this_thread::sleep_for(std::chrono::milliseconds(100u));
                            }

                            return find_proxy->second;
                        }
                    }
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                if ((++nodataCnt) >= 10)
                {
                    std::cout << "not found handle(10s):" << insId << std::endl;
                    return nullptr;
                }
            }
        }
    }
    return nullptr;
}

void StateMgmtClient::GetNewSamplesCurrentState(SmClientGetNewSamples getNew, char* id, bool bCap /* = false*/)
{
    std::string insId;
    if (id == nullptr)
    {
        insId = instanceId;
    }
    else
    {
        insId = std::string(id);
    }
    auto find_proxy = l_proxy.find(insId);
    if (find_proxy == l_proxy.end())
    {
        std::cout << "error of instance Id " << insId << std::endl;
        return;
    }
    if (bCap != false)
    {
        testing::internal::CaptureStdout();
    }
    auto current_result = find_proxy->second->NetworkCurrentState.GetNewSamples(getNew, 1);
}

void StateMgmtClient::GetNewSamplesRequestedState(SmClientGetNewSamples getNew, char* id, bool bCap /* = false*/)
{
    std::string insId;
    if (id == nullptr)
    {
        insId = instanceId;
    }
    else
    {
        insId = std::string(id);
    }
    auto find_proxy = l_proxy.find(insId);
    if (find_proxy == l_proxy.end())
    {
        std::cout << "error of instance Id " << insId << std::endl;
        return;
    }

    if (bCap != false)
    {
        testing::internal::CaptureStdout();
    }
    auto requested_result = find_proxy->second->NetworkRequestedState.GetNewSamples(getNew, 1);
}

NetworkStateType StateMgmtClient::getState(char* id /* = nullptr*/)
{
    std::string insId;
    if (id == nullptr)
    {
        insId = instanceId;
    }
    else
    {
        insId = std::string(id);
    }
    auto find_proxy = l_proxy.find(insId);
    if (find_proxy == l_proxy.end())
    {
        std::cout << "error of instance Id " << insId << std::endl;
        return NetworkStateType::kNoCom;
    }
    try
    {
        std::cout << id << ":Calling Getter CurrentState." << std::endl;

        auto lfg_future = find_proxy->second->NetworkCurrentState.Get();

        if (lfg_future.wait_for(std::chrono::milliseconds(2000)) == ara::core::future_status::kReady)
        {
            if (!lfg_future.is_ready())
            {
                std::cout << id << ":lfg_future is not ready" << std::endl;
            }

            auto lg_output = lfg_future.get();

            std::cout << id << ":Get CurrentState: " << static_cast<int>(lg_output) << std::endl;

            return lg_output;
        }
        else
        {
            std::cout << id << ":No response from Field Publisher -> Getter " << std::endl;
            return NetworkStateType::kNoCom;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    return NetworkStateType::kNoCom;
}

void StateMgmtClient::requestState(const NetworkStateType value, char* id /* = nullptr*/)
{
    std::string insId;
    if (id == nullptr)
    {
        insId = instanceId;
    }
    else
    {
        insId = std::string(id);
    }
    auto find_proxy = l_proxy.find(insId);
    if (find_proxy == l_proxy.end())
    {
        std::cout << id << ":error of instance Id " << insId << std::endl;
        return;
    }
    try
    {
        std::cout << id << ":Calling Setter RequestedState." << std::endl;

        auto lfs_future = find_proxy->second->NetworkRequestedState.Set({value});

        if (lfs_future.wait_for(std::chrono::milliseconds(2000)) == ara::core::future_status::kReady)
        {
            if (!lfs_future.is_ready())
            {
                std::cout << id << ":lfs_future is not ready" << std::endl;
            }

            auto ls_output = lfs_future.get();

            std::cout << id << ":Set RequestedState: " << static_cast<int>(ls_output) << std::endl;
        }
        else
        {
            std::cout << id << ":No response from Field Publisher -> Setter" << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}

NetworkStateType StateMgmtClient::getRequestedState(char* id /* = nullptr*/)
{
    std::string insId;
    if (id == nullptr)
    {
        insId = instanceId;
    }
    else
    {
        insId = std::string(id);
    }
    auto find_proxy = l_proxy.find(insId);
    if (find_proxy == l_proxy.end())
    {
        std::cout << id << ":error of instance Id " << insId << std::endl;
        EXPECT_EQ(0, 1);
        return NetworkStateType::kNoCom;
    }
    try
    {
        std::cout << id << ":Calling getter RequestedState." << std::endl;

        auto lfg_future = find_proxy->second->NetworkRequestedState.Get();

        if (lfg_future.wait_for(std::chrono::milliseconds(2000)) == ara::core::future_status::kReady)
        {
            if (!lfg_future.is_ready())
            {
                std::cout << id << ":lfg_future is not ready" << std::endl;
            }

            auto lg_output = lfg_future.get();

            std::cout << id << ":Get RequestedState: " << static_cast<int>(lg_output) << std::endl;

            return lg_output;
        }
        else
        {
            std::cout << id << ":No response from Field Publisher -> Getter" << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    return NetworkStateType::kNoCom;
}
