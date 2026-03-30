/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//  Name: Umme Kulsoom
//  Department: MS/EBS1-SWC
//=============================================================================
/// @file persistency_app.hpp
//-----------------------------------------------------------------------------
/// @brief Declaration of the PersistencyApp class and related free functions
//-----------------------------------------------------------------------------

#pragma once

#include <ara/core/string_view.h>

// ---------------------------------------------------------------------------
// Forward declarations of free functions called by PersistencyApp::Run()
// (defined in persistency.cpp and linked into the test binary)
// ---------------------------------------------------------------------------
int WriteToDatabase(const ara::core::String& database,
                    const ara::core::String& key,
                    const ara::core::String& value);

int UpdateSparePartNumber(const ara::core::String& database,
                          const ara::core::String& sparePartNumber);

void WriteToFile(ara::core::StringView shortName,
                 ara::core::StringView filename,
                 ara::core::StringView message,
                 ara::per::OpenMode mode);

bool ReadFromDatabase(ara::core::StringView database,
                      ara::core::StringView key);

// ---------------------------------------------------------------------------
// PersistencyApp — declarations only.
//
// Method bodies stay in persistency.cpp so the linker resolves calls there.
// This ensures code coverage is measured against persistency.cpp's code,
// not a duplicate inline copy in the test translation unit.
// ---------------------------------------------------------------------------
namespace Executable {

class PersistencyApp
{
public:
    explicit PersistencyApp(const ara::core::StringView& root_ctx);
    void Init() const;
    void Run();
};

}  // namespace Executable
