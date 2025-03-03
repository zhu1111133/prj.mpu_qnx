/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_METHODQUEUE_HPP
#define COM_BINDING_METHODQUEUE_HPP

#include "ara/com/e2e/types.h"
#include "com/Types.hpp"
#include "pipc/utils/Command.hpp"
#include "utils/ThreadPool.hpp"

namespace com
{
namespace binding
{
/**
 * \brief Method Queue class.
 *
 * This class is used in each Service Instance to handle requests (service method or field getter/setter calls) based on
 * the processing mode. The processing mode will be provided in the constructor of the MethodQueue
 */
class MethodQueue
{
public:
    using E2EErrorHandler
        = std::function<void(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)>;
    using Command = pipc::utils::Command<void*, void(void*)>;
    using Mode    = ara::com::MethodCallProcessingMode;

    /**
     * @brief Constructor for a new method queue object.
     *
     * @param mode The method call processing mode.
     */
    MethodQueue(Mode mode);

    /** @brief Copy operations are not allowed. */
    MethodQueue(const MethodQueue&) = delete;

    /** @brief Copy operations are not allowed. */
    MethodQueue& operator=(const MethodQueue&) = delete;

    /**
     * @brief Destructor.
     */
    ~MethodQueue();

    /**
     * @brief Start the method queue.
     *
     * @remark
     * This function is called once during initialization by
     * the generated code. Calling it twice is undefined behavior.
     */
    void start();

    /** @brief Stop the method queue. */
    void stop();

    /**
     * @brief Function to add a method call in the method queue
     *
     */
    void addMethodInvocation(Command cmd);

    /** @brief Return the mode the queue was instantiated with. */
    Mode getMethodMode()
    {
        return mode_;
    }

    /**
     * @brief Function used to execute the next method call from the method queue.
     *
     * @return true , if at least one pending method call (method queue not empty) , false otherwise
     */
    Future<bool> ProcessNextMethodCall();

    /**
     * @brief Function to register e2e error handler
     */
    void setE2EErrorHandler(const E2EErrorHandler& handler);

    /**
     * @brief Function to invoke e2e error handler
     */
    void invokeE2EErrorHandler(ara::com::e2e::E2EErrorCode errorCode,
                               ara::com::e2e::DataID dataID,
                               ara::com::e2e::MessageCounter messageCounter);

private:
    /**
     * @brief Internal function to process the next method call.
     *
     * @return true , if at least one pending method call (method queue not empty) , false otherwise
     */
    bool processNextMethodCall();

    /** @brief internal thread-pool used to get threads for executing methods callbacks. */
    utils::ThreadPool threadPool_;
    /** @brief Queue used to store the incoming method calls. */
    std::queue<Command> commandQueue_;
    /** @brief Mutex to protect access to the invocation queue. */
    std::mutex queueMutex_;
    /** @brief Error handler callback. */
    E2EErrorHandler e2eErrorHandler_;
    /** @brief The method call processing mode. */
    MethodCallProcessingMode mode_;
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_METHODQUEUE_HPP
