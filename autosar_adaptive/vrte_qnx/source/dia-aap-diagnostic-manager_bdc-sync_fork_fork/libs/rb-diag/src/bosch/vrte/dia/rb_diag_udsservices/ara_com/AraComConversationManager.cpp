//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <sstream>

#include "AraComConversationManager.h"
#include <ara/core/instance_specifier.h>

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ConversationImpl.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

using bosch::vrte::dia::rb_diag_common::Logger;

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
AraComConversationManager::AraComConversationManager( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
{
   createConversationImpls( f_flatBufferPtr );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
AraComConversationManager& AraComConversationManager::getInstance( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static AraComConversationManager instance { f_flatBufferPtr };

   return instance;
}

COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A8-4-11", "PWI #51869" )
void AraComConversationManager::createConversationImpls( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
{
   Logger::getLogger().LogDebug() << __func__;

   if( nullptr == f_flatBufferPtr )
   {
      Logger::getLogger().LogError() << __func__ << " Null flatbuffer pointer on  createConversationImpls";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Configuration error!" );
   }

   if( nullptr == f_flatBufferPtr->conversation() )
   {
      Logger::getLogger().LogWarn() << __func__ << " ConversationConfiguration is missing.";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ConversationConfiguration error!" );
   }
   else
   {
      auto conversationConfig { f_flatBufferPtr->conversation()->Get( 0U ) };

      if( ( nullptr != conversationConfig ) && ( nullptr != conversationConfig->instanceSpecifier() ) )
      {
         auto instanceSpecifier { static_cast<ara::core::InstanceSpecifier>( conversationConfig->instanceSpecifier()->str() ) };

         auto proxyHandles { bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getProxyHandles( instanceSpecifier ) };

         if( proxyHandles.empty() )
         {
            Logger::getLogger().LogFatal() << __func__ << " Proxy Handles are empty ";
            WRITE_COVERAGE_DATA()
            ara::core::Abort( "Empty Proxy Handles" );
         }

         for(auto& proxyHandle : proxyHandles)
         {
            auto proxy { std::make_unique<ara::diag::internal::proxy::DiagnosticConversationProxy>( proxyHandle ) };
            m_conversationImpls.push_back( std::make_unique<ara::diag::Conversation::Impl>( f_flatBufferPtr ) );
            m_conversationImpls.back()->setProxy( std::move( proxy ) );
         }
      }
      else
      {
         Logger::getLogger().LogError() << __func__ << " Either LIBARADIAG's Conversation Config or Instance Specifier is null";
         WRITE_COVERAGE_DATA()
         ara::core::Abort( "Conversation Config / Instance Specifier null" );
      }
   }
}

ara::core::Result<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetConversation( const ara::diag::MetaInfo& f_metaInfo )
{
   Logger::getLogger().LogDebug() << __func__;

   auto result { ara::core::Result<ara::diag::Conversation::ConversationRef>::FromError( ara::diag::DiagErrc::kGenericError ) };

   auto testerAddress { f_metaInfo.GetValue( "kSA" ) };

   if( !testerAddress.has_value() )
   {
      Logger::getLogger().LogWarn() << __func__ << " Empty MetaInfo!";

      return result;
   }

   Logger::getLogger().LogInfo() << __func__ << " Tester SourceAddress: " << * testerAddress;

   for(auto& it : m_conversationImpls)
   {
      auto convIdentifier { it->implGetConversationIdentifier() };

      std::istringstream convertTesterAddress { testerAddress->data() };
      uint16_t           u16TesterAddress;

      convertTesterAddress >> std::hex >> u16TesterAddress;

      if( ( convIdentifier.HasValue() ) && ( convIdentifier.Value().testerAddress == u16TesterAddress ) )
      {
         result = ara::core::Result<ara::diag::Conversation::ConversationRef>::FromValue( it->getConversation() );

         return result;
      }
   }

   return result;
}

ara::core::Vector<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetAllConversations()
{
   Logger::getLogger().LogDebug() << __func__;

   ara::core::Vector<ara::diag::Conversation::ConversationRef> vec {};

   for(auto& convIt : m_conversationImpls)
   {
      vec.push_back( static_cast<ara::diag::Conversation::ConversationRef>( convIt->getConversation() ) );
   }

   return vec;
}

ara::core::Vector<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetCurrentActiveConversations()
{
   Logger::getLogger().LogDebug() << __func__;

   ara::core::Vector<ara::diag::Conversation::ConversationRef> vec {};

   for(auto& convIt : m_conversationImpls)
   {
      auto result { convIt->implGetActivityStatus() };

      if( ( result.HasValue() ) && ( result.Value() == ara::diag::ActivityStatusType::kActive ) )
      {
         vec.push_back( static_cast<ara::diag::Conversation::ConversationRef>( convIt->getConversation() ) );
      }
   }

   return vec;
}

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
