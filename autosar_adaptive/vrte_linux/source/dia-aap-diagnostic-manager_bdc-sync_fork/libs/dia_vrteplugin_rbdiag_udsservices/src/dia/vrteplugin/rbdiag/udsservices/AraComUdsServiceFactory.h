//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_

#include <dia/vrteplugin/rbdiag/udsservices/AbstractUdsServiceFactory.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <map>
#include <memory>

#include <aradiagd_flatcfg_generated.h>
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AraComUdsServiceFactory
   : public AbstractUdsServiceFactory
{
public:

   //! Constructor
   AraComUdsServiceFactory();

   //! Destructor
   ~AraComUdsServiceFactory() override;

   //--- overriding AbstractUdsServiceFactory methods

   /**
    * @brief create service for ReadDataByIdentifier
    *
    * @param f_flatBuffReadDataByIdentifier reference to ReadDataByIdentifier structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& f_flatBuffReadDataByIdentifier ) override;

   //! Create WriteDataByIdentifier service

   /**
    * @brief Creates a service for WriteDataByIdentifier
    *
    * @param f_flatBuffWriteDataByIdentifier reference to WriteDataByIdentifier structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& f_flatBuffWriteDataByIdentifier ) override;

   /**
    * @brief Extract required configuration parameters and creates a service for ReadByDataElement
    *
    * @param f_flatBuffReadDataByElement reference to ReadDataByElement structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& f_flatBuffReadDataByElement ) override;

   /**
    * @brief Extract required configuration parameters and creates a service for ReadByDataElement
    *
    * @param f_flatBuffReadExtendedDataRecordByElement reference to ReadExtDataRecordByDataElement structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createReadExtDataRecordByDataElement( const ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement& f_flatBuffReadExtendedDataRecordByElement ) override;

   /**
    * @brief Extract required configuration parameters and creates a service for RoutineControl
    *
    * @param f_flatBuffRoutineControl reference to RoutineControl structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createRoutineControl( const ARADIAGDFlatBuffer::Routine& f_flatBuffRoutineControl ) override;

   /**
    * @brief Extract required configuration parameters and creates a generic service i.e. createRequestDataDownload, createTransferData, createTransferExit or createCommunicationControl depending on SID
    *
    * @param f_flatBuffGenericService reference to GenericService structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createGenericService( const ARADIAGDFlatBuffer::GenericService& f_flatBuffGenericService ) override;

   //! Create SecurityAccess service

   /**
    * @brief Create a Security Access object
    *
    * @param f_flatBuffSecurityAccess reference to Security structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& f_flatBuffSecurityAccess ) override;

   //! Create EcuReset service

   /**
    * @brief Extract required configuration parameters and creates a service for EcuReset
    *
    * @param f_flatBuffEcuReset reference to EcuReset structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& f_flatBuffEcuReset ) override;

   //! Create ServiceValidation service

   /**
    * @brief Create a Service Validation object
    *
    * @param f_flatBuffServiceValidation reference to ServiceValidation structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& f_flatBuffServiceValidation ) override;

   /**
    * @brief Create an Authentication Service handler object
    *
    * @param f_flatBufferAuthentication reference to Authentication structure from flatBuffer configuration which comprises of extracted configuration values for the service
    */
   std::shared_ptr<IActivatable> createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& f_flatBufferAuthentication ) override;

protected:

   //! Proxies map
   std::map<ara::core::String, std::weak_ptr<IUdsServiceHandlerWrapper>> m_processProxies;

   //! Gets the proxy for the corresponding process identifier.
   //! In case of no proxy found, creates a new proxy with the given process identifier.
   //!
   //! \param[in] f_processIdentifier The Process.shortName from the AUTOSAR execution manifest
   //!
   //! \returns Pointer to proxy
   //!
   std::shared_ptr<IUdsServiceHandlerWrapper> getProcessProxy( const ara::core::String& f_processIdentifier );
};

} /* namespace udsservices */

} /* namespace rbdiag */

} /* namespace vrteplugin */

} /* namespace dia */

#endif /* LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_ */
