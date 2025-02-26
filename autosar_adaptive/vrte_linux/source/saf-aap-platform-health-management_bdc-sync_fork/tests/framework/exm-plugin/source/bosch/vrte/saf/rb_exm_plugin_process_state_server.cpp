//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

ProcessStateServer::ProcessStateServer() : m_memory(StateServerShmemPath, kShmemSize)
{
    if (!m_memory.create())
    {
        throw std::runtime_error("Failed to create shared memory at " + std::string(StateServerShmemPath));
    }
    m_shmemStartPtr = static_cast<ifappl::RingBufferInfo*>(m_memory.getPointer());
    ringBufferHelper = std::make_unique<ifappl::RingBufferHelper>(*m_shmemStartPtr);
    ringBufferHelper->setSize(kProcessBufferSize);
}

ProcessStateServer::~ProcessStateServer()
{
    (void)m_memory.destroy();
}

void ProcessStateServer::addPosixProcess(const PosixProcessShmem& process)
{
    // We also add posix process in case of overflow
    // since we specifically trigger the overflow from the test.
    // The overflow is only recognized in phm if there are unread processes in shared memory.

    // if (!ringBufferHelper->getOverflowIndication())
    // {
    PosixProcessShmem* ringBufferElement_p;
    uint16_t writeIndex{ringBufferHelper->getWriteIndex()};

    ringBufferElement_p = reinterpret_cast<PosixProcessShmem*>(m_shmemStartPtr + 1U);
    ringBufferElement_p += writeIndex;

    *ringBufferElement_p = process;

    ringBufferHelper->incrementWriteIndex();
    // }
}

void ProcessStateServer::setQueueOverflowStatus()
{
    ringBufferHelper->setOverflowIndication();
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch