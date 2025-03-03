/*!
 * \file
 *
 * \brief      ECUReset Manager
 *
 * \details    Manager will handle Reset Strategies
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ECURESET_DIA_ECU_RESET_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_ECURESET_DIA_ECU_RESET_MANAGER_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_IEcuResetManager.h"
#include "dia_IEcuResetListener.h"
#include "dia_EcuResetStrategy.h"
#include <dia_Manager.h>


namespace dia {

namespace ecureset {

class EcuResetStrategy;

class EcuResetManager
   : public ukernel::Manager<EcuResetStrategy, UID>,
     public IEcuResetManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( EcuResetManager );

public:

   //
   // Methods defined in dia_IEcuReset interface
   //
   //! @override
   tDiaResult addEcuResetStrategy( std::shared_ptr<EcuResetStrategy> f_pEcuResetStrategy ) override;

   //! @override
   tDiaResult removeEcuResetStrategy( UID const f_UID ) override;

   //! @override
   tDiaResult queryEcuResetStrategy( UID const f_UID, std::shared_ptr<EcuResetStrategy>& f_pEcuResetStrategy ) override;

   //! @override
   tDiaResult queryEcuResetStrategyByResetType( ResetType const f_TypeOfReset, std::shared_ptr<EcuResetStrategy>& f_pEcuResetStrategy ) override;

   //! @override
   const std::map<UID, std::shared_ptr<EcuResetStrategy>>& getEcuResetStrategies() const override;

   //
   // Others methods
   //
   // Response should given from ECUResetStrategy handle request
//   //! Trigger  response to the tester (positive or negative)
//
//    void vOnEcuResetUpdate ( EcuResetStrategy* pEcuResetStrategy, tDiaResult result ) const;


   //! Get number of registered EcuResetStrategy elements.
   //!
   //! \return Size of m_pluginRep
   virtual size_t getSizeOfRepository() const;


protected:
   //! default class constructor
   EcuResetManager();

   //! class destructor
   ~EcuResetManager() override;

protected:
   //! repository of reset service handler with key = reset type (according UDS standard, i.e. 0x01 ) and the
   //! registered ECU Reset Strategy
   std::map<ResetType, std::shared_ptr<EcuResetStrategy>> mTypeResetStrategyRep;

   //! repository of registered listener
   std::list<std::shared_ptr<IEcuResetListener>> mListenerRep;
};

EcuResetManager* getInstanceOfEcuResetManager();
void releaseInstanceOfEcuResetManager();

using t_EcuResetManagerFP = EcuResetManager * ( * ) ();
using t_voidFP            = void ( * ) ();

extern t_EcuResetManagerFP g_getInstanceOfEcuResetManagerFP;
extern t_voidFP            g_releaseInstanceOfEcuResetManagerFP;

void setEcuResetManagerFunctionPointers
(
   t_EcuResetManagerFP getInstanceOfEcuResetManager,
   t_voidFP            releaseInstanceOfEcuResetManager
);

} // namespace ecureset

} // namespace dia

#endif // DIA_COREPLUGIN_ECURESET_DIA_ECU_RESET_MANAGER_H_INCLUDED
