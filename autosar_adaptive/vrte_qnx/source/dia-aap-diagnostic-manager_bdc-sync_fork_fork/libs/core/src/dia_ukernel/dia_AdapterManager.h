/*!
 * \file
 *
 * \brief      Manager for handling adapters
 *
 * \details    Manager for handling adapters
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_MANAGER_H_INCLUDED
#define DIA_UCORE_ADAPTER_MANAGER_H_INCLUDED
// project headers
#include <dia_Manager.h>
#include <dia_Adapter.h>
#include <dia_Singleton.h>

// 3rd library headers

// C++ standard library headers
#include <memory> // for shared pointer


namespace dia {

namespace ukernel {

//! Manager to handle (adding/removing) of uCore Adapters.
class AdapterManager
   : public ukernel::Manager<Adapter, UID>,
     public Singleton<AdapterManager>
{
   //! Singleton can create this Manager
   friend Singleton;
public:
   ~AdapterManager() noexcept override;

   //! Add new set of adapters to the uCore instance
   //!
   //! \param[in] f_adapters -- list of adapters which shall be added
   //! \retval DIA_SUCCESS -- after all possible adapters are added, even if adding of an adapter failed.
   virtual tDiaResult addAdapters( std::list<std::shared_ptr<Adapter>> const& f_adapters );

   //! Install adapters
   //! \retval DIA_SUCCESS -- after all possible adapters are installed, even if installation of an adapter failed.
   virtual tDiaResult installAdapters();

   //! Uninstall adapters
   //! \retval DIA_SUCCESS -- after all possible adapters are uninstalled, even if uninstall of an adapter failed.
   virtual tDiaResult deinstallAdapters();

   //! Activate all adapters listed within m_adapterRepoPendingForActivation.
   //! \retval DIA_SUCCESS -- after all possible adapters are activated, even if activation of an adapter failed.
   virtual tDiaResult activateAdapters();

   //! Deactivate all adapters listed within m_adapterRepo.
   //! \retval DIA_SUCCESS -- after all possible adapters are deactivated, even if deactivation of an adapter failed.
   virtual tDiaResult deactivateAdapters();

private:
   tDiaResult setupSingleton() override;
   tDiaResult tearDownSingleton() override;

protected:
   AdapterManager();

   //! log the status of installation/uninstallation/activation/deactivation of adapters
   void logStatus( const std::string& f_operationType, bool f_isSuccess ) const;

   std::map<UID, std::shared_ptr<Adapter>> m_adapterRepo;                       //!< repository of all installed adapters
   std::list<std::shared_ptr<Adapter>>     m_adapterRepoPendingForInstallation; //!< repository of all adapters (no installation and no activation called for this adapters)
   std::list<std::shared_ptr<Adapter>>     m_adapterRepoPendingForActivation;   //!< repository of all adapters (no activation called for this adapters)
};

AdapterManager* getInstanceOfAdapterManager();
void releaseInstanceOfAdapterManager();

using t_AdapterManagerFP = AdapterManager * ( * ) ();
using t_voidFP           = void ( * ) ();

extern t_AdapterManagerFP g_getInstanceOfAdapterManagerFP;
extern t_voidFP           g_releaseInstanceOfAdapterManagerFP;

void setAdapterManagerFunctionPointers
(
   t_AdapterManagerFP getInstanceOfAdapterManager,
   t_voidFP           releaseInstanceOfAdapterManager
);

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ADAPTER_MANAGER_H_INCLUDED
