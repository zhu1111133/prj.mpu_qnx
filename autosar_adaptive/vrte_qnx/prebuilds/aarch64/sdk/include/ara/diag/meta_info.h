// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------
#ifndef LIBS_RB_DIAG_INCLUDE_ARA_DIAG_META_INFO_H_INCLUDED
#define LIBS_RB_DIAG_INCLUDE_ARA_DIAG_META_INFO_H_INCLUDED

#include <ara/core/optional.h>
#include <ara/core/string_view.h>
#include <cstdint>

// forward declaration of MetaInfoType
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

struct MetaInfoType;

}

}

}

}

}

}

namespace ara {

namespace diag {

/**
 * @brief Metainfo interface
 *
 * @traceid{SWS_DM_00971}@tracestatus{draft}
 * @uptrace{RS_Diag_04170}
 */
class MetaInfo final
{
public:

   /**
    * @brief Constructor of MetaInfo cannot be used
    *
    * @traceid{SWS_DM_00972}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   MetaInfo() noexcept = delete;

   /**
    * @brief Copy Constructor of MetaInfo cannot be used
    *
    * @traceid{SWS_DM_00973}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   MetaInfo( const MetaInfo& ) = delete;

   /**
    * @brief Move Constructor of MetaInfo
    *
    * @traceid{SWS_DM_00974}@tracestatus{draft}
    * @param obj object to be moved
    * @uptrace{RS_Diag_04170}
    */
   MetaInfo( MetaInfo&& ) noexcept = delete;

   /**
    * @brief Copy Assignment Operator of MetaInfo cannot be used
    *
    * @traceid{SWS_DM_00975}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   MetaInfo& operator=( const MetaInfo& ) = delete;

   /**
    * @brief Move Assignment Operator of MetaInfo
    *
    * @traceid{SWS_DM_00976}@tracestatus{draft}
    * @param other MetaInfo instance
    * @return Reference to the current object
    * @uptrace{RS_Diag_04170}
    */
   MetaInfo& operator=( MetaInfo&& )& noexcept = delete;

   /**
    * @brief Definition of possible call context
    *
    * @traceid{SWS_DM_00977}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   enum class Context : std::uint32_t
   {
      kDiagnosticCommunication = 1U, ///< service request in DCM context
      kFaultMemory             = 2U, ///< for DIDs in Snapshots
      kDoIP                    = 3U  ///< for reading VIN
   };

   /**
    * @brief Constructor of MetaInfo
    *
    * ctor can only be used in the rbdiag lib as the MetaInfoType is only defined and known there
    * @param metaInfo ara::com meta info
    */
   MetaInfo( const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType& metaInfo );

   /**
    * @brief Retrieve the value for a specified key from MetaInfo.
    *
    * MetaInfo Key Mapping:
    * +-----------------+--------------------------+----------------------+---------------------------------------------------------------------------------------------+
    * | Key             | Context                  | String Format        | Description                                                                                 |
    * |-----------------|--------------------------|----------------------|---------------------------------------------------------------------------------------------+
    * | kSA             | kDiagnosticCommunication | [0-9A-F]{4}          | Adress from which the diagnostic request was sent.                                          |
    * | kTA             | kDiagnosticCommunication | [0-9A-F]{4}          | Address to which the diagnostic request has been sent.                                      |
    * | kTAType         | kDiagnosticCommunication | "PHYS" or "FUNC".    | Indicates physical or functional addressed request.                                         |
    * | kRequestHandle  | kDiagnosticCommunication | [0-9]{1,5}.          | Handle for the RequestHandle, identical for all API calls in the same diag. request context.|
    * | kLocalIP        | kDiagnosticCommunication | IPv4 or IPv6 address | IP address of the ECU on which the current request was received.                            |
    * | kLocalPort      | kDiagnosticCommunication | [0-9]{1,5}           | Port number on which the current request gets received.                                     |
    * | kRemoteIP       | kDiagnosticCommunication | IPv4 or IPv6 address | The remote IP address on which the current request gets received.                           |
    * | kRemotePort     | kDiagnosticCommunication | [0-9]{1,5}           | Port number on which the current request gets received.                                     |
    * | kDtc            | kFaultMemory             | [0-9A-F]{6}          | DTC number for which this interface is triggered.                                           |
    * +-----------------+--------------------------+----------------------+---------------------------------------------------------------------------------------------+
    *
    * @param key identifying the meta information value to retrieve.
    * @returns the value for the given key, if available.
    *
    * @traceid{SWS_DM_00978}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   ara::core::Optional<ara::core::StringView> GetValue( ara::core::StringView key ) const noexcept;

   /**
    * @brief Get the context of the invocation
    * @returns Returns the context.
    *
    * The context is defined by the enum class Context, which includes:
    * - kDiagnosticCommunication: Service request in DCM context.
    * - kFaultMemory: For DIDs in Snapshots.
    * - kDoIP: For reading VIN.
    *
    * @traceid{SWS_DM_00979}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   Context GetContext() const noexcept;

   /**
    * @brief Default destructor
    *
    * @traceid{SWS_DM_00980}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   ~MetaInfo() noexcept = default;

private:
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType& m_metaInfo;

   /**
    * @brief Get the TaType from MetaInfo
    *
    * @returns Returns either "PHYS" or "FUNC" for a valid TaType
    */
   ara::core::Optional<ara::core::StringView> GetTaType() const noexcept;

   /**
    * @brief Get the Tester Address from MetaInfo
    *
    * @returns Returns the tester source address when valid
    */
   ara::core::Optional<ara::core::StringView> GetTesterAddress() const noexcept;

   /**
    * @brief Get the Target Address from MetaInfo
    *
    * @returns Returns the target source address when valid
    */
   ara::core::Optional<ara::core::StringView> GetTargetAddress() const noexcept;

   /**
    * @brief Get the Request Handle from MetaInfo
    *
    * @returns Returns the Request Handle when valid
    */
   ara::core::Optional<ara::core::StringView> GetRequestHandle() const noexcept;

   /**
    * @brief Get the Local IP Address from MetaInfo
    *
    * @returns Returns the Local IP Address when valid
    */
   ara::core::Optional<ara::core::StringView> GetLocalIPAddress() const noexcept;

   /**
    * @brief Get the Local Port Number from MetaInfo
    *
    * @returns Returns the Local Port Number when valid
    */
   ara::core::Optional<ara::core::StringView> GetLocalPortNumber() const noexcept;

   /**
    * @brief Get the Remote IP Address from MetaInfo
    *
    * @returns Returns the Remote IP Address when valid
    */
   ara::core::Optional<ara::core::StringView> GetRemoteIPAddress() const noexcept;

   /**
    * @brief Get the Remote Port Number from MetaInfo
    *
    * @returns Returns the Remote Port Number when valid
    */
   ara::core::Optional<ara::core::StringView> GetRemotePortNumber() const noexcept;
};

}     //namespace diag

} //namespace ara

#endif // LIBS_RB_DIAG_INCLUDE_ARA_DIAG_META_INFO_H_INCLUDED
