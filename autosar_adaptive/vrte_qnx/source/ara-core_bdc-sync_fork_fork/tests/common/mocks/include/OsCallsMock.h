//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef ARA_CORE_SYSCALLSMOCK_H_
#define ARA_CORE_SYSCALLSMOCK_H_

#include "SysCalls.h"
#include <gmock/gmock.h>

using ara::core::internal::DlIteratePhdr;

class OsSysCallsMock final {
    public:
        MOCK_METHOD2(OsDlopen,void *(const char *, int ));
        MOCK_METHOD2(OsDlsym,  void *(void *, const char *));
        MOCK_METHOD1(OsDlclose, int (void *handle) );
        MOCK_METHOD2(OsDlIteratePhdr, int(DlIteratePhdr, void *));
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<OsSysCallsMock> g_os_sys_calls_mock;

#endif  // ARA_CORE_SYSCALLSMOCK_H_
