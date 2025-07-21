//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2020-2025 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SERIALIZER_ISERIALIZER_HPP
#define COM_SERIALIZER_ISERIALIZER_HPP

#include <limits>

namespace com
{
namespace serializer
{
template<typename SampleType_T>
class ISerializer
{
protected:
    /** @brief Default constructor. */
    ISerializer() = default;

public:
    /** @brief Copy constructor not allowed. */
    ISerializer(const ISerializer&) = delete;

    /** @brief Move constructor not allowed. */
    ISerializer(ISerializer&&) = delete;

    /** \brief Virtual destructor required to allow deleting via the interface */
    virtual ~ISerializer() = default;

    /** @brief Copy assignment operator not allowed. */
    ISerializer& operator=(const ISerializer&) = delete;

    /** @brief Move assignment operator not allowed. */
    ISerializer& operator=(ISerializer&&) = delete;

    // In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    virtual uint32_t computeSerializedSize(const SampleType_T* objectp)
        = 0;


#ifdef __CTC__
/* RULECHECKER_comment(1:0, 5:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION \
    By providing this default implementation, existing code that derives from ISerializer can continue \
    to function without modification. The default behavior ensures that TLV-related methods do not \
    impact existing serialization processes if they are not needed.
#pragma CTC SKIP
#endif
    /**
     * @brief Additional method to support objects witch have a TLV tag
     *
     * @todo Move implementation into a class inheriting from the interface or try to get rid of this overload altogether
     */
    virtual uint32_t computeSerializedSizeTlv(const SampleType_T*, uint8_t&)
    {
        return std::numeric_limits<uint32_t>::max();
    };
#ifdef __CTC__
#pragma CTC ENDSKIP
#endif

#ifdef __CTC__
/* RULECHECKER_comment(1:0, 5:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION \
    By providing this default implementation, existing code that derives from ISerializer can continue \
    to function without modification. The default behavior ensures that TLV-related methods do not \
    impact existing serialization processes if they are not needed.
#pragma CTC SKIP
#endif
    /**
     * @brief Additional method to support objects witch have a TLV tag
     *
     * @todo Move implementation into a class inheriting from the interface.
     */
    virtual uint32_t computeSerializedSizeTlv(const SampleType_T* objectp)
    {
        uint8_t lengthFieldSizeOut{};
        return computeSerializedSizeTlv(objectp, lengthFieldSizeOut);
    };
#ifdef __CTC__
#pragma CTC ENDSKIP
#endif

    // In order to serialize we have to know where to put the serialized data, how much data can be written there and what
    // to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    virtual bool serialize(uint8_t* targetbuffer,
                           uint32_t maxsize,
                           const SampleType_T* objectp)
        = 0;

#ifdef __CTC__
/* RULECHECKER_comment(1:0, 5:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION \
    By providing this default implementation, existing code that derives from ISerializer can continue \
    to function without modification. The default behavior ensures that TLV-related methods do not \
    impact existing serialization processes if they are not needed.
#pragma CTC SKIP
#endif
    /**
     * @brief Additional method to support objects witch have a TLV tag
     *
     * @todo Move implementation into a class inheriting from the interface.
     */
    virtual bool serializeTlv(uint8_t*, uint32_t, const SampleType_T*)
    {
        return false;
    }
#ifdef __CTC__
#pragma CTC ENDSKIP
#endif
};

} /* namespace serializer */
} /* namespace com */

#endif // COM_SERIALIZER_ISERIALIZER_HPP
