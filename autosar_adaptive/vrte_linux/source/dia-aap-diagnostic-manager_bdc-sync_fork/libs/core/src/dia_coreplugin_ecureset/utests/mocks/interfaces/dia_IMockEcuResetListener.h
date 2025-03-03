/**
 * \file
 *
 * \brief      mock listener of dia::IEcuResetListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ECURESET_DIA_IMOCK_ECURESET_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_ECURESET_DIA_IMOCK_ECURESET_LISTENER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.

#include "dia_IEcuResetListener.h"
#include "dia_EcuResetStrategy.h"

namespace dia {

namespace ecureset {

/*!
 * \class   dia::IMockEcuResetListener
 *
 * \brief   mock of IEcuResetListener
 *
 * \see     IEcuResetListener
 *
 * \ingroup dia_EcuReset
 *
 */
class IMockEcuResetListener
   : public IEcuResetListenerImpl
{
public:
   //! c'tor
   IMockEcuResetListener()
   {
   }

   //! d'tor
   virtual ~IMockEcuResetListener()
   {
   }

   // mock methods
   //! method is called when there is a positive update of the given ecu reset routine
   MOCK_METHOD2( vOnEcuResetPositiveUpdate, void ( uint8_t, uint8_t ) );

   //! method is called when there is a negative update of the given ecu reset routine
   MOCK_METHOD1( vOnEcuResetNegativeUpdate, void ( tDiaResult ) );

   //! method is called when there is an update of the given ecu reset routine
   MOCK_METHOD2( vOnEcuResetUpdate, void ( EcuResetStrategy*, tDiaResult ) );
};

} // namespace ecureset

} // namespace dia

#endif // DIA_COREPLUGIN_ECURESET_DIA_IMOCK_ECURESET_LISTENER_H_INCLUDED
