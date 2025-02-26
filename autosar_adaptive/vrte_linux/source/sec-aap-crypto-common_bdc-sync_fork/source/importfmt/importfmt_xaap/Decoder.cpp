#include "Decoder.hpp"

#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
Decoder::Decoder(const std::uint8_t* in, std::size_t inSize): m_derDecoder(in, inSize)
{
}

bool Decoder::Decode(Format& fmt)
{
    if (!parseRootSequenceTag())
    {
        CLOG_ERROR("Error Decoding ImportFormat: Root Sequence Tag");
        return false;
    }
    std::uint64_t metaDataVersion;
    if (!parseUnsignedIntegerWithApplicationTag(metaDataVersion))
    {
        CLOG_ERROR("Error Decoding ImportFormat: MetaVersion");
        return false;
    }
    if (metaDataVersion != kImporterVersion)
    {
        CLOG_ERROR("Error Decoding ImportFormat: MetaDataVersion does not match decoder");
        return false;
    }

    std::uint64_t couidMs;
    if (!parseUnsignedIntegerWithApplicationTag(couidMs))
    {
        CLOG_ERROR("Error Decoding ImportFormat: COUID MS");
        return false;
    }
    std::uint64_t couidLs;
    if (!parseUnsignedIntegerWithApplicationTag(couidLs))
    {
        CLOG_ERROR("Error Decoding ImportFormat: COUID LS");
        return false;
    }
    std::uint64_t couidVersion;
    if (!parseUnsignedIntegerWithApplicationTag(couidVersion))
    {
        CLOG_ERROR("Error Decoding ImportFormat: COUID VersionStamp");
        return false;
    }
    std::uint64_t objectSize;
    if (!parseUnsignedIntegerWithApplicationTag(objectSize))
    {
        CLOG_ERROR("Error Decoding ImportFormat: ObjectSize");
        return false;
    }
    std::uint64_t cryptoObjectType;
    if (!parseUnsignedIntegerWithApplicationTag(cryptoObjectType))
    {
        CLOG_ERROR("Error Decoding ImportFormat: ObjectType");
        return false;
    }
    std::uint64_t algId;
    if (!parseUnsignedIntegerWithApplicationTag(algId))
    {
        CLOG_ERROR("Error Decoding ImportFormat: AlgId");
        return false;
    }
    std::uint64_t allowedUsage;
    if (!parseUnsignedIntegerWithApplicationTag(allowedUsage))
    {
        CLOG_ERROR("Error Decoding ImportFormat: AllowedUsage");
        return false;
    }
    std::uint64_t encoding;
    if (!parseUnsignedIntegerWithApplicationTag(encoding))
    {
        CLOG_ERROR("Error Decoding ImportFormat: Payload Encoding");
        return false;
    }
    bool sessionFlag;
    if (!parseBooleanWithApplicationTag(sessionFlag))
    {
        CLOG_ERROR("Error Decoding ImportFormat: Sesion Flag");
        return false;
    }

    if (static_cast<Encoding>(encoding) != Encoding::raw)
    {
        CLOG_ERROR(
            "Error Decoding ImportFormat: Decoder supports only RAW encoded payload, but imported "
            "payload is not RAW");
        return false;
    }
    if (static_cast<ara::crypto::CryptoObjectType>(cryptoObjectType) ==
        ara::crypto::CryptoObjectType::kUndefined)
    {
        CLOG_ERROR(
            "Error Decoding ImportFormat: CryptoObject with CryptoObjectType::kUndefined cannot be "
            "decoded");
        return false;
    }
    if (objectSize == 0U)
    {
        CLOG_ERROR("Error Decoding ImportFormat: CryptoObject with ObjectSize of 0");
        return false;
    }

    size_t payloadSize = 0U;
    const std::uint8_t* payload = nullptr;
    if (!parseOctetStringWithApplicationTag(payload, payloadSize))
    {
        CLOG_ERROR("Error Decoding ImportFormat: Payload");
        return false;
    }
    if (payloadSize != objectSize)
    {
        CLOG_ERROR(
            "Error Decoding ImportFormat: PayloadSize(%zu) and ObjectSize(%zu) do not match. This "
            "is mandatory for RAW encoded payloads",
            payloadSize,
            objectSize);
        return false;
    }

    fmt.isSession = sessionFlag;
    // TODO: For import PublicObject, we currently set exportable to true. Here some clarity may
    // come with new AR versions. Exportable will maybe part of the AllowedUsage flags in next
    // AR releases
    fmt.isExportable = true;

    fmt.contentProps.mObjectUid.mVersionStamp = couidVersion;
    fmt.contentProps.mObjectUid.mGeneratorUid.mQwordMs = couidMs;
    fmt.contentProps.mObjectUid.mGeneratorUid.mQwordLs = couidLs;
    fmt.contentProps.mAlgId = algId;
    fmt.contentProps.mObjectSize = objectSize;
    fmt.contentProps.mContentAllowedUsage =
        static_cast<decltype(fmt.contentProps.mContentAllowedUsage)>(allowedUsage);
    fmt.contentProps.mObjectType = static_cast<ara::crypto::CryptoObjectType>(cryptoObjectType);

    fmt.encoding = static_cast<decltype(fmt.encoding)>(encoding);
    fmt.payload = payload;
    fmt.payloadSize = payloadSize;

    return true;
}

bool Decoder::parseUnsignedIntegerWithApplicationTag(std::uint64_t& value)
{
    if (!m_derDecoder.expectTag(m_tagCounter))
    {
        return false;
    }
    if (!m_derDecoder.getUnsignedInteger(value))
    {
        CLOG_ERROR("failed to get value");
        return false;
    }
    ++m_tagCounter;
    return true;
}

bool Decoder::parseBooleanWithApplicationTag(bool& value)
{
    if (!m_derDecoder.expectTag(m_tagCounter))
    {
        return false;
    }
    if (!m_derDecoder.getBoolean(value))
    {
        CLOG_ERROR("failed to get value");
        return false;
    }
    ++m_tagCounter;
    return true;
}

bool Decoder::parseOctetStringWithApplicationTag(const std::uint8_t*& payloadPointer,
                                                 std::size_t& payloadSize)
{
    if (!m_derDecoder.expectTag(m_tagCounter))
    {
        return false;
    }
    if (!m_derDecoder.getOctetString(payloadPointer, payloadSize))
    {
        CLOG_ERROR("failed to get value");
        return false;
    }
    ++m_tagCounter;
    return true;
}

bool Decoder::parseRootSequenceTag()
{
    if (!m_derDecoder.expectTag(der::kSequenceTag))
    {
        return false;
    }

    size_t sequenceSize;
    if (!m_derDecoder.getLength(sequenceSize))
    {
        return false;
    }

    static_cast<void>(sequenceSize);

    return true;
}

} // namespace importfmt
} // namespace crypto
} // namespace svc
