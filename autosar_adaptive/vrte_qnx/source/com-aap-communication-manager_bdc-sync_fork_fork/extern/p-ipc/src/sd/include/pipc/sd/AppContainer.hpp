//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_APPCONTAINER_HPP
#define PIPC_SD_APPCONTAINER_HPP

#include "AppEntry.hpp"
#include "pipc/Config.hpp"

namespace pipc
{
namespace sd
{
/** @brief The container where all of the IApps will be stored. */
class AppContainer
{
public:
    /**
     * @brief Gets an existing entry or reserves a new entry.
     */
    AppEntry* get(rte::IApp* app, bool& exists)
    {
        exists              = false;
        AppEntry* emptySlot = nullptr;
        for (auto& entry : entries_)
        {
            if ((entry.state == AppEntry::EntryState::kFree) && (emptySlot == nullptr))
            {
                emptySlot = &entry;
            }
            if (entry.app == app)
            {
                exists = true;
                return &entry;
            }
        }

        if (emptySlot != nullptr)
        {
            emptySlot->app   = app;
            emptySlot->state = AppEntry::EntryState::kUsed;
        }
        return emptySlot;
    }

    /**
     * @brief Gets an existing entry or reserves a new entry.
     */
    AppEntry* get(rte::IApp* app)
    {
        static bool exists = false;
        return get(app, exists);
    }

    /**
     * @brief Free the entry ocupied by rte::IApp*.
     */
    void free(rte::IApp* app)
    {
        for (auto& entry : entries_)
        {
            if ((entry.app == app) && (entry.state == AppEntry::EntryState::kUsed))
            {
                entry.app   = nullptr;
                entry.state = AppEntry::EntryState::kFree;
                return;
            }
        }
    }

    /**
     * @brief Returns the first AppEntry* from the registry.
     */
    AppEntry* begin()
    {
        return &entries_[0U];
    }

    /**
     * @brief Returns a pointer past the last AppEntry* from the registry.
     */
    AppEntry* end()
    {
        return entries_.end();
    }

    /**
     * @brief Returns the AppEntry* with the specified index from the registry.
     */
    AppEntry* at(size_t idx)
    {
        return &entries_[idx];
    }

private:
    std::array<AppEntry, PIPC_DAEMON_MAX_SERVICE_COMPONENTS> entries_;
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_APPCONTAINER_HPP
