#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_

#include <ara/core/string.h>

#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>

#include <dia_SecurityLevel.h>

#include <dia_SecurityLevelConfiguration.h>


#include <memory>
#include "../../../../../../SecurityLevelAccess_UT/mocks/dia_SecurityManager.h"

namespace dia {
namespace vrteplugin {
namespace rbdiag {
namespace udsservices {

class SecurityLevelAccess :
                     public IActivatable
{
public:
   SecurityLevelAccess( const std::string&, std::unique_ptr<security::SecurityLevelConfiguration>,
                        std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String ){ };

    virtual ~SecurityLevelAccess( ){ };

   virtual dia::tDiaResult getSeed ( void /*std::vector<uint8_t>& seedValue*/ ) { return DIA_SUCCESS; }
   virtual dia::tDiaResult acceptKey ( std::vector<uint8_t> & ) { return DIA_SUCCESS; }
   //virtual void            vProcessRequest( const std::vector<tArgsType>& ) {};

   virtual void            vOnTimeout( ) {};
   virtual void            vOnCancel( ) {};
   virtual void            onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) {}
   virtual dia::tDiaResult activate( )   {      return DIA_SUCCESS;   }
   virtual dia::tDiaResult deactivate( )   {      return DIA_SUCCESS;   }
   void add_sec_level( std::string, std::shared_ptr<SecurityLevelAccess> ) {}

private:
    std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;
    ara::core::String araDiagInstanceSpecifier;
protected:
      void vFsmCalculateSeed ( void* /*pArg*/ );
};

} // namespace udsservices
} // namespace rbdiag
} // namespace vrteplugin
} // namespace dia

#endif
