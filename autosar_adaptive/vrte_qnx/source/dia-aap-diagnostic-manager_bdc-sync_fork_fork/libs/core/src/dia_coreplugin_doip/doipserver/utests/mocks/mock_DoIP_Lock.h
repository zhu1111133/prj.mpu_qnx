/*!
 * \file
 *
 * \brief      mock for DoIP_Lock
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_LOCK_H
#define MOCK_DOIP_LOCK_H

#include "gmock/gmock.h"
#include "DoIP_Lock.h"

namespace dia {

namespace doip {

/**
 * @brief A mock class for DoIP_Lock.
 *
 * This class is used for testing purposes to mock the behavior of the DoIP_Lock class.
 */
class MockDoipLock
   : public DoIP_Lock
{
public:
   MOCK_METHOD( bool, lock, ( ) );
   MOCK_METHOD( bool, unlock, ( ) );
   MOCK_METHOD( bool, amIOwner, ( ) );
   MOCK_METHOD( bool, bEnterCriticalSection, ( ) );
   MOCK_METHOD( bool, bLeaveCriticalSection, ( ) );
};

} // namespace doip

} //namespace dia

#endif //MOCK_DOIP_LOCK_H
