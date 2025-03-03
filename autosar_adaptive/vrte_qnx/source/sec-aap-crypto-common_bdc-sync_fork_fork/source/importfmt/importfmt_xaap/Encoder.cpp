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
// clang-format off
// RULECHECKER_comment(3, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// RULECHECKER_comment(2, 1, check_max_instructions, "the method Encode does a single thing and it is not logic to break it", true)
// clang-format on
bool Encode(const Format& fmt, ara::core::Span<uint8_t> outBuf, size_t& encodingLength)
{
    if (fmt.encoding > Encoding::custom)
    {
        LOG_ERROR << "encoder supports only RAW, DER, PEM and custom encoded payload";
        return false;
    }
    // The user input mObjectSize will be unused and will be reserved for future use
    // mObjectSize will be same as payloadsize
    // if (fmt.payloadSize != fmt.contentProps.mObjectSize)
    //{
    //    LOG_ERROR << "payloadSize and contentProps.mObjectSize do not match";
    //    return false;
    //}

    der::Encoder encoder{outBuf};

    if (!encoder.SequenceBegin())
    {
        LOG_ERROR << "encode failed: sequence begin";
        return false;
    }

    asn1::Tag tag{asn1::tag::kClassContextSpecific + 1U};
    // Currently ExportObject supports only metaDataVersion 1
    if (!encoder.PutUnsignedInteger(tag, kImporterVersion))
    {
        LOG_ERROR << "encode failed: MetaVersion";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectUid.mGeneratorUid.mQwordMs))
    {
        LOG_ERROR << "encode failed: COIUD MS";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectUid.mGeneratorUid.mQwordLs))
    {
        LOG_ERROR << "encode failed: COIUD LS";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectUid.mVersionStamp))
    {
        LOG_ERROR << "encode failed: VersionStamp";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mObjectSize))
    {
        LOG_ERROR << "encode failed: ObjectSize";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, static_cast<std::uint64_t>(fmt.contentProps.mObjectType)))
    {
        LOG_ERROR << "encode failed: ObjectType";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, fmt.contentProps.mAlgId))

    {
        LOG_ERROR << "encode failed: AlgId";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(
            tag,
            static_cast<std::uint64_t>(fmt.contentProps.mContentAllowedUsage)))
    {
        LOG_ERROR << "encode failed: ContentAllowedUsage";
        return false;
    }

    ++tag;
    if (!encoder.PutUnsignedInteger(tag, static_cast<std::uint64_t>(fmt.encoding)))
    {
        LOG_ERROR << "encode failed: ObjectEncoding";
        return false;
    }

    ++tag;
    if (!encoder.PutBoolean(tag, fmt.isSession))
    {
        LOG_ERROR << "encode failed: IsSession";
        return false;
    }

    ++tag;
    if (!encoder.PutOctetString(tag, {fmt.payload, fmt.payloadSize}))
    {
        LOG_ERROR << "encode failed: Object";
        return false;
    }

    if (!encoder.SequenceEnd())
    {
        LOG_ERROR << "encode failed: sequence end";
        return false;
    }

    encodingLength = encoder.Length();

    return true;
}

} // namespace encoder
} // namespace importfmt
} // namespace crypto
} // namespace svc
