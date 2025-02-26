/*!
 * \file
 *
 * \brief      mock listener of dia::IDemEventStatusListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_LISTENER_H_INCLUDED

#include "gmock/gmock.h"   // Brings in Google Mock.
#include <dia_IDemListener.h>

namespace dia {

namespace dem {

/*!
 * \class   dia::IMockDemListener
 *
 * \brief   mock of IDemListener
 *
 * \see     IDemListener
 *
 * \ingroup dia_coreplugin_dem_base
 *
 */
class IMockDemListener
   : public IDemListenerImpl
{
public:
   //! c'tor
   IMockDemListener()
   {
   }

   //! d'tor
   ~IMockDemListener() override
   {
   }

   // mock methods
   //! response on reading a given FDC counter using  DTC
   MOCK_METHOD2( vOnGetFDCByDTCResult, void ( uint32_t const, int8_t & ) );
   //! response on reading a given FDC counter using  ITC
   MOCK_METHOD2( vOnGetFDCByITCResult, void ( uint32_t const, int8_t & ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_LISTENER_H_INCLUDED
