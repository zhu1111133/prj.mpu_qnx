/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  crbdiagdtcinformation_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagDTCInformation
 *
 */
#ifndef SERVICE_CRBDIAGDTCINFORMATION_SKELETON_H_INCLUDED
#define SERVICE_CRBDIAGDTCINFORMATION_SKELETON_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include <memory>
#include <cstdint>
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_common.h"
#include <ara/core/future.h>
#include "gmock/gmock.h"
#include "ara/core/result.h"
#include <ara/core/exception.h>

using DTCStatusChangedType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType;

namespace ara {

namespace com {

class ComErrorDomain
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x8000000000000401;
public:
   constexpr ComErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   const char* Name() const noexcept override
   {
      return "ComErrorDomain";
   }

   const char* Message( ara::core::ErrorDomain::CodeType ) const noexcept override
   {
      return "error";
   }

   void ThrowAsException( const ara::core::ErrorCode& errorCode ) const noexcept( false ) override
   {
      ara::core::ThrowOrTerminate<ara::core::Exception>( errorCode );
   }
};

struct EventSenderDecorator
{
   DTCStatusChangedType MockDTCStatusChangedType;
   void RegisterGetHandler( std::function<ara::core::Future<DTCStatusChangedType>( )> )
   {
   };
   void Update( const DTCStatusChangedType& data )
   {
      MockDTCStatusChangedType = data;
   };
   std::shared_ptr<DTCStatusChangedType> utility()
   {
      auto ptr = std::make_shared<DTCStatusChangedType>( MockDTCStatusChangedType );

      return std::shared_ptr<DTCStatusChangedType>( std::move( ptr ) );
   }

   MOCK_METHOD( ara::core::Result<std::shared_ptr<DTCStatusChangedType>>, Allocate, ( ) );
   MOCK_METHOD( void, Send, ( std::shared_ptr<DTCStatusChangedType> data ) );
};

template<typename SampleType_T>
struct FieldSenderDecorator
{
   void Update( const SampleType_T& data )
   {
   };
};

}

}

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

namespace skeleton {

/**
 * \brief  To separate all the events they are encapsulated in a namespace
 * called Events.
 */
namespace events {

using M_dtcStatusChanged      = ara::com::EventSenderDecorator;
using M_snapshotRecordUpdated = ara::com::EventSenderDecorator;

} // namespace events


class CRbDiagDTCInformationSkeleton
{
public:

   /**
    * Ctor taking instance identifier as parameter.
    */
   explicit CRbDiagDTCInformationSkeleton( const ara::com::InstanceIdentifier&, const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   }

   /**
    * The middleware implementer should care in his dtor implementation,
    * that he internally triggers the functionality of
    * StopOfferService() in case this service instance
    * has been offered before. This is a convenient cleanup functionality.
    */
   ~CRbDiagDTCInformationSkeleton()
   {
   }

   /**
    * Offer the service instance.
    * method is idempotent - could be called repeatedly.
    **/
   MOCK_METHOD( void, OfferService, ( ) );

   /**
    * Stop Offering the service instance.
    * method is idempotent - could be called repeatedly.
    *
    * if service instance gets destroyed - it is expected that the middleware implementation
    * calls StopOfferService() internally.
    **/
   MOCK_METHOD0( StopOfferService, void() );

   /*events*/
   events::M_dtcStatusChanged      m_dtcStatusChanged;
   events::M_snapshotRecordUpdated m_snapshotRecordUpdated;

   /*methods*/
   virtual ara::core::Future<OutputGetCurrentStatus> GetCurrentStatus( const DTCType input0 ) = 0;
   virtual ara::core::Future<OutputClear> Clear( const DTCGroupType input0 )                  = 0;
};

} // namespace skeleton

} // namespace dtcinformation

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif
