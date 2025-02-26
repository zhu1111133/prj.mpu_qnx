#ifndef PROFILE_DISABLED_PROTECTOR_HPP
#define PROFILE_DISABLED_PROTECTOR_HPP

#include "e2e/IE2EProtector.hpp"

namespace com
{
namespace e2e
{
namespace profile_disabled
{
class Protector : public IE2EProtector
{
public:
    Protector() = default;

    std::size_t getE2EHeaderLength() override;
    ProtectStatus protect(uint8_t* buffer,
                                  std::size_t length,
                                  const uint8_t* additionalHeader,
                                  std::size_t additionalHeaderLength) override;
    ProtectStatus protect(MessageType messageType,
                                  MessageResult messageResult,
                                  uint32_t& counter,
                                  uint8_t* buffer,
                                  std::size_t length) override;
    ProtectStatus protect(MessageType messageType,
                                  MessageResult messageResult,
                                  uint32_t sourceId,
                                  uint32_t counter,
                                  uint8_t* buffer,
                                  std::size_t length) override;
    void setOffset(uint32_t offset) override;
};

} // namespace profile_disabled
} // namespace e2e
} // namespace com

#endif
