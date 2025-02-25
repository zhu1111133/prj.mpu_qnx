#include <ctime>

#include <chrono>
#include <thread>

#include "log/Log.hpp"

#include "lcm_client/LcmClient.hpp"
#include "ILcmStateReceiver.hpp"

class LcmClientImpl : public prd::lcm::ILcmStateReceiver
{
public:
    LcmClientImpl() = default;
    virtual void Shutdown() override {}

    virtual void Suspending() override {}
    virtual void Resuming() override {}
};

int main(int argc, char** argv)
{
    LcmClientImpl impl;
    prd::lcm::LcmClient client(&impl);
    client.start();
    time_t now = time(NULL);

    int i = 0;
    while (not client.connected() && i < 10) {
        printf("wait - %s\n", ctime(&now));
        ++i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (i == 10) {
        printf("lcm connected Failed\n");
        return -1;
    } else {
        printf("lcm connected Succ\n");
    }

    std::string name("vehicleservice");

    try {
        client.doSocReset(name);
    } catch(...) {

    }

    std::this_thread::sleep_for(std::chrono::seconds(10));

    now = time(NULL);
    printf("%s - UNREACHABLE - reset soc failed\n", ctime(&now));

    return 0;
}
