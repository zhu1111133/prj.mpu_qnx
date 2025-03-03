//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_ITimeoutServer.hpp
/// @brief     Interface Mock: Timeout server <-> APL AppInstanceLauncher
/// @author    Arnaud Riess
//====================================================================================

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
    exm::StdReturnType GetNew(exm::utils::ITimeout*& timeOut) override
    {
        // Always set the fake timeout server
        timeOut = &m_fake;
        return exm::StdReturnType::OK;
    }

    exm::StdReturnType Start(uint32_t pollingTime_ = 0U, exm::ses::ISesReporter* sesReporter_ = nullptr) override
    {
        (void)pollingTime_;
        (void)sesReporter_;
        return exm::StdReturnType::OK;
    };

    exm::StdReturnType Join() override
    {
        return exm::StdReturnType::OK;
    };

    exm::StdReturnType cancel() override
    {
        return exm::StdReturnType::OK;
    };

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
    MOCK_METHOD1(GetNew, StdReturnType(utils::ITimeout*& timeOut));

    /*! Start
     * \param[in] Pollingtime.
     * \param[in] An object pointer of the SesReporter class.
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD2(Start, StdReturnType(uint32_t pollingTime_, exm::ses::ISesReporter* sesReporter_));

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
        ON_CALL(*this, GetNew).WillByDefault([this](exm::utils::ITimeout*& timeOut) { return m_fake.GetNew(timeOut); });
    }

private:
    Fake_ITimeoutServer m_fake; // A fake instance inside the mock
};

} // namespace testing
} // namespace exm

#endif
