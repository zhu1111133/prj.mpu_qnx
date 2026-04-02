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
/// @file persistency.hpp
//-----------------------------------------------------------------------------
/// @brief Declaration of the PersistencyApp class
//-----------------------------------------------------------------------------

#ifndef PERSISTENCY_HPP
#define PERSISTENCY_HPP

#include <ara/core/string_view.h>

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

#endif  // PERSISTENCY_HPP
