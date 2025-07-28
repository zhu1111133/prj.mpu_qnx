//! @copyright 2022-2023 ETAS GmbH. All rights reserved.

#include <ara/diag/conversation.h>
#include "flatcfg/flatcfg.h"
#include <gtest/gtest.h>
#include <ara/core/vector.h>
#include <ara/log/logger.h>
#include "libaradiag_flatcfg_generated.h"
#include "ara/com/types.h"
#include "ara/diag/internal/diagnosticconversation_proxy.h"
#include <memory>
using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;
namespace diagConversationProxy = ara::diag::internal::proxy;

namespace ara {

namespace log {

Logger& CreateLogger( ara::core::StringView ctxId, ara::core::StringView ctxDescription )
{
   return LoggerMock::GetDelegatee().CreateLogger( ctxId, ctxDescription );
}

} // namespace log

} // namespace ara


///@verbatim embed:rst:leading-slashes
///.. test_spec:: RbDiagCommon_CT::checkFlatCfgFactoryFunctions
///    :id: TS_CT_RbDiagCommon_CT_checkFlatCfgFactoryFunctions
///    :status: accepted
///    :tests: SC_rb_diag_common, SWS_AUTOSAR_DIAGNOSTICS_EXT_00030, SWS_AUTOSAR_DIAGNOSTICS_EXT_00028
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the FlatCfgFactory class lifecycle sequences.
///    SEQ_FlatCfg_Creation is tested with this CT.
///
///    Procedure
///    ~~~~~~~~~
///
///    The ara::diag::Conversation interface is used to instantiate the creation of flatcfg via GetAllConversation method call, thus testing the component rb_diag_common for the FlatCfgFactory functionalities by reading the mocked parameters.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    It is verified that the FlatCfgFactory is able to provide the pointer to the mocked flatcfg correctly and the mocked parameters can be accessed via the pointer correctly.
///
///    Test Steps
///    ----------
///
///    1. Create a mock flatcfg for rb-diag where the configurations parameters are mocked as well.
///    2. Use the ara::diag::Conversation interface and call GetAllConversation method call.
///    3. Verify that a pointer to mocked flatcfg is created via the FlatCfgFactory class.
///    4. Verify that GetDiagnosticSessionShortName call method of ara::diag::Conversation interface returns the mocked sessionName.
///@endverbatim
TEST( RbDiagCommon_CT, checkFlatCfgFactoryFunctions )
{
   flatcfg::FlatCfgMock                                   flatcfgMock;
   ara::log::LoggerMock                                   loggerMock;
   ara::log::Logger                                       loggerInst;
   LIBARADIAGFlatBuffer::RBDIAGEcuCfgMock                 rbDiagMock;
   LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg                 rbdiagObj;
   auto                                                   swcls = ara::core::Vector<ara::core::String>( { "SoftwareCluster" } );
   LIBARADIAGFlatBuffer::Session                          sessionObj;
   std::vector<LIBARADIAGFlatBuffer::Session*>            sessionVec;
   diagConversationProxy::DiagnosticConversationProxyMock conversationProxyMock;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   sessionVec.push_back( &sessionObj );
   rbdiagObj.SessionVec_ptr = &sessionVec;
   std::string sessionShortName( "Default" );

   EXPECT_CALL( flatcfgMock, FlatCfg_LIBARADIAG( _ ) ).Times( 1 );
   EXPECT_CALL( flatcfgMock, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( swcls ) ) );
   EXPECT_CALL( flatcfgMock, load( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::shared_ptr<void>>::FromValue( std::make_shared<uint8_t>( 1 ) ) ) );
   EXPECT_CALL( rbDiagMock, GetLIBARADIAGEcuCfg( _ ) ).Times( 1 ).WillOnce( Return( &rbdiagObj ) );
   EXPECT_CALL( loggerMock, CreateLogger( _, _ ) ).Times( 1 ).WillOnce( ReturnRef( loggerInst ) );
   EXPECT_CALL( conversationProxyMock, FindService( _ ) ).Times( 1 ).WillOnce( []()
   {
      ara::com::ServiceHandleContainer<diagConversationProxy::DiagnosticConversationProxy::HandleType> instanceIds;

      diagConversationProxy::DiagnosticConversationProxy::HandleType h_instance( ara::com::InstanceIdentifier( "1" ) );

      instanceIds.push_back( h_instance );

      return instanceIds;
   } );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).WillOnce( Return( &sessionShortName ) );

   auto conversation = ara::diag::Conversation::GetAllConversations();

   ASSERT_EQ( conversation.size(), 1U );

   // only one conversation present
   auto sessionName = conversation[0].get().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   ASSERT_EQ( sessionName, static_cast<ara::core::StringView>( sessionShortName ) );
}
