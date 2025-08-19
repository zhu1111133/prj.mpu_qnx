//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================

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
        LOG_ERROR << "Error Decoding ImportFormat: Root Sequence Tag";
        return false;
    }
    if (!parseMetaDataVersion())
    {
        return false;
    }
    if (!parseObjectUid(fmt))
    {
        return false;
    }
    if (!parseObjectSize(fmt))
    {
        return false;
    }
    if (!parseObjectType(fmt))
    {
        return false;
    }
    if (!parseAlgId(fmt))
    {
        return false;
    }
    if (!parseAllowedUsage(fmt))
    {
        return false;
    }
    if (!parseEncoding(fmt))
    {
        return false;
    }
    if (!parseSessionFlag(fmt))
    {
        return false;
    }
    if (!parsePayload(fmt))
    {
        return false;
    }

    // TODO: For import PublicObject, we currently set exportable to true. Here some clarity may
    // come with new AR versions. Exportable will maybe part of the AllowedUsage flags in next
    // AR releases
    fmt.isExportable = true;

    return true;
}

bool Decoder::parseMetaDataVersion()
{
    std::uint64_t metaDataVersion{};
    if (!parseUnsignedIntegerWithApplicationTag(metaDataVersion))
    {
        LOG_ERROR << "Error Decoding ImportFormat: MetaVersion";
        return false;
    }
    // Currently importfmt support both metadataversion 0 and 1
    if ((metaDataVersion != kImporterVersion) && (metaDataVersion != kImporterVersion_legacy))
    {
        LOG_ERROR << "Error Decoding ImportFormat: MetaDataVersion does not match decoder";
        return false;
    }
    return true;
}

bool Decoder::parseObjectUid(Format& fmt)
{
    if (!parseUnsignedIntegerWithApplicationTag(fmt.contentProps.mObjectUid.mGeneratorUid.mQwordMs))
    {
        LOG_ERROR << "Error Decoding ImportFormat: COUID MS";
        return false;
    }
    if (!parseUnsignedIntegerWithApplicationTag(fmt.contentProps.mObjectUid.mGeneratorUid.mQwordLs))
    {
        LOG_ERROR << "Error Decoding ImportFormat: COUID LS";
        return false;
    }
    if (!parseUnsignedIntegerWithApplicationTag(fmt.contentProps.mObjectUid.mVersionStamp))
    {
        LOG_ERROR << "Error Decoding ImportFormat: COUID VersionStamp";
        return false;
    }
    return true;
}

bool Decoder::parseObjectSize(Format& fmt)
{
    if (!parseUnsignedIntegerWithApplicationTag(fmt.contentProps.mObjectSize))
    {
        LOG_ERROR << "Error Decoding ImportFormat: ObjectSize";
        return false;
    }
    // The user input mObjectSize will be unused and will be reserved for future use
    // mObjectSize will be same as payloadsize
    // if (fmt.contentProps.mObjectSize == 0U)
    //{
    //    LOG_ERROR << "Error Decoding ImportFormat: CryptoObject with ObjectSize of 0";
    //    return false;
    //}
    return true;
}

bool Decoder::parseObjectType(Format& fmt)
{
    std::uint64_t cryptoObjectType{};
    if (!parseUnsignedIntegerWithApplicationTag(cryptoObjectType))
    {
        LOG_ERROR << "Error Decoding ImportFormat: ObjectType";
        return false;
    }
    fmt.contentProps.mObjectType = static_cast<ara::crypto::CryptoObjectType>(cryptoObjectType);
    if (fmt.contentProps.mObjectType == ara::crypto::CryptoObjectType::kUndefined)
    {
        LOG_ERROR << "Error Decoding ImportFormat: CryptoObject with CryptoObjectType::kUndefined "
                     "cannot be decoded";
        return false;
    }
    return true;
}

bool Decoder::parseAlgId(Format& fmt)
{
    if (!parseUnsignedIntegerWithApplicationTag(fmt.contentProps.mAlgId))
    {
        LOG_ERROR << "Error Decoding ImportFormat: AlgId";
        return false;
    }
    return true;
}

bool Decoder::parseAllowedUsage(Format& fmt)
{
    std::uint64_t contentAllowedUsage{};
    if (!parseUnsignedIntegerWithApplicationTag(contentAllowedUsage))
    {
        LOG_ERROR << "Error Decoding ImportFormat: AllowedUsage";
        return false;
    }
    // clang-format off
    // Converting "static_cast<ara::crypto::AllowedUsageFlags>(contentAllowedUsage)" from "64-bit unsigned long" to "32-bit unsigned int" may lead to data loss
    // coverity[autosar_cpp14_a4_7_1_violation] -> Not an issue since AllowedUsageFlags is always 32 bits
    fmt.contentProps.mContentAllowedUsage = static_cast<ara::crypto::AllowedUsageFlags>(contentAllowedUsage);
    // clang-format on
    return true;
}

bool Decoder::parseEncoding(Format& fmt)
{
    std::uint64_t encoding{};
    if (!parseUnsignedIntegerWithApplicationTag(encoding))
    {
        LOG_ERROR << "Error Decoding ImportFormat: Payload Encoding";
        return false;
    }

    fmt.encoding = static_cast<Encoding>(encoding);
    if (fmt.encoding > Encoding::custom)
    {
        LOG_ERROR << "Error Decoding ImportFormat: Decoder supports only RAW, DER, PEM and custom "
                     "encoded payload, but imported payload ("
                  << static_cast<std::uint32_t>(fmt.encoding) << ") is not RAW, DER, PEM or custom";
        return false;
    }
    return true;
}

bool Decoder::parseSessionFlag(Format& fmt)
{
    if (!parseBooleanWithApplicationTag(fmt.isSession))
    {
        LOG_ERROR << "Error Decoding ImportFormat: Sesion Flag";
        return false;
    }
    return true;
}

bool Decoder::parsePayload(Format& fmt)
{
    if (!parseOctetStringWithApplicationTag(fmt.payload, fmt.payloadSize))
    {
        LOG_ERROR << "Error Decoding ImportFormat: Payload";
        return false;
    }
    // The user input mObjectSize will be unused and will be reserved for future use
    // mObjectSize will be same as payloadsize
    // if (fmt.payloadSize != fmt.contentProps.mObjectSize)
    //{
    //    LOG_ERROR << "Error Decoding ImportFormat: PayloadSize(" << fmt.payloadSize
    //              << ") and ObjectSize(" << fmt.contentProps.mObjectSize
    //              << ") do not match. This is mandatory for RAW encoded payloads";
    //    return false;
    //}
    if (fmt.payloadSize == 0U)
    {
        LOG_ERROR << "Error Decoding ImportFormat: CryptoObject with PayloadSize of 0";
        return false;
    }
    fmt.contentProps.mObjectSize = fmt.payloadSize;
    return true;
}

bool Decoder::parseUnsignedIntegerWithApplicationTag(std::uint64_t& value)
{
    if (!m_derDecoder.expectTag(m_tagCounter))
    {
        LOG_ERROR << "failed to get tag in parseUnsignedIntegerWithApplicationTag expectTag";
        return false;
    }
    if (!m_derDecoder.getUnsignedInteger(value))
    {
        LOG_ERROR
            << "failed to get value in parseUnsignedIntegerWithApplicationTag getUnsignedInteger";
        return false;
    }
    ++m_tagCounter;
    return true;
}

bool Decoder::parseBooleanWithApplicationTag(bool& value)
{
    if (!m_derDecoder.expectTag(m_tagCounter))
    {
        LOG_ERROR << "parseBoolean : expectTag failed";
        return false;
    }
    if (!m_derDecoder.getBoolean(value))
    {
        LOG_ERROR << "failed to get value";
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
        LOG_ERROR << "parseOctetString : expectTag failed";
        return false;
    }
    if (!m_derDecoder.getOctetString(payloadPointer, payloadSize))
    {
        LOG_ERROR << "failed to get value";
        return false;
    }
    ++m_tagCounter;
    return true;
}

bool Decoder::parseRootSequenceTag()
{
    if (!m_derDecoder.expectTag(asn1::tag::kSequence))
    {
        LOG_ERROR << "failed expect tag";
        return false;
    }

    size_t sequenceSize{};
    if (!m_derDecoder.getLength(sequenceSize))
    {
        LOG_ERROR << "failed to get length";
        return false;
    }

    static_cast<void>(sequenceSize);

    return true;
}

} // namespace importfmt
} // namespace crypto
} // namespace svc
