//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/AbstractServiceFactory.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <map>
#include <memory>

#include <aradiagd_flatcfg_generated.h>
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AraComUdsServiceFactory
   : public dia::vrte::rbdiag::diagnosticservices::AbstractServiceFactory
{
public:

   //! Constructor
   AraComUdsServiceFactory();

   //! Destructor
   ~AraComUdsServiceFactory() override;

   //--- overriding AbstractServiceFactory methods

   /**
    * @brief create service for ReadDataByIdentifier
    *
    * @param f_flatBuffReadDataByIdentifier reference to ReadDataByIdentifier structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& f_flatBuffReadDataByIdentifier ) override;

   //! Create WriteDataByIdentifier service

   /**
    * @brief Creates a service for WriteDataByIdentifier
    *
    * @param f_flatBuffWriteDataByIdentifier reference to WriteDataByIdentifier structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& f_flatBuffWriteDataByIdentifier ) override;

   /**
    * @brief Extract required configuration parameters and creates a service for ReadByDataElement
    *
    * @param f_flatBuffReadDataByElement reference to ReadDataByElement structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& f_flatBuffReadDataByElement ) override;

   /**
    * @brief Extract required configuration parameters and creates a service for RoutineControl
    *
    * @param f_flatBuffRoutineControl reference to RoutineControl structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createRoutineControl( const ARADIAGDFlatBuffer::Routine& f_flatBuffRoutineControl ) override;

   /**
    * @brief Extract required configuration parameters and creates a generic service i.e. createRequestDataDownload, createTransferData, createTransferExit or createCommunicationControl depending on SID
    *
    * @param f_flatBuffGenericService reference to GenericService structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createGenericService( const ARADIAGDFlatBuffer::GenericService& f_flatBuffGenericService ) override;

   //! Create SecurityAccess service

   /**
    * @brief Create a Security Access object
    *
    * @param f_flatBuffSecurityAccess reference to Security structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& f_flatBuffSecurityAccess ) override;

   //! Create EcuReset service

   /**
    * @brief Extract required configuration parameters and creates a service for EcuReset
    *
    * @param f_flatBuffEcuReset reference to EcuReset structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& f_flatBuffEcuReset ) override;

   //! Create ServiceValidation service

   /**
    * @brief Create a Service Validation object
    *
    * @param f_flatBuffServiceValidation reference to ServiceValidation structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& f_flatBuffServiceValidation ) override;

   /**
    * @brief Create an Authentication Service handler object
    *
    * @param f_flatBufferAuthentication reference to Authentication structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<dia::ukernel::IActivatable> createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& f_flatBufferAuthentication ) override;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_INCLUDED
