//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DYNAMICACCESSLISTDIAGSERVICEBUILDERIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DYNAMICACCESSLISTDIAGSERVICEBUILDERIMPL_H_INCLUDED

#include <ara/diag/dynamic_access_list_diag_service_builder.h>
#include <ara/core/vector.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslisttype.h>

namespace ara {

namespace diag {

struct DynamicAccessListType
{
   ara::core::Vector<uint8_t>                                                                                bytePattern {};
   ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType> byteMatchOperationPattern {};
};

/// @brief Internal implementation of DynamicAccessListDiagServiceBuilder class
class DynamicAccessListDiagServiceBuilder::Impl
{
public:
   Impl( DynamicAccessListDiagServiceBuilder::Byte f_value, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& f_content );

   Impl( DynamicAccessListDiagServiceBuilder::ByteString f_value, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& f_content );

   virtual ~Impl();

   void Add( DynamicAccessListDiagServiceBuilder::Byte f_value );
   void Add( DynamicAccessListDiagServiceBuilder::ByteString f_values );
   void Build();

private:

   Impl() = delete;                         // delete default constructor

   Impl( const Impl& ) = delete;            // delete copy constructor

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( const Impl& ) = delete; // delete copy assignment operator
   Impl& operator=( Impl&& )      = delete; // delete move assignment operator

   ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& m_dynamicAccessListRef;
   ara::core::Vector<ara::diag::DynamicAccessListType>                                                       m_dynamicAccessList {};
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DYNAMICACCESSLISTDIAGSERVICEBUILDERIMPL_H_INCLUDED
