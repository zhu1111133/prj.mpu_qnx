//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ImmediateNmMessageSender.h>
#include <LogManager.h>
#include <chrono>

namespace nm
{
CImmediateNmMessageSender::CImmediateNmMessageSender(double f_nmImmediateNmCycleTime,
                                                     uint32_t f_nmImmediateNmTransmissions,
                                                     CNmMessage& f_nmMessage)
    : m_nmImmediateNmCycleTime(f_nmImmediateNmCycleTime),
      m_nmImmediateNmTransmissions(f_nmImmediateNmTransmissions),
      m_nmMessage(f_nmMessage),
      m_isRunning(false),
      m_isRequested(false),
      m_isExecuting(false),
      m_isCanceled(false),
      m_waitThread(),
      m_requestMutex(),
      m_requestConditionVar()
{
}

CImmediateNmMessageSender::~CImmediateNmMessageSender()
{
}

void CImmediateNmMessageSender::startWaitingThread()
{
    if (m_nmImmediateNmTransmissions == 0U)
    {
        return;
    }

    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "startWaiting";
    std::unique_lock<std::mutex> lk(m_requestMutex);
    if (m_isRunning)
    {
        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "already started";
        return;
    }

    m_isRunning  = true;
    m_waitThread = std::thread([this]() { this->waitingThread(); });
}

void CImmediateNmMessageSender::stopWaitingThread()
{
    if (m_nmImmediateNmTransmissions == 0U)
    {
        return;
    }

    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "stopWaiting";
    {
        std::unique_lock<std::mutex> lk(m_requestMutex);
        // Cancel a currently running transmission before executing a stop request.
        m_isCanceled = true;

        if (!m_isRunning)
        {
            nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "already stopped";
            return;
        }
        m_isRunning = false;
        m_requestConditionVar.notify_one();
    }
    if (m_waitThread.joinable())
    {
        m_waitThread.join();
    }

    m_isRequested = false;
    m_isExecuting = false;
    m_isCanceled  = false;
}

void CImmediateNmMessageSender::executeSendingMessage()
{
    if (m_nmImmediateNmTransmissions == 0U)
    {
        return;
    }

    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "executeRequest";
    std::unique_lock<std::mutex> lk(m_requestMutex);
    // Cancel a currently running transmission before executing a send request.
    m_isCanceled = true;

    m_isRequested = true;
    m_requestConditionVar.notify_one();
}

void CImmediateNmMessageSender::abortSendingMessage()
{
    if (m_nmImmediateNmTransmissions == 0U)
    {
        return;
    }

    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "abortSendingMessage";
    std::unique_lock<std::mutex> lk(m_requestMutex);
    m_isCanceled = true;
}

bool CImmediateNmMessageSender::isSending()
{
    if (m_nmImmediateNmTransmissions == 0U)
    {
        return false;
    }

    std::unique_lock<std::mutex> lk(m_requestMutex);
    bool isSending = (m_isRequested || m_isExecuting);
    return isSending;
}

uint32_t CImmediateNmMessageSender::getSendCounts() const
{
    return m_nmImmediateNmTransmissions;
}

void CImmediateNmMessageSender::waitingThread()
{
    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "begin waiting thread.";
    while (true)
    {
        std::unique_lock<std::mutex> lk(m_requestMutex);
        m_requestConditionVar.wait(lk, [&]() -> bool { return (m_isRequested || !m_isRunning); });
        m_isExecuting = true;
        m_isCanceled  = false;
        m_isRequested = false;

        if (!m_isRunning)
        {
            break;
        }

        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "start sending immediate NM messages.";
        // Unlock mutex to allow flag (m_isRunning / m_isRequested / m_isCanceled) updates during send processing.
        lk.unlock();
        for (uint32_t count = 0U; count < m_nmImmediateNmTransmissions; ++count)
        {
            if (m_isCanceled)
            {
                nm::s_logManager.getLogger()->LogDebug()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "aborted sending NM message due to cancellation.";
                break;
            }
            if (m_nmImmediateNmCycleTime > 0.0)
            {
                if (m_nmImmediateNmCycleTime > NM_IMMEDIATE_TIME_THRESHHOLD)
                {
                    if (!cancellableSleep(m_nmImmediateNmCycleTime))
                    {
                        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                                 << "aborted sending NM message due to cancellation.";
                        break;
                    }
                }
                else
                {
                    std::this_thread::sleep_for(std::chrono::duration<double>(m_nmImmediateNmCycleTime));

                    if (m_isCanceled)
                    {
                        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                                 << "aborted sending NM message due to cancellation.";
                        break;
                    }
                }
            }
            sendNmMessage();
        }
        lk.lock();
        m_isExecuting = false;
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "finish sending immediate NM messages.";
    }
    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "finish waiting thead.";
}

void CImmediateNmMessageSender::sendNmMessage() const
{
    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "sendNmMessage";
    m_nmMessage.requestSendNmMessage();
}

bool CImmediateNmMessageSender::cancellableSleep(double f_sleepTime) const
{
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "cancellableSleep : sleepTime=" << f_sleepTime;

    auto sleepEndTime = std::chrono::system_clock::now() + std::chrono::duration<double>(f_sleepTime);
    bool isSucceeded  = false;
    while (!m_isCanceled)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(NM_IMMEDIATE_SLEEP_BASETIME));

        if (std::chrono::system_clock::now() >= sleepEndTime)
        {
            isSucceeded = true;
            break;
        }
    }

    return isSucceeded;
}

} // namespace nm
