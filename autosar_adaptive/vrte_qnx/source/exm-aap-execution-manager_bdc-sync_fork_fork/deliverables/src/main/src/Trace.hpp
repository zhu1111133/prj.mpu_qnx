#ifndef TRACE_HPP_INCLUDED
#define TRACE_HPP_INCLUDED

namespace exm
{
namespace trc
{
/// @brief Logs different events to be analysed by QNX Momentics IDE for Time measurements
class Trace
{
public:
#ifdef __QNX__
    /// @brief Logs the creation point of the instance in time
    Trace() noexcept;
#endif

#ifdef __QNX__
    /// @brief Logs when the program enters the main function
    static void mainEntrance();
#endif

#ifdef __QNX__
    /// @brief Logs when the Execution Manager is up and running
    static void emStarted();
#endif
};
} // namespace trc
} // namespace exm
#endif