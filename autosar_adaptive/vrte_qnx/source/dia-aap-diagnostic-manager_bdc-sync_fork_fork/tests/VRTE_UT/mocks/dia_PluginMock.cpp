/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_Plugin.h>

namespace dia {

namespace ukernel {

Plugin::Plugin( std::string const& f_Name )
   : ObjectWithUID( f_Name )
{
}

tDiaResult setupCheckBefore()
{
   return DIA_SUCCESS;
}

void setupSetStateAfter()
{
}

tDiaResult Plugin::setup()
{
   return DIA_SUCCESS;
}

tDiaResult Plugin::setupPlugin()
{
   return DIA_SUCCESS;
}

tDiaResult shutdownCheckBefore()
{
   return DIA_SUCCESS;
}

void shutdownSetStateAfter()
{
}

tDiaResult Plugin::shutdown()
{
   return DIA_SUCCESS;
}

tDiaResult Plugin::shutdownPlugin()
{
   return DIA_SUCCESS;
}

tDiaResult installCheckBefore()
{
   return DIA_SUCCESS;
}

void installSetStateAfter()
{
}

tDiaResult Plugin::install()
{
   return DIA_SUCCESS;
}

tDiaResult Plugin::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   return DIA_SUCCESS;
}

tDiaResult Plugin::installPlugin()
{
   return DIA_SUCCESS;
}

tDiaResult deinstallCheckBefore()
{
   return DIA_SUCCESS;
}

void deinstallSetStateAfter()
{
}

tDiaResult Plugin::deinstall()
{
   return DIA_SUCCESS;
}

tDiaResult Plugin::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   return DIA_SUCCESS;
}

tDiaResult Plugin::deinstallPlugin()
{
   return DIA_SUCCESS;
}

tDiaResult activateCheckBefore()
{
   return DIA_SUCCESS;
}

void activateSetStateAfter()
{
}

tDiaResult Plugin::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );

   return DIA_SUCCESS;
}

tDiaResult Plugin::activate()
{
   return DIA_SUCCESS;
}

tDiaResult Plugin::activatePlugin()
{
   return DIA_SUCCESS;
}

tDiaResult deactivateCheckBefore()
{
   return DIA_SUCCESS;
}

void deactivateSetStateAfter()
{
}

tDiaResult Plugin::deactivate()
{
   return DIA_SUCCESS;
}

tDiaResult Plugin::factoryMethodDeactivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with ctxtId 0x%08X", getName(), f_ctxtId );

   return DIA_SUCCESS;
}

tDiaResult Plugin::deactivatePlugin()
{
   return DIA_SUCCESS;
}

void Plugin::addDependency( std::string const& f_Dependency )
{
   m_dependencies.push_back( f_Dependency );
}

std::list<std::string> const& Plugin::getDependencies() const
{
   return m_dependencies;
}

bool Plugin::hasDependencies() const
{
   return !m_dependencies.empty();
}

void Plugin::setDependenciesToResolved()
{
   m_depsResolved = true;
}

bool Plugin::areDependenciesResolved() const
{
   return m_depsResolved;
}

} // namespace ukernel

} // namespace dia
