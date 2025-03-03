//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#ifndef _MOCK_PSN_HPP_INCLUDED
#define _MOCK_PSN_HPP_INCLUDED

#include "ProcessStateNotifier.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_ProcessStateNotifier: public exm::psn::ProcessStateNotifier
{
    public:
    MOCK_METHOD0(Init, ara::core::Result<void>());

    MOCK_METHOD1(QueuePosixProcess,
    ara::core::Result<void>(const exm::psc::PosixProcess& f_posixProcess));

    ara::core::Result<void> Init_real()
    {
        return psn.Init();
    }

    ara::core::Result<void> QueuePosixProcess_real(const exm::psc::PosixProcess& f_posixProcess)
    {
        return psn.QueuePosixProcess(f_posixProcess);
    }
    private:
        exm::psn::ProcessStateNotifier psn;
};
}
}
#endif