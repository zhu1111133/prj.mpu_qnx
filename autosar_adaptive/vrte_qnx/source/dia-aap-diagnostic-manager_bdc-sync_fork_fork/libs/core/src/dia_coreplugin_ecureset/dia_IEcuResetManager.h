/*!
 * \file
 *
 * \brief      Interface for ECUReset Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ECURESET_DIA_INTERFACE_ECU_RESET_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_ECURESET_DIA_INTERFACE_ECU_RESET_MANAGER_H_INCLUDED

// C++ standard library headers
#include <map>

// project headers
#include <dia_core.h>
#include "dia_EcuResetStrategy.h"


namespace dia {

namespace ecureset {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_ECU_RESET_MANAGER { 0x6f61e233U };          // {4ae2fc0c-a50b-4763-9e2a-7d5de76795f8}
constexpr IID IID_ECU_RESET_MANAGER_LISTENER { 0x1a1e4b7bU }; // {2a2717a4-ec4b-4323-b971-f5f0890d1f70}

/// @brief IEcuResetManager class
/// @version IEcuResetManager_MAJOR_1
/// @version IEcuResetManager_MINOR_0
class IEcuResetManager
{
   DIA_DECL_INTERFACE_IID( IID_ECU_RESET_MANAGER )
public:

   //! Add a new ECU Reset Strategy to Manager::m_pluginRep - Repo (Manager)
   //!
   //! \param[in] pEcuResetStrategy -- ECU Reset Strategy which should be added
   //!
   //! \return
   virtual tDiaResult addEcuResetStrategy( std::shared_ptr<EcuResetStrategy> f_pEcuResetStrategy ) = 0;

   //! Remove a ECU Reset Strategy from Manager::m_pluginRep - Repo (Manager) identified by a given UID.
   //!
   //! \param[in] f_UID -- UID which will be used to remove the ECU Reset Strategy
   //!
   //! \return DIA_SUCCESS if we removed the ECU Reset Strategy successfully, otherwise an Error Code.
   virtual tDiaResult removeEcuResetStrategy( UID const f_UID ) = 0;

   //! Query ECU Reset Strategy identified by UID.
   //!
   //! \param[in] f_UID                -- UID used to search within all registered ECU Reset Strategies.
   //! \param[out] f_pEcuResetStrategy -- ECU Reset Strategy identified by UID which will be returned
   //!
   //! \return DIA_SUCCESS if we found the ECU Reset Strategy identified by UID, otherwise DIA_FAILED.
   virtual tDiaResult queryEcuResetStrategy( UID const f_UID, std::shared_ptr<EcuResetStrategy>& f_pEcuResetStrategy ) = 0;

   //! Query ECU Reset Strategy identified by a given ResetType.
   //!
   //! \param[in] f_TypeOfReset        -- ResetType used to search within all registered ECU Reset Strategies.
   //! \param[out] f_pEcuResetStrategy -- ECU Reset Strategy identified by ResetType which will be returned
   //!
   //! \return
   virtual tDiaResult queryEcuResetStrategyByResetType( ResetType const f_TypeOfReset, std::shared_ptr<EcuResetStrategy>& f_pEcuResetStrategy ) = 0;

   //! Get all registered ECU Reset Strategies.
   //!
   //! \return Map with all registered ECU Reset Strategies.
   virtual const std::map<UID, std::shared_ptr<EcuResetStrategy>>& getEcuResetStrategies() const = 0;

protected:
   //! virtual base class destructor
   virtual ~IEcuResetManager()
   {
   }
};

} // namespace ecureset

} // namespace dia

#endif // DIA_COREPLUGIN_ECURESET_DIA_INTERFACE_ECU_RESET_MANAGER_H_INCLUDED
