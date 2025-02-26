/*!
 * \file
 *
 * \brief      ECUReset Strategy
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ECURESET_ECU_RESET_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_ECURESET_ECU_RESET_STRATEGY_H_INCLUDED

#include "dia_EcuReset.h"
#include <dia_core.h>

namespace dia {

namespace ecureset {

class EcuResetStrategy :
     public std::enable_shared_from_this<EcuResetStrategy>
{
public:
   //! class constructor
   EcuResetStrategy( const std::string& f_name, ResetType f_resetType ) : mName(f_name), mResetType(f_resetType){}

   //! class destructor
  virtual ~EcuResetStrategy() {}

   //! get ECU reset type
   ResetType getResetType() const {return mResetType;}
protected:
   //! deprecated default constructor
   EcuResetStrategy( std::string )
   {

   }

   //! deprecated default constructor
   EcuResetStrategy( void )
   {

   }

protected:
   //! reset name
   std::string mName;
   //! unique reset identifier
   //! reset type
   ResetType mResetType;
};

} // namespace ecureset

} // namespace dia

#endif // DIA_COREPLUGIN_ECURESET_ECU_RESET_STRATEGY_H_INCLUDED
