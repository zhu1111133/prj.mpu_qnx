//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ExecutionClientExtMock.cpp
/// @brief
/// @copyright Robert Bosch GmbH  2020
/// @author    Szymon Ender (ens3hi)
//=============================================================================

#include "ExecutionClientExtMock.hpp"

namespace bosch {
namespace vrte {
namespace exm {

// (ens3hi): Reducing compilation time by compiling the 'tors only once,
// and not each time, for each test where the mocks are included.
ExecutionClientExtMock::~ExecutionClientExtMock() {
}
ExecutionClientExtMock::ExecutionClientExtMock() {
}

}  // namespace exm
}  // namespace vrte
}  // namespace bosch
