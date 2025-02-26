/*!
 * \file       dia_PluginManifest.h
 *
 * \brief      Base Fake Classes for Dynamic Loading of Plugins, Configuration and Manifest
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2015-2019 Robert Bosch Car Multimedia
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_PLUGIN_MANIFEST_H_INCLUDED
#define DIA_PLUGIN_MANIFEST_H_INCLUDED

#include "dia_Plugin.h"
#include "dia_core.h"

#include <vector>
#include <map>
#include <string>

constexpr uint32_t DIA_C_U32_DYNLOAD_LAZY{ 0x00000001U };
constexpr uint32_t DIA_C_U32_DYNLOAD_NOW{ 0x00000002U };
constexpr uint32_t DIA_C_U32_DYNLOAD_GLOBAL{ 0x00000004U };
constexpr uint32_t DIA_C_U32_DYNLOAD_LOCAL{ 0x00000008U };
constexpr uint32_t DIA_C_U32_DYNLOAD_NO_DELETE{ 0x00000010U };
constexpr uint32_t DIA_C_U32_DYNLOAD_NO_LOAD{ 0x00000020U };
constexpr uint32_t DIA_C_U32_DYNLOAD_DEEPBIND{ 0x00000040U };


namespace dia {
namespace ukernel {

class PluginManifest
{
   //DECL_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( PluginManifest );

public:

   PluginManifest( std::string const&, std::vector<std::string> const&, std::string const&,
                   std::vector<std::string> const& f_Dependencies = std::vector<std::string>() ) { (void)f_Dependencies; };
   virtual ~PluginManifest( ) noexcept {};

   std::string const& getVersion( ) const { return m_Version; }

   std::string const& getName( ) const { return m_Name; }

   std::vector<std::string> const& getLibNames( ) const { return m_LibNames; }

private:
   std::string const              m_Name;     //!< Name of this Plugin
   std::vector<std::string> const m_LibNames; //!< Name of the shared library for this plugin
   std::string const              m_Version;  //!< Version of this Plugin
};


class PluginEntryObject
{
   //DECL_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( PluginEntryObject );

public:

   PluginEntryObject( ) {};

   PluginEntryObject( std::string const& ) {};

   PluginEntryObject( char const* ) {};

   virtual ~PluginEntryObject( ) noexcept {};

   const std::string& getFileName( ) const { return m_FileName; }

   void setFileName( std::string const& f_Filename ) { m_FileName = f_Filename; }

   uint32_t getLoaderFlags( ) const { return m_LoaderFlags; }

   void setLoaderFlags( uint32_t const f_LoaderFlags ) { m_LoaderFlags = f_LoaderFlags; }

   std::unique_ptr<ukernel::Plugin> getPlugin( ) { return std::move( m_pPlugin ); };

   std::unique_ptr<ukernel::Plugin> m_pPlugin = nullptr;

protected:

   std::string m_FileName;
   uint32_t m_LoaderFlags{ DIA_C_U32_DYNLOAD_NOW };
};

} // namespace ukernel
} // namespace dia

#endif // DIA_PLUGIN_MANIFEST_H_INCLUDED
