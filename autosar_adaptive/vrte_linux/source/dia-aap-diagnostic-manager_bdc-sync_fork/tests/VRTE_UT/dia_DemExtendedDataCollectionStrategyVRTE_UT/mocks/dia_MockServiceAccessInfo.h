/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_SERVICE_ACCESS_INFO_H_
#define TESTS_VRTE_UT_MOCKS_SERVICE_ACCESS_INFO_H_

#include "gmock/gmock.h"
#include <dia_ServiceAccessInfo.h>

using namespace dia::engine;
using namespace dia;

class MockServiceAccessInfo
{
public:
   //mock methods
   MOCK_METHOD1( setSessions, void( std::vector<uint8_t> const& ) );
   MOCK_METHOD1( addSession, void( uint8_t const ) );
   MOCK_METHOD1( setSecurityLevels, void( std::vector<UID> const& ) );
   MOCK_METHOD1( addSecurityLevel, void( UID const ) );
   MOCK_CONST_METHOD1( getMinBytes, uint32_t( uint16_t const ) );
   MOCK_CONST_METHOD1( getMaxBytes, uint32_t( uint16_t const ) );
   MOCK_CONST_METHOD1( checkSession, bool( uint8_t const ) );
   MOCK_CONST_METHOD1( checkSecurityLevels, bool( std::list<std::shared_ptr<security::SecurityLevel>> const& ) );
   MOCK_CONST_METHOD0( showMemberValues, void( ) );

};

MockServiceAccessInfo* mockServiceAccessInfoptr { nullptr };

namespace dia 
{
namespace engine 
{

ServiceAccessInfo::ServiceAccessInfo()
{}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint8_t const f_DIDLen, std::vector<uint8_t> const& f_Sessions, std::vector<UID> const& f_SecLevels, uint32_t const f_MinBytes, uint32_t const f_MaxBytes )
{
   (void)f_SID;
   (void)f_DIDLen;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_MinBytes;
   (void)f_MaxBytes;
}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint8_t const f_DIDLen, std::vector<uint8_t> const& f_Sessions, std::vector<UID> const& f_SecLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_BytesLengthMap )
{
   (void)f_SID;
   (void)f_DIDLen;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_BytesLengthMap;
}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint8_t const f_DIDLen, std::vector<uint8_t>&& f_Sessions, std::vector<UID>&& f_SecLevels, uint32_t const f_MinBytes, uint32_t const f_MaxBytes )
{
   (void)f_SID;
   (void)f_DIDLen;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_MinBytes;
   (void)f_MaxBytes;
}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint8_t const f_DIDLen, std::vector<uint8_t>&& f_Sessions, std::vector<UID>&& f_SecLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_BytesLengthMap )
{
   (void)f_SID;
   (void)f_DIDLen;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_BytesLengthMap;
}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint16_t const f_DID, uint8_t const f_DIDLen, uint8_t const f_RunLevel, std::vector<uint8_t> const& f_Sessions, std::vector<UID> const& f_SecLevels, uint32_t const f_MinBytes, uint32_t const f_MaxBytes  )
{
   (void)f_SID;
   (void)f_DID;
   (void)f_DIDLen;
   (void)f_RunLevel;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_MinBytes;
   (void)f_MaxBytes;

}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint16_t const f_DID, uint8_t const f_DIDLen, uint8_t const f_RunLevel, std::vector<uint8_t> const& f_Sessions, std::vector<UID> const& f_SecLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_BytesLengthMap, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_BytesRespLengthMap )
{
   (void)f_SID;
   (void)f_DID;
   (void)f_DIDLen;
   (void)f_RunLevel;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_BytesLengthMap;
   (void)f_BytesRespLengthMap;
}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint16_t const f_DID, uint8_t const f_DIDLen, uint8_t const f_RunLevel, std::vector<uint8_t>&& f_Sessions, std::vector<UID>&& f_SecLevels, uint32_t const f_MinBytes, uint32_t const f_MaxBytes )
{
   (void)f_SID;
   (void)f_DID;
   (void)f_DIDLen;
   (void)f_RunLevel;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_MinBytes;
   (void)f_MaxBytes;
}

ServiceAccessInfo::ServiceAccessInfo( uint8_t const f_SID, uint16_t const f_DID, uint8_t const f_DIDLen, uint8_t const f_RunLevel, std::vector<uint8_t>&& f_Sessions, std::vector<UID>&& f_SecLevels, std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& f_BytesLengthMap )
{
   (void)f_SID;
   (void)f_DID;
   (void)f_DIDLen;
   (void)f_RunLevel;
   (void)f_Sessions;
   (void)f_SecLevels;
   (void)f_BytesLengthMap;
}

//ServiceAccessInfo::~ServiceAccessInfo(){}

void ServiceAccessInfo::setSessions( std::vector<uint8_t> const& f_AllowedSessions )
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return;
   }
   mockServiceAccessInfoptr->setSessions( f_AllowedSessions );
}

void ServiceAccessInfo::addSession( uint8_t const f_Session )
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return;
   }
   mockServiceAccessInfoptr->addSession( f_Session );
}

void ServiceAccessInfo::setSecurityLevels( std::vector<UID> const& f_AllowedSecurityLevels )
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return;
   }
   mockServiceAccessInfoptr->setSecurityLevels( f_AllowedSecurityLevels );
}

void ServiceAccessInfo::addSecurityLevel( UID const f_SecLevel )
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return;
   }
   mockServiceAccessInfoptr->addSecurityLevel( f_SecLevel );
}

uint32_t ServiceAccessInfo::getMinBytes( uint16_t const f_Idx ) const
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return 0U;
   }
   return mockServiceAccessInfoptr->getMinBytes( f_Idx );
}

uint32_t ServiceAccessInfo::getMaxBytes( uint16_t const f_Idx ) const
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return 0U;
   }
   return mockServiceAccessInfoptr->getMaxBytes( f_Idx );
}

bool ServiceAccessInfo::checkSession( uint8_t const f_Session ) const
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return false;
   }
   return mockServiceAccessInfoptr->checkSession( f_Session );
}

bool ServiceAccessInfo::checkSecurityLevels( std::list<std::shared_ptr<security::SecurityLevel>> const& f_ActiveSecurityLevels ) const
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return false;
   }
   return mockServiceAccessInfoptr->checkSecurityLevels( f_ActiveSecurityLevels );
}

void ServiceAccessInfo::showMemberValues() const
{
   if (!mockServiceAccessInfoptr)
   {
      std::cerr << "Initialize mockServiceAccessInfoptr!" << std::endl;
      return;
   }
   mockServiceAccessInfoptr->showMemberValues();
}

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_SERVICE_ACCESS_INFO_H_
