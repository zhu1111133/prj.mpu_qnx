#ifndef PROFILE_DISABLED_CHECKER_HPP
#define PROFILE_DISABLED_CHECKER_HPP

#include "e2e/IE2EChecker.hpp"

namespace com
{
namespace e2e
{
namespace profile_disabled
{
class Checker : public IE2EChecker
{
public:
    Checker() = default;

    std::size_t getE2EHeaderLength() override;
    e2eResult check(const uint8_t* buffer,
                            std::size_t length,
                            const uint8_t* additionalHeader,
                            std::size_t additionalHeaderLength) override;
    e2eResult check(MessageType messageType,
                            MessageResult messageResult,
                            uint32_t counter,
                            const uint8_t* buffer,
                            std::size_t length) override;
    e2eResult check(MessageType messageType,
                            MessageResult messageResult,
                            uint32_t& dataId,
                            uint32_t& sourceId,
                            uint32_t& counter,
                            const uint8_t* buffer,
                            std::size_t length) override;
    void setOffset(uint32_t offset) override;
};

} // namespace profile_disabled
} // namespace e2e
} // namespace com

#endif
