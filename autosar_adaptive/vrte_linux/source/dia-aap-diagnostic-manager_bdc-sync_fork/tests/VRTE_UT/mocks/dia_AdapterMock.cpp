
#include <dia_core.h>
#include <dia_Adapter.h>

namespace dia {
namespace ukernel {

Adapter::Adapter(const std::string& f_name)
   : ObjectWithUID(f_name)
{}

tDiaResult Adapter::setup ( void ) { return DIA_SUCCESS; }
tDiaResult Adapter::shutdown ( void ) { return DIA_SUCCESS; }

tDiaResult Adapter::install ( void ) { return DIA_SUCCESS; }
tDiaResult Adapter::deinstall ( void ) { return DIA_SUCCESS; }

tDiaResult Adapter::activate ( void ) { return DIA_SUCCESS; }
tDiaResult Adapter::deactivate ( void ) { return DIA_SUCCESS; }

} // namespace ukernel
} // namespace dia
