//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_CONTEXTCONTAINER_HPP
#define PIPC_DAEMON_CONTEXTCONTAINER_HPP

#include "ProcSocketEntry.hpp"
#include "SdEntry.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief Code returned by the Context Container.
 */
enum class ContextReturnCode
{
    kOk,
    kAlreadyPresent,
    kContainerFull
};

/**
 * @brief Structure that holds context information.
 */
struct ContexEntry
{
    /** @brief The Socket Entry used by the procs. */
    ProcSocketEntry* procSocketEntry{nullptr};
    /** @brief The SD Entry. */
    SdEntry* sdEntry{nullptr};
    /** @brief The User Entry. */
    SdUserEntry* sdUserEntry{nullptr};
    /** @brief Free flag. */
    bool isFree{true};
};

/**
 * @brief Container that holds contexts.
 */
template<size_t Capacity>
class ContextContainer
{
public:
    /**
     * @brief Function to add a context.
     *
     * @return ContextReturnCode::kOk if the context was saved.
     */
    ContextReturnCode add(ProcSocketEntry* procSocketEntry, SdEntry* sdEntry, SdUserEntry* sdUserEntry)
    {
        ContexEntry* context = nullptr;
        for (auto& entry : entries_)
        {
            if (entry.isFree && context == nullptr)
            {
                context = &entry;
            }
            else if (!entry.isFree && entry.procSocketEntry == procSocketEntry && entry.sdEntry == sdEntry
                     && entry.sdUserEntry == sdUserEntry)
            {
                return ContextReturnCode::kAlreadyPresent;
            }
        }

        if (context == nullptr)
        {
            return ContextReturnCode::kContainerFull;
        }

        context->procSocketEntry = procSocketEntry;
        context->sdEntry         = sdEntry;
        context->sdUserEntry     = sdUserEntry;
        context->isFree          = false;
        return ContextReturnCode::kOk;
    }

    /** @brief Iterator support for range-based loops. */
    ContexEntry* begin()
    {
        return &entries_[0UL];
    }

    /** @brief Iterator support for range-based loops. */
    const ContexEntry* begin() const
    {
        return &entries_[0UL];
    }

    /** @brief Iterator support for range-based loops. */
    ContexEntry* end()
    {
        return entries_.end();
    }

    /** @brief Iterator support for range-based loops. */
    const ContexEntry* end() const
    {
        return entries_.end();
    }

private:
    /** @brief Entries. */
    std::array<ContexEntry, Capacity> entries_{};
};
} // namespace daemon
} // namespace pipc

#endif
