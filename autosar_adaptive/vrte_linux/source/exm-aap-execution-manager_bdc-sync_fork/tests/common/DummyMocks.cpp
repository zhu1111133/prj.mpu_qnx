//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      DummyMocks.cpp
/// @brief     Dummy Mocks for checking successful definition of public mocks
/// @author    Christian Granzin
//=============================================================================



// COMMON MOCKS
#include "mocks/Mock_IExecutionClientExt.hpp"

namespace exm {
namespace testing {

bosch::vrte::exm::Mock_IExecutionClientExt Dummy_Mock_IExecutionClientExt; // HINT: Wrong namespace, but changing this now would make other builds fail again

} // namespace testing
} // namespace exm


// R1810 MOCKS
#if (EXM_AR_VERSION_R1810 == 1)
namespace exm {
namespace testing {
// No R1810-specific mocks currently
} // namespace testing
} // namespace exm
#endif


// R1911 MOCKS
#if (EXM_AR_VERSION_R1911 == 1)

#include "mocks/Mock_IExecutionClient_R1911.hpp"
#include "mocks/Mock_IStateClient_R1911.hpp"

namespace exm {
namespace testing {

Mock_IExecutionClient_R1911 Dummy_Mock_IExecutionClient_R1911;
Mock_IStateClient_R1911 Dummy_Mock_IStateClient_R1911;

} // namespace testing
} // namespace exm

#endif