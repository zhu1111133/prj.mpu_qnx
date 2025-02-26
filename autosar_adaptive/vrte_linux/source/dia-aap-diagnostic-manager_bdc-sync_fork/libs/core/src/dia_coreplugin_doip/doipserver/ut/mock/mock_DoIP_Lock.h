/*!
 * \file
 *
 * \brief      mock for DoIP_Connection
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_LOCK_H
#define MOCK_DOIP_LOCK_H

#include "gmock/gmock.h"
#include "DoIP_Lock.h"

namespace dia {
namespace doip {

class MockDoipLock
   : public DoIP_Lock
{
public:
   MOCK_METHOD0( lock, bool() );
   MOCK_METHOD0( unlock, bool() );
   MOCK_METHOD0( amIOwner, bool() );
};

} // namespace doip
} //namespace dia

#endif //MOCK_DOIP_LOCK_H
