//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ERBDIAGERRC_TEMP_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ERBDIAGERRC_TEMP_H_

#include <cstdint>
#include <array>
#include <cstddef>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

constexpr static const std::array<const char*, 16> ERbDiagErrcMessages {
   { "kAlreadyOffered",
     "kConfigurationMismatch",
     "kDebouncingConfigurationInconsistent",
     "kReportIgnored",
     "kInvalidArgument",
     "kNotOffered",
     "kGenericError",
     "kNoSuchDTC",
     "kBusy",
     "kFailed",
     "kMemoryError",
     "kWrongDtc",
     "kRejected",
     "kResetTypeNotSupported",
     "kRequestFailed",
     "kCustomResetTypeNotSupported"
   }
};

enum class ERbDiagErrc : std::int32_t
{
   kNoError                             = 0,
   kAlreadyOffered                      = 101, ///< The service is already offered
   kConfigurationMismatch               = 102, ///< monitor configuration does not match dext
   kDebouncingConfigurationInconsistent = 103, ///< monitor debouncing configuration invalid, e.g. passed threshold larger than failed threshold...
   kReportIgnored                       = 104, ///< Enable Conditions disabled, OC not started, ...
   kInvalidArgument                     = 105, ///< e.g. kPreFailed with internal debouncing
   kNotOffered                          = 106, ///< Offer not called before reporting
   kGenericError                        = 107, ///< generic issue, e.g. connection to DM lost
   kNoSuchDTC                           = 108, ///< No DTC available.
   kBusy                                = 109, ///< Interface is busy with processing.
   kFailed                              = 110, ///< Failed to process.
   kMemoryError                         = 111, ///< A memory error occurred during processing.
   kWrongDtc                            = 112, ///< A wrong DTC number was requested.
   kRejected                            = 113, ///< Requested operation was rejected due to StateManagements/machines internal state.
   kResetTypeNotSupported               = 114, ///< The requested Diagnostic reset type is not supported by the Diagnostic Address instance.
   kRequestFailed                       = 115, ///< Diagnostic request could not be performed successfully.
   kCustomResetTypeNotSupported         = 116  ///< The requested Diagnostic custom reset type is not supported by the Diagnostic Address instance.
};

inline const char* Message_ERbDiagErrc( ERbDiagErrc code )
{
   constexpr size_t ENUM_DIAG_ERRC_OFFSET { 101U };

   if( code == ERbDiagErrc::kNoError )
   {
      static constexpr char DIAG_NO_ERR_MSG[] { "kNoError" };

      return DIAG_NO_ERR_MSG;
   }

   static constexpr char DIAG_ARG_NOT_SUPPORTED_MSG[] { "Argument_not_supported" };

   if( static_cast<std::size_t>( code ) < ENUM_DIAG_ERRC_OFFSET )
   {
      return DIAG_ARG_NOT_SUPPORTED_MSG;
   }

   std::size_t messageIndex { static_cast<std::size_t>( code ) - ENUM_DIAG_ERRC_OFFSET };

   if( messageIndex >= ERbDiagErrcMessages.size() )
   {
      return DIAG_ARG_NOT_SUPPORTED_MSG;
   }

   return ERbDiagErrcMessages[messageIndex];
}

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
