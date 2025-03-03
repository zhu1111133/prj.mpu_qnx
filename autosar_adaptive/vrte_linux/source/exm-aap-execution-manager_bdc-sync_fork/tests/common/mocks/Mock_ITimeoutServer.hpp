//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Mock_ITimeoutServer.hpp
 *  \brief     Interface Mock: Timeout server <-> APL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_ITIMEOUTSERVER_HPP_INCLUDED
#define _MOCK_ITIMEOUTSERVER_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeout.hpp"
#include "utils/ITimeoutServer.hpp"
#include "Mock_ITimeout.hpp"

namespace exm
{
namespace testing
{

/*! \class    Fake_ITimeoutServer
 *  \brief    A fake class which implements an ITimeoutServer just enough to enable testing.
 */
class Fake_ITimeoutServer : public utils::ITimeoutServer
{
public:
    exm::StdReturnType GetNew(exm::utils::ITimeout** timeOut) override
    {
        if (timeOut != nullptr)
        {
            *timeOut = &m_fake;
        }
        return exm::StdReturnType::OK;
    }

    exm::StdReturnType Start()  override { return exm::StdReturnType::OK; };

    exm::StdReturnType Join()   override { return exm::StdReturnType::OK; };

    exm::StdReturnType cancel() override { return exm::StdReturnType::OK; };

private:
    Fake_ITimeout m_fake; // A fake instance inside the mock
};

/*! \class    Mock_ITimeoutServer
 *  \brief    Mock class which defines the Interface between Timeout server <-> APL AppInstanceLauncher
 */
class Mock_ITimeoutServer : public utils::ITimeoutServer
{
public:
    /*! \brief Get a new ITimeout object.
     *  \param[out] timeOut ITimeout object. This object is recycable.
     *  \return  StdReturnType
     *  \retval  OK              OK
     *  \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD1(GetNew, StdReturnType(utils::ITimeout **timeOut));

     /*! Start
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD0(Start, StdReturnType());

     /*! Join
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD0(Join, StdReturnType());

     /*! cancel
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD0(cancel, StdReturnType());

    void DelegateToFake()
    {
        ON_CALL(*this, GetNew).WillByDefault([this](exm::utils::ITimeout** timeOut)
        {
            return m_fake.GetNew(timeOut);
        }
        );
    }

private:
    Fake_ITimeoutServer m_fake; // A fake instance inside the mock
};

}
}

#endif
