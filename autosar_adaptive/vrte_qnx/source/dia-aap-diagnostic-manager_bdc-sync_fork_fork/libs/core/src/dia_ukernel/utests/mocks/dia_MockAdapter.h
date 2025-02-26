/*!
 * \file
 *
 * \brief      Mock for Adapter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_ADAPTER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_ADAPTER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_Adapter.h>

namespace dia {

namespace ukernel {

class MockAdapter
   : public Adapter
{
public:
   MockAdapter( std::string f_Name )
      : Adapter( f_Name )
   {
   }

   MockAdapter()
      : Adapter( "MockAdapter" )
   {
   }

   //! class destructor
   virtual ~MockAdapter()
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD0( install, tDiaResult() );
   MOCK_METHOD0( deinstall, tDiaResult() );
   MOCK_METHOD0( activate, tDiaResult() );
   MOCK_METHOD0( deactivate, tDiaResult() );
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_ADAPTER_H_INCLUDED
