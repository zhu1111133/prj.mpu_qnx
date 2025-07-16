/*!
 * \file
 *
 * \brief      mock for ContextManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_ContextManager.h"

namespace dia {

namespace ukernel {

ContextManager* ContextManager::s_mock_p { nullptr };

tDiaResult ContextManager::registerFactoryMethodInstall( std::string const& /*f_name*/, std::function<tDiaResult (UID f_uid)> /*f_factoryMethod_fp*/ )
{
   return DIA_SUCCESS;
}

tDiaResult ContextManager::registerFactoryMethodActivate( std::string const& /*f_name*/, std::function<tDiaResult (UID f_uid)> /*f_factoryMethod_fp*/ )
{
   return DIA_SUCCESS;
}

ContextManager* getInstanceOfContextManager()
{
   if( nullptr == ContextManager::s_mock_p )
   {
      ContextManager::s_mock_p = new ContextManager();
   }

   return ContextManager::s_mock_p;
}

void releaseInstanceOfContextManager()
{
   delete ContextManager::s_mock_p;
   ContextManager::s_mock_p = nullptr;
}

} // ukernel

} // namespace
