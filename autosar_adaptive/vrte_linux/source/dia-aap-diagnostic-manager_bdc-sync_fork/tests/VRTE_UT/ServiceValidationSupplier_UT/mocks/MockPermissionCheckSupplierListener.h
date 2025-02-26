//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCK_PERMISSION_CHECK_SUPPLIER_LISTENER_H
#define MOCK_PERMISSION_CHECK_SUPPLIER_LISTENER_H

#include <dia_IPermissionCheckSupplierListener.h>
#include "gmock/gmock.h"

namespace dia {

class MockPermissionCheckSupplierListener
   : public virtual engine::IPermissionCheckSupplierListener
{
public:
   // dtor
   virtual ~MockPermissionCheckSupplierListener ( ) {}
   MOCK_METHOD1(onPermissionCheckSupplierResult, void (tDiaResult const f_Response));
};

} // namespace dia
#endif // include protection

