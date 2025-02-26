/*!
 * \file
 *
 * \brief CRbDiagDTCInformationManager class header
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONMANAGER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONMANAGER_H_

#include <map>
#include <dia_core.h>
#include <dia_ConfigurationManager.h>
#include <dia_IDemEventStatusListener.h>
#include <dia_DemEventRecord.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationSkeleton.h>
#include <aradiagd_flatcfg_generated.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

namespace skeleton {

class CRbDiagDTCInformationSkeleton;     // forward declaration to avoid header include

}

}

}

}

}

}

}

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! CRbDiagDTCInformationManager manages all DTCInformation in a private map.
class CRbDiagDTCInformationManager
   : private dem::IDemEventStatusListenerImpl
{
public:
   //! \brief Constructor of CRbDiagDTCInformationManager
   //!
   //! \details Construct a CRbDiagDTCInformationManager class using ConfigurationManager.
   //! Call initDTCInformationManager() with ConfigurationManager.
   //! \param[in] f_configurationManager - reference of ConfigurationManager
   CRbDiagDTCInformationManager( dia::ukernel::ConfigurationManager const& f_configurationManager );

   //! \brief Destructor of CRbDiagDTCInformationManager
   //!
   //! \details Destruct a CRbDiagDTCInformationManager class.
   //! Unregister IDemEventStatusListener, and release all DTCInformation.
   ~CRbDiagDTCInformationManager() override;

   //! \brief Activate
   //!
   //! \details Called in activation phase of plugin CVrtePluginRbDiagEventManagement,
   //! Get DTC status as initial value and call OfferService() for all DTCInformation.
   dia::tDiaResult activate();

   //! \brief Deactivate
   //!
   //! \details Called in deactivation phase of plugin CVrtePluginRbDiagEventManagement,
   //! call StopOfferService() for all DTCInformation.
   dia::tDiaResult deactivate();

private:
   std::map<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>> m_dtcInformations;

   //! \brief onSendChangedEventRecords
   //!
   //! \details Lister function of IDemEventStatusListener
   //!
   //! \param[in] f_pMemID               - EventMemory ID
   //! \param[in] f_changedRecords       - target event memory name of EventMemoryInformation
   void onSendChangedEventRecords( uint16_t const f_memID, std::vector<std::shared_ptr<dem::EventRecord>> const& f_changedRecords ) override;

   //! \brief initDTCInformationManager
   //!
   //! \details Construct a CRbDiagDTCInformationManager class using ConfigurationManager.
   //! Register IDemEventStatusListener, and create all DTCInformation.
   //!
   //! \param[in] f_configurationManager - reference of ConfigurationManager
   void initDTCInformationManager( dia::ukernel::ConfigurationManager const& f_configurationManager );

   //! \brief collectEventMemoryInformation
   //!
   //! \details Collect a EventMemoryInformation using ConfigurationManager.
   //!
   //! \param[in] f_dtcInforCfg - reference of ARADIAGDFlatBuffer::DtcInformation
   //! \param[out] f_pMemID     - EventMemory ID
   //! \param[out] f_DTCs       - DTC list of EventMemory's

   //! \return Result of collectimg EventMemory Information
   //! \retval DIA_SUCCESS - Collection EventMemory  done successfully
   //! \retval DIA_FAILED  - Collecting are failed
   tDiaResult collectEventMemoryInformation( const ARADIAGDFlatBuffer::DtcInformation& f_dtcInforCfg,
                                             uint16_t* const f_memID, std::vector<uint32_t>* const f_DTCs );
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
