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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_MANAGER_H_INCLUDED
#define DIA_UCORE_ADAPTER_MANAGER_H_INCLUDED
// project headers
#include <dia_Manager.h>
#include <dia_Adapter.h>

// 3rd library headers

// C++ standard library headers
#include <memory> // for shared pointer


namespace dia {

namespace ukernel {

//! Manager to handle (adding/removing) of uCore Adapters.
class AdapterManager
   : public ukernel::Manager<Adapter, UID>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( AdapterManager );

public:
   ~AdapterManager() noexcept override;

   //! Add new set of adapters to the uCore instance
   //!
   //! \param[in] f_adapters -- list of adapters which shall be added
   //! \retval DIA_SUCCESS -- after all possible adapters are added
   virtual tDiaResult addAdapters( std::list<std::shared_ptr<Adapter>> const& f_adapters );

   //! Install adapters 
   virtual tDiaResult installAdapters();

   //! Deinstall adapters 
   virtual tDiaResult deinstallAdapters();

   //! Activate adapters
   virtual tDiaResult activateAdapters();

   //! Deactivate adapters
   virtual tDiaResult deactivateAdapters();

protected:
   AdapterManager();

protected:
   std::map<UID, std::shared_ptr<Adapter>> m_adapterRepo;
   std::list<std::shared_ptr<Adapter>>     m_adapterRepoPendingForInstallation;
   std::list<std::shared_ptr<Adapter>>     m_adapterRepoPendingForActivation;
};

AdapterManager* getInstanceOfAdapterManager();
void releaseInstanceOfAdapterManager();

typedef AdapterManager*(* t_AdapterManagerFP)();
typedef void (* t_voidFP)();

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
