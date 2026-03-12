/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#pragma once

#include <ara/core/instance_specifier.h>
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>

#include <atomic>
#include <cstdint>
#include <cstdlib>

// /** \name WriteToDatabase
//   *
//   * \param[in] database     shortName path of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface
//   * \param[in] key          Key to write
//   * \param[in] value        Value to write
//   *
//   * \return Application exit status
//   */
int WriteToDatabase(const ara::core::String &database,
                    const ara::core::String &key,
                    const ara::core::String &value);

int UpdateSparePartNumber(const ara::core::String &database,
                          const ara::core::String &sparePartNumber);

void WriteToFile(const ara::core::StringView shortName,
                 const ara::core::StringView filename,
                 const ara::core::StringView message,
                 const ara::per::OpenMode mode);

bool ReadFromDatabase(const ara::core::StringView database,
                      ara::core::StringView key);

namespace Executable
{
    extern const ara::core::StringView COMPONENT_CONTEXT;
    extern volatile std::atomic<bool> stopMain;

    class PersistencyApp
    {
    public:
        explicit PersistencyApp(const ara::core::StringView &root_ctx);
        void Init() const;
        void Run();
    };

    void signalHandler(std::int32_t signal);

} // namespace Executable
