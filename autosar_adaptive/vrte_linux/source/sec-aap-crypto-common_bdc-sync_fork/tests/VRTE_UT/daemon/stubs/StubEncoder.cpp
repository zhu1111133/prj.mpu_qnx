#include "importfmt_xaap/Encoder.hpp"

#include "MockEncoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace encoder
{
namespace test
{
MockEncoder* p_mockEncoder;
} // namespace test

bool Encode(const Format& fmt, std::uint8_t* outBuf, std::size_t outBufSize, size_t& encodingLength)
{
    if (test::p_mockEncoder)
    {
        return test::p_mockEncoder->Encode(fmt, outBuf, outBufSize, encodingLength);
    }

    return false;
}

} // namespace encoder
} // namespace importfmt
} // namespace crypto
} // namespace svc
