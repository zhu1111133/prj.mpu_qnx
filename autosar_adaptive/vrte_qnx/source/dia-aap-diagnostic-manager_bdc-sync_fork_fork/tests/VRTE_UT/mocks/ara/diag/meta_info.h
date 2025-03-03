//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ARA_DIAG_META_INFO_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ARA_DIAG_META_INFO_H_INCLUDED

#include <ara/core/optional.h>
#include <ara/core/string_view.h>
#include <cstdint>
#include <gmock/gmock.h>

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
   MetaInfo() = default; // For easier mocking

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
   MetaInfo( const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType& )
   {
   }

   /**
    * @brief Get the metainfo value for a given key
    *
    * @param key identification of value to be returned
    * @returns Returns value for the given key.
    *
    * @traceid{SWS_DM_00978}@tracestatus{draft}
    * @uptrace{RS_Diag_04170}
    */
   MOCK_METHOD( ara::core::Optional<ara::core::StringView>, GetValue, ( ara::core::StringView key ), ( const noexcept ) );

   /**
    * @brief Get the context of the invocation
    * @returns Returns the context.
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
};

}     //namespace diag

} //namespace ara


#endif // TESTS_VRTE_UT_MOCKS_ARA_DIAG_META_INFO_H_INCLUDED
