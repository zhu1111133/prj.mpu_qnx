/*!
 * \file    dia_MicroCore.h
 *
 * \class   MicroCore
 *
 * \brief      Mock for MicroCore Class header
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef MICROCORE_MOCK_H_
#define MICROCORE_MOCK_H_

#include "dia_Factory.h"

namespace dia {
namespace ukernel {

class ApplicationStateManagementAdapter;

class MicroCore {
public:
    MicroCore() {}
    virtual ~MicroCore() {}
    virtual void join( ) {}

    static MicroCore* getInstance();

    std::shared_ptr<Factory> getFactory ( void ) {
        return Factory::getInstance();
    }
    static bool evaluateCommandLineArguments( int argc, char** argv );
    static MicroCore* mpInstance;
    
    static std::string mConfigFilePath;
    static bool        mConfigFilePathAvailable;
    
    static std::unique_ptr<ApplicationStateManagementAdapter> m_pAppStateAdapter;

};

MicroCore* getInstanceOfMicroCore ( );
MicroCore* createInstanceOfMicroCore(Factory& f_Factory);

}
}


#endif /* MICROCORE_MOCK_H_ */
