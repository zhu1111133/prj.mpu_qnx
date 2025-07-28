#include "MockDerEncoder.hpp"
#include "importfmt_xaap/der/Encoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
namespace ut
{
MockDerEncoder* p_mockDerEncoder;
}

Encoder::Encoder(std::uint8_t* outBuf, std::size_t outBufSize): mOutBufSize{outBufSize} {};

bool Encoder::SequenceBegin()
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->SequenceBegin();
    }
    return false;
}

bool Encoder::SequenceEnd()
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->SequenceEnd();
    }
    return false;
}
bool Encoder::PutUnsignedInteger(Tag tag, std::uint64_t value)
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->PutUnsignedInteger(tag, value);
    }
    return false;
}

bool Encoder::PutBoolean(Tag tag, bool value)
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->PutBoolean(tag, value);
    }
    return false;
}

bool Encoder::PutOctetString(Tag tag, const std::uint8_t* value, std::size_t size)
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->PutOctetString(tag, value, size);
    }
    return false;
}

std::size_t Encoder::Length() const
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->Length();
    }
    return false;
}

void Encoder::Reset()
{
    ut::p_mockDerEncoder->Reset();
}

bool Encoder::putLength(std::size_t length)
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->putLength(length);
    }
    return false;
}

bool Encoder::putLongLength(size_t& pos, size_t length) const
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->putLongLength(pos, length);
    }
    return false;
}

bool Encoder::checkSpace(size_t needed) const
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->checkSpace(needed);
    }
    return false;
}

bool Encoder::checkOffset(size_t offset) const
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->checkOffset(offset);
    }
    return false;
}

bool Encoder::put(size_t& pos, uint8_t v) const
{
    if (ut::p_mockDerEncoder)
    {
        return ut::p_mockDerEncoder->put(pos, v);
    }
    return false;
}

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
