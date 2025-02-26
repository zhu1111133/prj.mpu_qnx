#ifndef _IMPORTFMT_DER_DECODER_H_
#define _IMPORTFMT_DER_DECODER_H_

#include <cstddef>
#include <cstdint>

#include "Common.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
class Decoder
{
public:
    Decoder(const std::uint8_t* in, std::size_t inSize);

    bool getUnsignedInteger(std::uint64_t& value);
    bool getBoolean(bool& value);
    bool getOctetString(const std::uint8_t*& addr, size_t& size);
    bool expectTag(Tag expectedTag);
    bool getLength(std::size_t& outLength);
    bool skip(std::size_t bytesToSkip);

private:
    Tag getTag();
    bool checkValidReadOffset() const;

    const std::uint8_t* m_inData;
    const std::size_t m_inDataSize;
    std::size_t m_readOffset = 0U;
};

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
