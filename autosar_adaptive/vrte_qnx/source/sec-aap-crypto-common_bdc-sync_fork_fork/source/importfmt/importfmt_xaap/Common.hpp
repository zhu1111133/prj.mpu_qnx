//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================

#ifndef _IMPORTFMT_COMMON_H_
#define _IMPORTFMT_COMMON_H_

#include "ara/crypto/keys/key_slot_content_props.h"
#include "der/Common.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
enum class Encoding : std::uint32_t
{
    raw = 0,
    der,
    pem,
    custom
};

struct Format
{
    ara::crypto::keys::KeySlotContentProps contentProps{};
    Encoding encoding{Encoding::raw};
    bool isSession{false};
    bool isExportable{false};
    const uint8_t* payload{nullptr};
    size_t payloadSize{0U};
};

static const std::uint32_t kImporterVersion{1U};
// coverity[autosar_cpp14_m3_4_1_violation] Kept here along with all consts
static const std::uint32_t kImporterVersion_legacy{0U};

} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
