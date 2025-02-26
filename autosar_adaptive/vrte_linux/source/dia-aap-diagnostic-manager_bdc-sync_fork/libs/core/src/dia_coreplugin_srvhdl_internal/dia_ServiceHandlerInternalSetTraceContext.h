/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerInternalSetTraceContext class,
 *             which provides a generic service handler to address the internal diagnostic Request to set trace context and level
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED
#define DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace srvhdl_internal {

constexpr uint8_t SERVICE_SUB_FUNC_LOGSTATE { 0x01U };     //!< SubfunctionID for LogState in the Message buffer
constexpr uint8_t SERVICE_SUB_FUNC_LOGLEVEL_SET { 0x02U }; //!< SubfunctionID for LogLevel in the Message buffer
constexpr uint8_t SERVICE_SUB_FUNC_LOGMODE { 0x03U };              //!< SubfunctionID for LogMode in the Message buffer
constexpr uint8_t SERVICE_SUB_FUNC_LOGTHREADINFO { 0x04U };        //!< SubfunctionID for log Thread Info
constexpr uint8_t SERVICE_SUB_FUNC_LOGLEVEL_GET { 0x05U }; //!< SubfunctionID for receiving the LogLevel

constexpr uint8_t TRACE_MODE_ON { 1U };
constexpr uint8_t TRACE_MODE_OFF { 0U };

class ServiceHandlerInternalSetTraceContext
   : public engine::ServiceHandlerUDS
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerInternalSetTraceContext );

   //! class constructor
   ServiceHandlerInternalSetTraceContext();

   //! class destructor
   ~ServiceHandlerInternalSetTraceContext() override;

   /**
    * \brief      handle the received request
    *
    *					Function recieves the message via the oDiagMsgBuffer and send it to the SA.
    *					A generic fault memory message function sends the message to the correct
    *					subfunction.
    *
    * \param[in]  void*     -
    * \param[in]  void*     -
    */
   void vProcessRequest( const std::vector<tArgsType>& f_vecArgs ) override;

private:
   void setLoggingMode();
   void setLogLevel();
   uint16_t getContextId();
};

} // namespace srvhdl_internal

} // namespace dia
#endif // DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED
