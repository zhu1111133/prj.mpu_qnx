#ifndef PROFILE_11_PROTECTOR_HPP
#define PROFILE_11_PROTECTOR_HPP

#include "Profile11_Common.hpp"

namespace com
{
namespace e2e
{
namespace profile11
{
class Protector : public IE2EProtector, protected ProfileCommon
{
public:
    Protector(const ProfileConfig_11& profileConfig);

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

} // namespace profile11
} // namespace e2e
} // namespace com

#endif
