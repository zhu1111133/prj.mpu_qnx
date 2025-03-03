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
    pem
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

static const std::uint32_t kImporterVersion = 0U;

} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
