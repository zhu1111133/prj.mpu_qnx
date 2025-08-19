/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_QNX_SCOIDMAPPING_HPP
#define PIPC_PROC_REG_QNX_SCOIDMAPPING_HPP

#include "pipc/Config.hpp"
#include "pipc/ReturnCode.hpp"

#include <array>
#include <cstdint>
#include <unistd.h>

namespace pipc
{
namespace proc_reg
{
/**
 * @brief Helper class to map scoids to pids.
 *
 * This class is used to map the sender's scoid of pulses to a pid,
 * as pulses do not contain the pid information.
 */
class ScoidMappings
{
    /**
     * @brief Mapping from scoid to pid.
     */
    struct ScoidMapping
    {
        /** @brief The scoid. */
        int32_t scoid{-1};
        /** @brief the pid. */
        pid_t pid{-1};
    };

public:
    /**
     * @brief Add a scoid/pid mapping.
     *
     * @param scoid The scoid.
     * @param pid The pid.
     * @return kOk if the mapping was added, kExists if the pid already exists,
     * kOutOfMemory if there is no free free slot.
     */
    ReturnCode add(int32_t scoid, pid_t pid)
    {
        ScoidMapping* freeEntry = nullptr;
        for (auto& mapping : mappings_)
        {
            if (!freeEntry && (mapping.scoid == -1))
            {
                freeEntry = &mapping;
            }
            if (mapping.pid == pid)
            {
                return ReturnCode::kExists;
            }
        }

        if (!freeEntry)
        {
            return ReturnCode::kOutOfMemory;
        }

        freeEntry->scoid = scoid;
        freeEntry->pid   = pid;
        return ReturnCode::kOk;
    }

    /**
     * @brief Find a mapping with the given scoid.
     * 
     * @param scoid The scoid.
     * @return ScoidMapping* Pointer to entry if found, nullptr if not.
     */
    ScoidMapping* find(int scoid)
    {
        for (auto& mapping : mappings_)
        {
            if (mapping.scoid == scoid)
            {
                return &mapping;
            }
        }
        return nullptr;
    }

private:
    std::array<ScoidMapping, PIPC_MAX_NODES> mappings_;
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_QNX_SCOIDMAPPING_HPP
