//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_IUDSSERVICEHANDLER_H_INCLUDED
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_IUDSSERVICEHANDLER_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/span.h>
#include <ara/diag/meta_info.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <cstdint>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

class IUdsServiceHandler
{
public:
   virtual ~IUdsServiceHandler() noexcept = default;

   IUdsServiceHandler() = default;                                      // default constructor

   IUdsServiceHandler( const IUdsServiceHandler& ) = delete;            // delete copy constructor

   IUdsServiceHandler( IUdsServiceHandler&& ) = delete;                 // delete move constructor

   IUdsServiceHandler& operator=( const IUdsServiceHandler& ) = delete; // delete copy assignment operator

   IUdsServiceHandler& operator=( IUdsServiceHandler&& ) = delete;      // delete move assignment operator

   //! \brief method to process the incoming request.
   //! \param[in] f_requestId - contains UDS service request identification
   //! \param[in] f_requestType - contains UDS service request type
   //! \param[in] f_requestData - contains the request message, lifetime (span) of f_requestData is only available and valid until the process function returns.
   //! \param[in] f_metaInfo - contains additional meta information
   virtual ara::core::Future<ServiceResponse> process( uint32_t f_requestId, UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo ) = 0;

   //! \brief Cancel the process
   //! \param[in] f_requestId - contains UDS service request identification
   //! \details method case if the process should be canceled
   virtual void cancel( uint32_t f_requestId ) = 0;

   //! \brief reinitialize request ID
   virtual void initRequestId() = 0;
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_IUDSSERVICEHANDLER_H_INCLUDED
