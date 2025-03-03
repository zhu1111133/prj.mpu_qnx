/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#ifndef MOCK_NEW_H
#define MOCK_NEW_H

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>
#include <vector>

typedef enum {
    VRTE_OFFLINE_LOG_STORAGE_DELIMITER,
    ECU_ID,
    NUM_LOG_SINKS,
    VRTE_OVERWRITE_STRATEGY,
    DLS_PATH,
    DLS_CONTEXT_ID,
    DLS_CONTEXT_DESCRIPTION,
    DLS_APPLICATION_ID,
    DLS_APPLICATION_DESCRIPTION
} AllocateMemoryForCfgElement;

const std::vector<std::string> memory_failure_messages = {
    "Failed to load vrte_offline_log_storage_delimiter config value",
    "Failed to load ecu_id config value",
    "Could not allocate memory by new for DaemonSinks",
    "Failed to load vrte_overwrite_strategy config value. Skip loading current DaemonSink",
    "Failed to load dls_path config value",
    "Failed to load context id config value",
    "Failed to load context description config value",
    "Failed to load application id config value",
    "Failed to load application description config value"};

class MockNew {
    public:
     virtual ~MockNew() = default;
     MOCK_METHOD0(mockNew, void*());
};

static bool is_new_works = true;
static MockNew* mockNewPtr = nullptr;

void *operator new[](std::size_t n, const std::nothrow_t&) noexcept {
    mockNewPtr->mockNew();
    return (is_new_works) ? std::malloc(n) : nullptr;
}

#endif /* MOCK_NEW_H */
