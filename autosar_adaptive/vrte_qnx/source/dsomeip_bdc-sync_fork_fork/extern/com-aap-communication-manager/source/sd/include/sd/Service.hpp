//===============================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================


#ifndef COM_SD_SERVICE_HPP
#define COM_SD_SERVICE_HPP

#include "SecondLevelRegistry.hpp"
#include "com/Config.hpp"
#include "com/Types.hpp"
#include "config/Common.hpp"
#include "config/Service.hpp"
#include "config/ipc/Service.hpp"
#include "config/someip/Service.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Take over the config namespace.
 *
 * Both namespaces are closely related, because we handle config-related data in sd.
 */
using namespace com::config;

using RequiredVersionedInstanceIdContainer   = ara::core::Vector<config::RequiredVersionedInstanceId>;
using VersionedInstanceIdArray               = std::array<config::VersionedInstanceId, COM_MAX_SD_INSTANCES>;
using SomeIpRequiredServiceInstanceContainer = Vector<const com::config::someip::RequiredServiceInstance*>;
using IpcRequiredServiceInstanceContainer    = Vector<const com::config::ipc::RequiredServiceInstance*>;

/**
 * @brief Identifier for a triggered FindService request.
 *
 * This identifier is needed to later cancel the FindService request.
 */
// clang-format off
/* RULECHECKER_comment(2, 65, check_union, "Union used for achieving desired behaviour.", true); */
// clang-format on
union FindServiceId
{
    // clang-format off
    /* RULECHECKER_comment(4, 1, check_union_object, "Union used for achieving desired behaviour.", true); */
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "Not possible to initialize multiple union types.", true); */
    // clang-format on
    /** @brief Default constructor. */
    FindServiceId() = default;

    // clang-format off
    /* RULECHECKER_comment(3, 3, check_incomplete_data_member_construction, "Not possible to initialize multiple union types.", true); */
    // clang-format on
    /** @brief Constructor with an uint16. */
    constexpr FindServiceId(uint16_t id) : fullId{id}
    {
    }

    /** @brief Smaller than Operator. */
    // clang-format off
    /* RULECHECKER_comment(2, 4, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    bool operator<(FindServiceId other) const
    {
        return fullId < other.fullId;
    }

    /** @brief Comparison Operator. */
    // clang-format off
    /* RULECHECKER_comment(2, 4, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    bool operator==(FindServiceId other) const
    {
        return fullId == other.fullId;
    }

    // this is also added because now the constructor is marked as explicit. Thus, to get rid of the warnings at build
    // time saying that the comparison is not possible.
    // clang-format off
    /* RULECHECKER_comment(2, 4, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    bool operator!=(FindServiceId other) const
    {
        return fullId != other.fullId;
    }

    /** @brief Conversion to uint16 Operator. */
    // clang-format off
    /* RULECHECKER_comment(2, 4, check_union_object, "Union is used for achieving desired behavior.", true) */
    // clang-format on
    explicit operator uint16_t() const
    {
        return fullId;
    }

    /** @brief FindServiceId is the index of one of the 2 server registries + a prefix for which of the 2 registries. */
    // coverity[autosar_cpp14_m3_4_1_violation] Declared and used here for ease of readability and maintainability
    struct Fields
    {
        uint16_t idx : 15;
        uint16_t allInstanceRequester : 1;
    } fields;
    /** @brief The complete find service id. */
    uint16_t fullId;
};

/** @brief Value of an invalid find service id. */
// clang-format off
/* RULECHECKER_comment(2, 1, check_union_object, "Union used for achieving desired behaviour.", true); */
// clang-format on
static constexpr FindServiceId INVALID_FINDSERVICE_ID{0xFFFFU};

} // namespace sd
} // namespace com

#endif // COM_SD_SERVICE_HPP
