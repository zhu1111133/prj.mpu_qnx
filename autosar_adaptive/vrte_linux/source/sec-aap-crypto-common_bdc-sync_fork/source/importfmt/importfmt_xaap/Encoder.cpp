#include "Encoder.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace encoder
{
bool Encode(const Format& fmt, std::uint8_t* outBuf, std::size_t outBufSize, size_t& encodingLength)
{
    if (fmt.encoding != Encoding::raw)
    {
        CLOG_ERROR("encoder supports only RAW encoded payload");
        return false;
    }
    if (fmt.payloadSize != fmt.contentProps.mObjectSize)
    {
        CLOG_ERROR("payloadSize and contentProps.mObjectSize do not match");
        return false;
    }

    der::Encoder encoder{outBuf, outBufSize};

    if (!encoder.SequenceBegin())
    {
        CLOG_ERROR("encode failed: sequence begin");
        return false;
    }

    der::Tag tag = der::kContextSpecificTag + 1U;
    if (!encoder.PutUnsignedInteger(tag, kImporterVersion))
    {
        CLOG_ERROR("encode failed: MetaVersion");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectUid.mGeneratorUid.mQwordMs))
    {
        CLOG_ERROR("encode failed: COIUD MS");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectUid.mGeneratorUid.mQwordLs))
    {
        CLOG_ERROR("encode failed: COIUD LS");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectUid.mVersionStamp))
    {
        CLOG_ERROR("encode failed: VersionStamp");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectSize))
    {
        CLOG_ERROR("encode failed: ObjectSize");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, static_cast<std::uint64_t>(fmt.contentProps.mObjectType)))
    {
        CLOG_ERROR("encode failed: ObjectType");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mAlgId))

    {
        CLOG_ERROR("encode failed: AlgId");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, static_cast<std::uint64_t>(fmt.contentProps.mContentAllowedUsage)))
    {
        CLOG_ERROR("encode failed: ContentAllowedUsage");
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, static_cast<std::uint64_t>(fmt.encoding)))
    {
        CLOG_ERROR("encode failed: ObjectEncoding");
        return false;
    }

    ++tag;
    if (!encoder.PutBoolean(tag, fmt.isSession))
    {
        CLOG_ERROR("encode failed: IsSession");
        return false;
    }

    ++tag;
    if (!encoder.PutOctetString(tag, fmt.payload, fmt.payloadSize))
    {
        CLOG_ERROR("encode failed: Object");
        return false;
    }

    if (!encoder.SequenceEnd())
    {
        CLOG_ERROR("encode failed: sequence end");
        return false;
    }

    encodingLength = encoder.Length();

    return true;
}

} // namespace encoder
} // namespace importfmt
} // namespace crypto
} // namespace svc
