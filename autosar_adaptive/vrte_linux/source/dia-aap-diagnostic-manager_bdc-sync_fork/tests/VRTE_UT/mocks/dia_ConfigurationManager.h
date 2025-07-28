/*!
 * \file
 *
 * \brief      Configuration Manager Class
 *
 * \details    Manager will handle different parser to add new items to uCore Configuration
 *
 * \component  Diagnostics
 *
 * \ingroup    UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#ifndef DIA_UKERNEL_CONFIGURATION_MANAGER_H_INCLUDED
#define DIA_UKERNEL_CONFIGURATION_MANAGER_H_INCLUDED

#include "dia_core.h"
#include "dia_Manager.h"
#include "dia_Plugin.h"
#include "dia_ConfigurationParser.h"
#include "dia_Configuration.h"
#include "dia_ConfigurationItem.h"
#include <list>
#include "gmock/gmock.h"

namespace dia {
namespace ukernel {

class ConfigurationManager
{
public:
    virtual ~ConfigurationManager() {};
    MOCK_CONST_METHOD1(queryConfigurationItem, std::shared_ptr<ConfigurationItem const> ( std::vector<std::string> const& f_QueryString ));
    MOCK_METHOD2(addConfiguration, tDiaResult ( std::string const& f_NameString, std::unique_ptr<Configuration> f_Config ));
    // Not possible to mock static methods
    static bool addConfigurationParser( std::shared_ptr<ConfigurationParser> const& f_Parser )
    {
        DIA_TR_SCOPE( );

        m_Parsers.push_back( f_Parser );
        if(isReturnAddConfigurationParserByFalse == true)
            return false;
        else 
            return true;
    };

    // definition of
    static ConfigurationManager* getInstance (){
        if(mConfigmng == nullptr){
            mConfigmng = new ConfigurationManager();
        }
        return mConfigmng;
   }
   static void deleteInstance() {
       if (mConfigmng != nullptr) {
           delete mConfigmng;
       }
       mConfigmng = nullptr;
   };
//protected:
//   virtual tDiaResult setup ();
//   virtual tDiaResult tearDown ();
   //! Constructor. Since we want a Singleton we made this constructor protected.
   ConfigurationManager( ) {};
   static ConfigurationManager* mConfigmng;
   //! Repo of parser which can be added to the Manager. The parsers are called within constructor.
   static std::list<std::shared_ptr<ConfigurationParser>> m_Parsers;
   //! Configuration Repo
   std::map<std::string, std::unique_ptr<Configuration>> m_Configurations;
   static bool isReturnNullPtrForGetInstance;
   static bool isReturnAddConfigurationParserByFalse;
};

extern ConfigurationManager* getInstanceOfConfigurationManager( );
//void releaseInstanceOfConfigurationManager( );

} // namespace ukernel
} // namespace dia

#endif // DIA_UKERNEL_CONFIGURATION_MANAGER_H_INCLUDED
