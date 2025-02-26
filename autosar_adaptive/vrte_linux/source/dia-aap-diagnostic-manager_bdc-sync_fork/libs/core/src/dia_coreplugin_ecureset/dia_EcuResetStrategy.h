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

class EcuResetStrategy
   : public ukernel::ObjectWithUID,
     public std::enable_shared_from_this<EcuResetStrategy>
{
public:
   //! class constructor
   EcuResetStrategy( const std::string& f_Name, ResetType f_ResetType );

   //! class destructor
   ~EcuResetStrategy() override;

   virtual tDiaResult setup()
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult shutdown()
   {
      return DIA_SUCCESS;
   }

   //! get ECU reset type
   virtual ResetType getResetType() const;

   //! handle the Reset request from the tester (implemented by concrete subclasses)
   //! @return DIA_FAILED if was not successful
   //!
   virtual tDiaResult handleRequest() = 0;

   //! \brief handle cancellation of Reset request
   virtual void vOnEcuResetCancel() = 0;

   //! handling of Txconfirmation
   virtual void onTxConfirmation() = 0;

   virtual void notifyEcuResetResult( tDiaResult resultCode, uint8_t resetType, uint8_t powerDownTime );

   //! retrieve the value of the maximum processing time in ms
//   virtual uint32_t getMaxProcessingTime ( void ) const { return DIA_RESET_DEFAULT_PROCESSING_TIMEOUT; }

   //! deprecated default constructor
   EcuResetStrategy( std::string f_Name ) = delete;

   //! deprecated default constructor
   EcuResetStrategy() = delete;

protected:
   //! reset name
   std::string mName;
   //! unique reset identifier
   UID mUID;
   //! reset type
   ResetType mResetType;
};

} // namespace ecureset

} // namespace dia

#endif // DIA_COREPLUGIN_ECURESET_ECU_RESET_STRATEGY_H_INCLUDED
