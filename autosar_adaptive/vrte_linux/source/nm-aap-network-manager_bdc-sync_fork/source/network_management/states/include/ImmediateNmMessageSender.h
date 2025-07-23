//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMMEDIATENMMESSAGESENDER_H_INCLUDED
#define IMMEDIATENMMESSAGESENDER_H_INCLUDED

#include <NmMessage.h>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>

// sleep time used for cancellableSleep
#define NM_IMMEDIATE_SLEEP_BASETIME 10 // milli sec
// threshold for determining whether to use a std::this_thread::sleep_for or cancellableSleep
#define NM_IMMEDIATE_TIME_THRESHHOLD 0.01 // sec

namespace nm
{
/// @brief: Class to send immediate NM message.
class CImmediateNmMessageSender final
{
public:
    CImmediateNmMessageSender(double f_nmImmediateNmCycleTime,
                              uint32_t f_nmImmediateNmTransmissions,
                              CNmMessage& f_nmMessage);
    ~CImmediateNmMessageSender();
    CImmediateNmMessageSender(const CImmediateNmMessageSender&)            = delete;
    CImmediateNmMessageSender(CImmediateNmMessageSender&&)                 = delete;
    CImmediateNmMessageSender& operator=(const CImmediateNmMessageSender&) = delete;
    CImmediateNmMessageSender& operator=(CImmediateNmMessageSender&&)      = delete;

    /// Start a thread to receive sending request for NM message.
    /// startWaitingThread() and stopWaitingThread() must execute in the same thread.
    void startWaitingThread();

    /// Stop a thread to receive sending request for NM message.
    /// startWaitingThread() and stopWaitingThread() must execute in the same thread.
    void stopWaitingThread();

    /// Execute sending immediate NM messages.
    void executeSendingMessage();

    /// Abort sending NM messages.
    void abortSendingMessage();

    /// Checking whether a NM message is being sent.
    bool isSending();

    /// Get the number of immediate NM message transmissions.
    uint32_t getSendCounts() const;

private:
    /// Wait for requests to send a NM message.
    /// Send a NM message when a request is received.
    void waitingThread();

    /// Send a NM message
    void sendNmMessage() const;

    /// Sleep until time specified arguments
    /// Sleep aborts if m_isCanceled is set to true (that is abortSendingMessage() is called)
    /// @param f_sleepTime sleep time value
    /// @return true: success to sleep, false: fail to sleep (sleep is aborted)
    bool cancellableSleep(double f_sleepTime) const;

private:
    double m_nmImmediateNmCycleTime;
    uint32_t m_nmImmediateNmTransmissions;
    CNmMessage& m_nmMessage;

    bool m_isRunning;
    bool m_isRequested;
    bool m_isExecuting;
    std::atomic<bool> m_isCanceled;

    std::thread m_waitThread;
    std::mutex m_requestMutex;
    std::condition_variable m_requestConditionVar;
};
} // namespace nm

#endif
