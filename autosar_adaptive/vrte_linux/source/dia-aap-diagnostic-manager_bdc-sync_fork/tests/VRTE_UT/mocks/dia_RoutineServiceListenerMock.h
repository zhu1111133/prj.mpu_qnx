//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef _DIA_ROUTINESERVICE_LISTENER_MOCK_INCLUDED_
#define _DIA_ROUTINESERVICE_LISTENER_MOCK_INCLUDED_


#include <dia_IRoutineServiceListener.h>
#include "gmock/gmock.h"

namespace dia
{
    class MockRoutineServiceListener
   : public virtual IRoutineServiceListener
   {
   public:
      // dtor
      virtual ~MockRoutineServiceListener ( ) {}
      MOCK_METHOD2(onAraComReceiveResponse, void (const tDiaResult errCode, const std::vector<uint8_t>& data));
   };
} // namespace dia

#endif