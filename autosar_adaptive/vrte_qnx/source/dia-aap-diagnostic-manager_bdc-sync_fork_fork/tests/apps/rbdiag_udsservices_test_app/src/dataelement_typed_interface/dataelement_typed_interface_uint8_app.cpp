/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataelement_typed_interface_uint8_app.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <ara/core/promise.h>
#include "../TestApps_fileParser.hpp"
#include <ara/com/types.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>
#include <ara/core/string.h>
#include <string>

namespace ara {

namespace diag {

namespace dataelement_typed_interface {

dataelement_typed_interface_uint8_app::dataelement_typed_interface_uint8_app( ara::core::String context, ReentrancyType reentrancyType )
   : DataElement_Typed_Interface_uint8( ara::core::InstanceSpecifier( context ), reentrancyType )
{
   dataElementInstanceSpecifier = std::string( context.data(), context.size() );
}

ara::core::Future<DataElement_Typed_Interface_uint8::Output> dataelement_typed_interface_uint8_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataElement_Typed_Interface_uint8::Output, ara::core::ErrorCode> promise;
   DataElement_Typed_Interface_uint8::Output                                           return_val {};
   ara::diag::DiagUdsNrcErrc                                                           lResponseValue { DiagUdsNrcErrc::kGeneralReject };
   auto                                                                                testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };

   bool isResultPositive { testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue ) };

   if( isResultPositive )
   {
      std::cout << "dataelement_typed_interface_uint8_app::Read dataElementInstanceSpecifier " << dataElementInstanceSpecifier << std::endl;
      ara::core::Vector<std::uint8_t> responseData;
      testerHelper->isInitial( responseData, dataElementInstanceSpecifier, 0 );
      testerHelper->setElementValue( responseData.begin(), responseData.begin() + 1, dataElementInstanceSpecifier, 0 );
      bool isShifted { false };

      for(auto byte : responseData)
      {
         return_val.data1  = (uint8_t) ( return_val.data1 << ( isShifted * 8 ) );
         return_val.data1 |= (uint8_t) ( byte & 0xFF );
         isShifted         = true;
      }
      std::cout << "dataelement_typed_interface_uint8_app::Read response data(" << sizeof( return_val.data1 ) << "): 0x" << std::hex << static_cast<std::uint32_t>( return_val.data1 );
      std::cout << std::dec << std::endl;

      if( isShifted )
      {
         promise.set_value( return_val );
      }
      else
      {
         std::cout << "dataelement_typed_interface_uint8_app::Read data_Element : Negative Response = 0x" << std::hex
                   << static_cast<uint16_t>( DiagUdsNrcErrc::kGeneralReject ) << std::endl;
         promise.SetError( DiagUdsNrcErrc::kGeneralReject );
      }
   }
   else
   {
      std::cout << "dataelement_typed_interface_uint8_app::Read data_Element : Negative Response = 0x" << std::hex
                << static_cast<uint16_t>( lResponseValue ) << std::endl;
      promise.SetError( lResponseValue );
   }

   return promise.get_future();
}

} // namespace dataelement_typed_interface

} // namespace diag

} // namespace ara
