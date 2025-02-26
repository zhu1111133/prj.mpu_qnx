//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_TED_COMMAND_INCLUDED
#define RB_TED_COMMAND_INCLUDED

#include <queue>
#include <memory>
#include <thread>
#include <atomic>
#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

/// @brief Command interface
class ICommand
{
public:
    /// @brief Execution of the command
    /// Needs to be implemented for each command specifically
    virtual void execute() = 0;

    /// @brief Gets the name of the command
    /// This is only for debugging/logging purposes
    /// @return Name of the command
    virtual const char* getName() const = 0;
};

/// @brief Central Queue of multiple commands
/// A queue comes with its own thread for executing the commands in the queue.
/// Execution works by retrieving one command after another and calling the cmd->execute() method.
/// The execution order is determined by the insertion order (FIFO).
/// A CommandQueue can be reused after all commands have been executed. No commands shall be added to the queue while it
/// is being executed.
class CommandQueue {
  public:
    /// @brief Default Constructor
    CommandQueue() = default;
    /// @brief Joins the execution thread upon destruction
    ~CommandQueue();

    /// @brief Push a new command into the queue
    /// @param[in] cmd Command 
    void push(std::unique_ptr<ICommand> cmd);

    /// @brief Executes all commands that have been pushed into the queue
    /// Execution is done on a separate thread, this call is non-blocking.
    void startExecution();

    /// @brief Check if commands are currently being executed
    /// @return True if commands are currently executed, else false
    bool isExecuting() const;

  private:
    /// @brief Join the execution thread if required
    void join();

    std::queue<std::unique_ptr<ICommand>> m_queue;
    std::unique_ptr<std::thread> m_thread;
    std::atomic<bool> m_isExecuting{false};
};

/// @brief Introdce a generic delay
class DelayCmd : public ICommand
{
public:
    /// @brief Constructor
    /// @param[in] delayInMs The delay in ms
    DelayCmd(std::uint16_t delayInMs);

    /// @brief Stall for the specified delay
    void execute() override;

    /// @copydoc ICommand::getName()
    const char* getName() const override;

 private:
    const std::uint16_t m_delayMs;
};

}  // namespace ted
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
