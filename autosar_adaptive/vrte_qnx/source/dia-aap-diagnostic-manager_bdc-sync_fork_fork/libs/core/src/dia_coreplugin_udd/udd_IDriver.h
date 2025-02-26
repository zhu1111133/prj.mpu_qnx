/*!
 * \file
 *
 * \brief      UDD IDriver
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_UDD_UDD_IDRIVERS_H_INCLUDED
#define DIA_COREPLUGIN_UDD_UDD_IDRIVERS_H_INCLUDED
// project headers
#include <dia_core.h>
#include "udd.h"
#include <dia_Message.h>

// 3rd library headers

// C++ standard library headers
#include <functional>

namespace dia {

namespace udd {

class udd_CommData;
class udd_CommParam;
class udd_CommParams;

/// @brief udd_IDriver class
/// @version udd_IDriver_MAJOR_1
/// @version udd_IDriver_MINOR_0
class udd_IDriver
{
public:
   enum class eNotification : uint8_t
   {
      UNKNOWN,
      CONNECTION_TIMED_OUT,
      CONNECTION_CLOSED,
      CLIENT_DISCONNECTED,
      CLIENT_DISCONNECTED_RESET_TO_DEFAULT,
      CANCEL,
      REQUEST_PROCESSED,
      IDLE,
      RECEPTION_CANCELED,
      COUNT
   };

   //! connect to the driver
   virtual tDiaResult connect( UID f_uid ) = 0;

   //! disconnect from the driver
   virtual tDiaResult disconnect( UID f_uid ) = 0;

   //! lock the driver
   virtual tDiaResult lock( UID f_uid ) = 0;

   //! unlock the driver
   virtual tDiaResult unlock( UID f_uid ) = 0;

   //! set communication parameters of the associated driver
   virtual tDiaResult setCommParams( UID f_uid, const udd_CommParams& f_params_r ) = 0;

   //! get a certain communication parameter of the associated driver
   virtual tDiaResult getCommParams( UID f_uid, udd_CommParams& f_params_r ) = 0;

   //! set communication parameters of the associated driver
   virtual tDiaResult setCommParam( UID f_uid, const udd_CommParam& f_params_r ) = 0;

   //! get a certain communication parameter of the associated driver
   virtual tDiaResult getCommParam( UID f_uid, uint32_t f_pid, udd_CommParam& f_params_r ) = 0;

   //! synchronous send of a diagnostic message
   virtual tDiaResult send( UID f_uid, const udd_CommData& f_data_r, udd_CommData& f_response_r ) = 0;

   //! asynchronous send of a diagnostic message
   virtual tDiaResult sendAsync( UID f_uid, const udd_CommData& f_data_r ) = 0;

   //! asynchronous send of a diagnostic message
   virtual tDiaResult sendAsync( UID f_uid, const uint8_t f_data[], uint16_t f_length ) = 0;

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   using CbFuncStartOfReception = std::function<tDiaResult ( std::shared_ptr<ukernel::Message> f_msgRx_sp, size_t f_length )>;
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   using CbFuncRx = std::function<tDiaResult ( std::shared_ptr<ukernel::Message> f_msgRx_sp )>;
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   using CbFuncAck = std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> f_msgAck_sp, tDiaResult f_ack, uint16_t f_testerAddress )>;
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   using CbFuncNotification = std::function<tDiaResult ( const eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp )>;

   //! connect to the driver
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual tDiaResult connect( UID f_uid, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction ) = 0;

   //! connect to the driver
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual tDiaResult connect( UID f_uid, CbFuncStartOfReception f_startOfReception, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction ) = 0;

   //! register reception callback
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual tDiaResult registerCallbackNotification( UID /*f_uid*/, CbFuncNotification /*f_notifyCBFunction*/ ) = 0;

   //! register reception callback
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual tDiaResult registerCallbackRxIndication( UID /*f_uid*/, CbFuncRx /*f_rxCBFunction*/ ) = 0;

   //! aynchronous send of a diagnostic message. The reply provides the result code for sending and an optional reply message
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual tDiaResult sendAsync( UID f_uid, std::shared_ptr<ukernel::Message> f_msgTx_sp, CbFuncAck f_cbFuncTxAck ) = 0;

protected:
   //! class destructor
   virtual ~udd_IDriver()
   {
   }
};

//-----------------------------------------------------------------------------

class udd_IDriverImpl
   : public udd_IDriver
{
public:
   //! connect to the driver
   tDiaResult connect( UID /*f_uid*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult connect( UID f_uid, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction ) override
   {
      return connect( f_uid, nullptr, f_rxCBFunction, f_notifyCBFunction );
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult connect( UID f_uid, CbFuncStartOfReception f_startOfReception, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction ) override
   {
      (void) f_uid;
      (void) f_startOfReception;
      (void) f_rxCBFunction;
      (void) f_notifyCBFunction;

      return DIA_E_NOT_IMPLEMENTED;
   }

   //! disconnect from the driver
   tDiaResult disconnect( UID /*f_uid*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_E_NOT_IMPLEMENTED;
   }

   //! lock the driver
   tDiaResult lock( UID /*f_uid*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! unlock the driver
   tDiaResult unlock( UID /*f_uid*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! set communication parameters of the associated driver
   tDiaResult setCommParams( UID /*f_uid*/, const udd_CommParams& /*f_params_r*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! get a certain communication parameter of the associated driver
   tDiaResult getCommParams( UID /*f_uid*/, udd_CommParams& /*f_params_r*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! set communication parameters of the associated driver
   tDiaResult setCommParam( UID /*f_uid*/, const udd_CommParam& /*f_param_r*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! get a certain communication parameter of the associated driver
   tDiaResult getCommParam( UID /*f_uid*/, uint32_t /*f_pid*/, udd_CommParam& /*f_param_r*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! synchronous send of a diagnostic message
   tDiaResult send( UID /*f_uid*/, const udd_CommData& /*f_data_r*/, udd_CommData& /*f_response_r*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! asynchronous send of a diagnostic message
   tDiaResult sendAsync( UID /*f_uid*/, const udd_CommData& /*f_data_r*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! asynchronous send of a diagnostic message
   tDiaResult sendAsync( UID /*f_uid*/, const uint8_t /*f_data*/[], uint16_t /*f_length*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! register reception callback
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult registerCallbackNotification( UID /*f_uid*/, std::function<tDiaResult ( const eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp )> /*f_rxCBFunction*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! register reception callback
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult registerCallbackRxIndication( UID /*f_uid*/, std::function<tDiaResult ( std::shared_ptr<ukernel::Message> f_msgRx_sp )> /*f_rxCBFunction*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! async send with messages
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult sendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> /*f_msgTx_sp*/, CbFuncAck /*f_cbFuncTxAck*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

protected:
   //! class destructor
   ~udd_IDriverImpl() override
   {
   }
};

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_UDD_IDRIVERS_H_INCLUDED
