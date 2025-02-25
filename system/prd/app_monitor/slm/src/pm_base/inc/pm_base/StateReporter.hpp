#ifndef STATEREPORTER_HPP_INCLUDED
#define STATEREPORTER_HPP_INCLUDED

#include "apl/IProcess.hpp"
#include "utils/AppInstId.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{
namespace pm
{

class StateReporter
{
public:
    explicit StateReporter() = default;
    ~StateReporter() = default;

    StateReporter(const StateReporter& other) = delete;
    StateReporter& operator=(const StateReporter& other) = delete;
    StateReporter(StateReporter&&) = delete;
    StateReporter& operator=(StateReporter&&) = delete;
    
    void start(apl::IProcess &iproc);
    void join();
    void cancel();

    void report_state_running(AppInstId app_id);
    void report_state_terminating(AppInstId app_id);
    void report_state_terminated(AppInstId app_id, apl::IProcess::AppTermState term_state);

private: 
    apl::IProcess *iprocess_{nullptr};

};
}
}

#endif
