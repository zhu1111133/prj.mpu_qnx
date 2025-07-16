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

#ifndef COM_SERIALIZER_IDESERIALIZER_HPP
#define COM_SERIALIZER_IDESERIALIZER_HPP

#include <cstdint>

namespace com
{
namespace serializer
{
template<typename SampleType_T>
class IDeserializer
{
protected:
    /** @brief Default constructor. */
    IDeserializer() = default;

public:
    /** @brief Copy constructor not allowed. */
    IDeserializer(const IDeserializer&) = delete;

    /** @brief Move constructor not allowed. */
    IDeserializer(IDeserializer&&) = delete;

    /** \brief Virtual destructor required to allow deleting via the interface */
    virtual ~IDeserializer() = default;

    /** @brief Copy assignment operator not allowed. */
    IDeserializer& operator=(const IDeserializer&) = delete;

    /** @brief Move assignment operator not allowed. */
    IDeserializer& operator=(IDeserializer&&) = delete;

    // In order to deserialize we have to know where to put the deserialized object and how much data can be read from
    // which buffer the return value is the success of the deserialization (true = success, false = something went
    // wrong) additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    virtual bool deserialize(const uint8_t* receivebuffer,
                             uint32_t length,
                             SampleType_T* objectp,
                             uint32_t& readbytes)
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
    // RULECHECKER_comment(1, 5, check_max_parameters, "Parameters cannot be grouped together.", true);
    virtual bool deserializeTlv(const uint8_t*,
                                uint32_t,
                                SampleType_T*,
                                uint32_t&,
                                uint8_t)
    {
        return false;
    }
#ifdef __CTC__
#pragma CTC ENDSKIP
#endif
};

} // namespace serializer
} // namespace com

#endif // COM_SERIALIZER_IDESERIALIZER_HPP
