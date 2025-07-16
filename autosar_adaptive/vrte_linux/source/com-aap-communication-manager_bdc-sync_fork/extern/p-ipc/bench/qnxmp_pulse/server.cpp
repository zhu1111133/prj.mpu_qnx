#include "common.hpp"
#include "qnx/NodeRcvrQnx.hpp"

NodeRcvrQnx server{QNX_CHANNEL_NAME};

/** @brief Reduce a cnt variable everytime we receive a message. */
void worker()
{
    _pulse pulse;

    do
    {
        server.receivePulse(pulse);
        // std::cout << "Received pulse: " << (int)pulse.value.sival_int <<
        // std::endl;
        //  Simulate some workload
        nop(N_WORK_NOPS);
        statusExchange->cnt--;
    } while (pulse.value.sival_int == 42);
}

int main(int, char**)
{
    // Set up the server and statusExchange, then wait for the client
    server.create();
    statusExchange.create();
    Barrier.wait();

    // "Run" the server until we are requested to quit
    worker();
    server.close();
}