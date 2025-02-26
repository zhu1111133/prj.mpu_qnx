/*!
 * \file
 *
 * \brief      Interface Dynamic Loader Manager
 *
 * \details    Interface to Dynamic Loader Manager
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_IDYNAMIC_LOADER_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_IDYNAMIC_LOADER_MANAGER_H_INCLUDED

#include <dia_core.h>

#include <map>

namespace dia {

namespace dynamic_loader {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_DYNAMIC_LOADER_MANAGER { 0x95131543 };          // {8899c538-3fb8-40c2-b797-d5ddf2b7b8f7}
constexpr IID IID_DYNAMIC_LOADER_MANAGER_LISTENER { 0xf39e1499 }; // {23999726-0a28-47e0-9f22-7895b469d6c7}

/// @brief IEcuResetManager class
/// @version IEcuResetManager_MAJOR_1
/// @version IEcuResetManager_MINOR_0
class IDynamicLoaderManager
{
   DIA_DECL_INTERFACE_IID( IID_DYNAMIC_LOADER_MANAGER )

public:
   //! Scan the given folder for dynamic modules (it will search for *.so files)
   //!  - add module to class repo and open this module (dlopen)
   //!  - each Plugin will perform a self-registration
   //!
   //! \param[in] f_folderName - Path of folder which will be scanned (not recursive!)
   //!
   //! \return tDiaResult
   virtual tDiaResult scanFolderForModules( std::string const& f_folderName ) = 0;

   //! Will use scanFolderForModules to scan and load plugins but will send an Event to dia::ukernel EV_ADD_NEW_REG_PLUGINS
   //! \TODO: ensure we will update this event if we change the name after refactoring startup
   //!
   //! \param[in] f_folderName -- Path of folder which will be scanned (not recursive!)
   //!
   //! \return tDiaResult
   virtual tDiaResult scanFolderForModulesAndInstall( std::string const& f_folderName ) = 0;

protected:
   //! virtual base class destructor
   virtual ~IDynamicLoaderManager()
   {
   }
};

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_IDYNAMIC_LOADER_MANAGER_H_INCLUDED
