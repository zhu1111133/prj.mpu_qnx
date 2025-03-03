/*!
 * \file
 *
 * \brief      MOCK for class ara::exec::ExecutionClient
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#ifndef _EXECUTION_CLIENT_H_INCLUDED
#define _EXECUTION_CLIENT_H_INCLUDED

#include "ara/exec/IExecutionClient.hpp"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/diag/diag_error_domain.h"
#include "ara/core/result.h"

namespace ara {

namespace exec {

/// @brief Class to implement operations on Execution Client.
class ExecutionClient
{
public:
   /// @brief Constructor that creates the Execution Client.
   /// @note Constructor for ExecutionClient which opens the Execution Management communication channel (e.g. POSIX FIFO) for reporting the Execution State. Each Process shall create an instance of this class to report its state
   ExecutionClient() noexcept
   {
   };

   /// @brief Destructor of the Execution Client instance.
   ~ExecutionClient() noexcept
   {
   };

   /// @brief Copy constructor
   ExecutionClient( const ExecutionClient& other );

   /// @brief Copy assignment operator
   ExecutionClient& operator=( const ExecutionClient& other );

   /// @brief Interface for a Process to report its internal state to Execution Management.
   /// @param state Value of the Execution State
   /// @returns An instance of ara::core::Result. The instance holds an ErrorCode containing either one of the specified errors or a void-value.
   /// @error ara::exec::ExecErrc::kGeneralError if some unspecified error occurred
   ara::core::Result<void> ReportExecutionState( ExecutionState state ) const noexcept
   {
      DIA_TR_INF( "Mock of ReportExecutionState called." );

      ++ExecutionClient::m_ReportExecutionStateWasCalled;
      m_LastExecutionState        = state;
      m_LastExecutionStateIsValid = true;

      if( m_ReportExecutionStateWillReturnError )
      {
         m_ReportExecutionStateReturnedError = true;

         return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
      }

      return ara::core::Result<void>();
   }

   static uint16_t       m_ReportExecutionStateWasCalled;
   static bool           m_LastExecutionStateIsValid;
   static ExecutionState m_LastExecutionState;
   static bool           m_ReportExecutionStateWillReturnError;
   static bool           m_ReportExecutionStateReturnedError;
};

} // namespace exec

} // namespace ara

#endif // _EXECUTION_CLIENT_H_INCLUDED
