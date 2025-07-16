/*
 * dia_SecurityModule.cpp
 *
 *  Created on: 30.08.2012
 *      Author: gib2hi
 */
#include <dia_SecurityModule.h>

namespace dia {

namespace security {

//-----------------------------------------------------------------------------

SecurityModule::SecurityModule( std::string const f_Name )
   : ObjectWithUID( std::move( f_Name ) ),
     mIsAccessLocked( false )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

SecurityModule::~SecurityModule( void )
{
}

} // namespace security

} // namespace dia
