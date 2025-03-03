#ifndef PROFILE06_PROTECTOR_HPP
#define PROFILE06_PROTECTOR_HPP

#include "Profile06_Common.hpp"
#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile06
{
class Protector : public IE2EProtector, protected ProfileCommon
{
public:
    Protector(const ProfileConfig_06& cfg);

    std::size_t getE2EHeaderLength() override;
    ProtectStatus protect(uint8_t* buf,
                                  std::size_t len,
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

} // namespace profile06
} // namespace e2e
} // namespace com
#endif
