/*!
 * \file
 *
 * \brief      Handler to write out general information for the DEM
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_GENERAL_DEM_INFORMATION_HANDLER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_GENERAL_DEM_INFORMATION_HANDLER_H_INCLUDED

#include "dia_PersistenceManager.h"

namespace dia {

namespace dem {

class GeneralDemInformationHandler
   :     public persistence::IPersistentObject,
         public std::enable_shared_from_this<GeneralDemInformationHandler>
{
public:
   GeneralDemInformationHandler()
      : persistence::IPersistentObject(),
        std::enable_shared_from_this<GeneralDemInformationHandler>()
   {
      DIA_TR_SCOPE();
   }

   //! Set the new name for general DEM information file
   //!
   //! \param[in] f_FileName -- new file name
   void setDemInfoFileName( std::string const f_FileName )
   {
      m_GeneralDemInformationFilename = f_FileName;
   }

   std::string getDemInfoFileName() const
   {
      return m_GeneralDemInformationFilename;
   }

   void setDemPersistenceState( tDiaResult const f_newState )
   {
      m_DemPersistenceState = f_newState;
   }

   tDiaResult getDemPersistenceState() const
   {
      return m_DemPersistenceState;
   }

   //! Clear the general DEM information file (write out empty string)
   //!
   //! \return DIA_SUCCESS if we could clear successfully
   tDiaResult clearDemInfoFile();

   tDiaResult loadDemInfoFile();

   //! Write general information for the DEM into the general information file
   //! --> Size of Version Information String
   //! --> Version Information String
   //! --> Size of Timestamp as String
   //! --> Timestamp as String
   //! --> Number of Operation Cycles
   //! --> FOR EACH OP CYCLE
   //!     --> UID of this Operation Cycle
   //!     --> Status of this Operation Cycle
   //!
   //! \return DIA_SUCCESS if we could write successfully
   tDiaResult writeDemInfoFile();

   //--- overriding IPersistentObject methods
   //! load event memory content
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! save event memory content to the given byte vector
   void save( std::vector<uint8_t>& f_db ) override;

private:
   std::string m_GeneralDemInformationFilename { "DemGeneralInfo" }; //!< Filename which will be used to store general information in (can be overwritten via Config)
   std::string m_DemPersistenceLayoutVersion { "2022.0.1" };         //!< Version of the DEM persistence file used for EventMemory
   tDiaResult  m_DemPersistenceState { DIA_FAILED };
};

} // namespace dem

} // namespace dia


#endif // DIA_COREPLUGIN_DEM_BASE_GENERAL_DEM_INFORMATION_HANDLER_H_INCLUDED
