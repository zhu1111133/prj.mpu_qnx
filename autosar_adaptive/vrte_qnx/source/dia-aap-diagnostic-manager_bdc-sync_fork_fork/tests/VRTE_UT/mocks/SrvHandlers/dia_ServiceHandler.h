#ifndef __INCLUDED_DIA_SERVICE_HANDLER__
#define __INCLUDED_DIA_SERVICE_HANDLER__

#include <dia_LookupKey.h>
#include <dia_types.h>
#include <vector>

namespace dia {

namespace engine {

class ServiceHandler
{
public:
   virtual ~ServiceHandler()
   {
   }

   virtual void vOnTimeout( void )
   {
   }

   virtual void vOnCancel( void )
   {
   }

   virtual void vProcessRequest( const std::vector<tArgsType>& )
   {
   }

   virtual tDiaResult makeLookupKeys( std::vector<LookupKey*>& /*keys*/ )
   {
      return DIA_SUCCESS;
   }
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_SERVICE_HANDLER__ */
