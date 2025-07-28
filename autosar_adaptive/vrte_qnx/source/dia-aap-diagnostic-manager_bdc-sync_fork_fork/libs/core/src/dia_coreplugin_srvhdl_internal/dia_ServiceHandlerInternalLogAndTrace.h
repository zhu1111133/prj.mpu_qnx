/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerInternalLogAndTrace class,
 *             which provides a generic service handler to adjust log and trace behaviour of the
 *             uCore based application
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_LOG_AND_TRACE_H_INCLUDED
#define DIA_PLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_LOG_AND_TRACE_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace srvhdl_internal {

constexpr uint8_t SERVICE_SUB_FUNC_LOG_STATE_ONOFF { 0x01U };     //!< SubfunctionID for LogState in the Message buffer
constexpr uint8_t SERVICE_SUB_FUNC_LOG_LEVEL_SET { 0x02U };       //!< SubfunctionID for LogLevel in the Message buffer
constexpr uint8_t SERVICE_SUB_FUNC_LOG_LEVEL_GET { 0x05U };       //!< SubfunctionID for receiving the LogLevel
constexpr uint8_t SERVICE_SUB_FUNC_LOG_MODE_SET { 0x03U };        //!< SubfunctionID for LogMode in the Message buffer
constexpr uint8_t SERVICE_SUB_FUNC_LOG_THREADINFO_SHOW { 0x04U }; //!< SubfunctionID for log Thread Info
constexpr uint8_t SERVICE_SUB_FUNC_LOG_TAG_ADD { 0x06U };         //!< SubfunctionID for adding a special tag to the log output

constexpr uint8_t TRACE_MODE_ON { 1U };
constexpr uint8_t TRACE_MODE_OFF { 0U };

class ServiceHandlerInternalLogAndTrace
   : public engine::ServiceHandlerUDS
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerInternalLogAndTrace );

   //! class constructor
   ServiceHandlerInternalLogAndTrace();

   //! class destructor
   ~ServiceHandlerInternalLogAndTrace() override;

   /**
    * \brief handle the received request
    *
    *        Function receives the message via the oDiagMsgBuffer and sends it to the SA.
    *        A generic fault memory message function sends the message to the correct
    *        subfunction.
    *
    * \param[in] f_vecArgs -
    */
   void vProcessRequest( const std::vector<tArgsType>& f_vecArgs ) override;

private:
   void setLoggingMode();
   void setLogLevel();
   uint16_t getContextId();
};

} // namespace srvhdl_internal

} // namespace dia

#endif // DIA_PLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_LOG_AND_TRACE_H_INCLUDED
