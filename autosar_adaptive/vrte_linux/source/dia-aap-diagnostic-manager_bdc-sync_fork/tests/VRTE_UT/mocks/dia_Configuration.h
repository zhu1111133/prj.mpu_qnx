/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  UT
 *
 * \ingroup
 *
 * \copyright  (c) 2013 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_UKERNEL_CONFIGURATION_H_INCLUDED
#define DIA_UKERNEL_CONFIGURATION_H_INCLUDED

#include "dia_core.h"
#include "dia_ConfigurationItem.h"
#include "mock_delegatee.h"
#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

class ConfigurationMock
   : public MockDelegatee<ConfigurationMock>
{
public:

   static inline const char* GetMockName()
   {
      return "ConfigurationMock";
   }

   static ConfigurationMock& GetDelegatee()
   {
      return MockDelegatee<ConfigurationMock>::GetDelegatee();
   }

   MOCK_METHOD1( addConfigItem, tDiaResult( std::unique_ptr<ConfigurationItem>& f_upConfigItem ) );
   MOCK_CONST_METHOD2( queryConfigItem, std::shared_ptr<ConfigurationItem const>( std::vector<std::string> const& f_QueryString, uint32_t const f_QueryStringIdx ) );
   MOCK_CONST_METHOD0( getCategory, std::string() );
};

class Configuration
{
public:
   //! default constructor
   Configuration() = delete;

   Configuration( ObjectWithUID const& f_Obj ) = delete;

   Configuration& operator=( ObjectWithUID const& f_Obj ) = delete;

   Configuration( const std::string& )
   {
      //ON_CALL( *this, addConfigItem( ::testing::_ ) ).WillByDefault( ::testing::Return( DIA_SUCCESS ) );
   }

   // Configuration ( const Configuration& conf) = default;
   // Configuration ( Configuration&& conf) = default;
   // Configuration& operator= (const Configuration& conf) = default;
   // Configuration& operator= (Configuration&& conf) = default;

   ~Configuration()
   {
   }

   tDiaResult addConfigItem( std::unique_ptr<ConfigurationItem>& f_upConfigItem )
   {
      return ConfigurationMock::GetDelegatee().addConfigItem( f_upConfigItem );
   };
   std::shared_ptr<ConfigurationItem const> queryConfigItem( std::vector<std::string> const& f_QueryString, uint32_t const f_QueryStringIdx )
   {
      return ConfigurationMock::GetDelegatee().queryConfigItem( f_QueryString, f_QueryStringIdx );
   };
   std::string getCategory()
   {
      return ConfigurationMock::GetDelegatee().getCategory();
   };
};

} // namespace ukernel

} // namespace dia

#endif /* DIA_CONFIGURATION__ */
