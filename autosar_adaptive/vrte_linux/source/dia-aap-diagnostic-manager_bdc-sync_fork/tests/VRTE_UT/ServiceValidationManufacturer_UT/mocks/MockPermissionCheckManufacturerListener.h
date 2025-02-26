//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCK_PERMISSION_CHECK_MANUFACTURER_LISTENER_H
#define MOCK_PERMISSION_CHECK_MANUFACTURER_LISTENER_H

#include <dia_IPermissionCheckManufacturerListener.h>
#include "gmock/gmock.h"

namespace dia {

class MockPermissionCheckManufacturerListener
   : public virtual engine::IPermissionCheckManufacturerListener
{
public:
   // dtor
   virtual ~MockPermissionCheckManufacturerListener ( ) {}
   MOCK_METHOD1(onPermissionCheckManufacturerResult, void (tDiaResult const f_Response));
};

} // namespace dia
#endif // include protection

