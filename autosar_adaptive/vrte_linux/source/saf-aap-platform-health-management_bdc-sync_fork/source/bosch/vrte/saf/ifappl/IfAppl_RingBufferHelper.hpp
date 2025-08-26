//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef IFAPPL_RINGBUFFERHELPER_HPP_INCLUDED
#define IFAPPL_RINGBUFFERHELPER_HPP_INCLUDED

#include <cstdint>

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// @brief Ring Buffer Helper
/// @details Helps to perform basic calculations on a RingBufferInfo type
/// e.g. increment index, calculate index difference.
/// The RingBufferInfo is intended to be stored outside of the class.
class RingBufferHelper
{
public:
    /// @brief No Default Constructor
    RingBufferHelper() = delete;

    /// @brief Constructor
    /// @param [in]  f_ringBufferInfo_r     Reference of RingBufferInfo type
    /// @note The size of the RingBuffer will be initialized with the value
    /// available in f_ringBufferInfo_r
    explicit RingBufferHelper(RingBufferInfo& f_ringBufferInfo_r);

    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 5, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 3, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    RingBufferHelper(RingBufferHelper&&) = default;

    /// @brief Default Destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    virtual ~RingBufferHelper() = default;

    /// @brief No Copy Constructor
    RingBufferHelper(const RingBufferHelper&) = delete;
    /// @brief No Copy Assignment
    RingBufferHelper& operator=(const RingBufferHelper&) = delete;
    /// @brief No Move Assignment
    RingBufferHelper& operator=(RingBufferHelper&&) = delete;

    /// @brief Set ring buffer size
    /// @details Set ring buffer size (i.e. max allowed number of checkpoint
    /// reporting upto the next cycle of PHM daemon) in RingBufferInfo type which is
    /// stored in the IPC channel (e.g., shared memory) and also in this class's
    /// member 'size'
    /// @param [in]  f_size                 Ring buffer size
    void setSize(const uint16_t f_size);

    /// @brief Get ring buffer size
    /// @return uint16_t                    Ring buffer size (internal size variable)
    uint16_t getSize(void) const;

    /// @brief Get ring buffer read index
    /// @return uint16_t                    Ring buffer read index
    uint16_t getReadIndex(void) const;

    /// @brief Get ring buffer write index
    /// @return uint16_t                    Ring buffer write index
    uint16_t getWriteIndex(void) const;

    /// @brief Get ring buffer index decrement
    /// @param [in]  f_index                A valid index between 0 and ring buffer size
    /// @return uint16_t                    Decremented ring buffer index
    ///                                     (leaps to ring buffer size-1 in case of call with 0).
    uint16_t getIndexDecrement(const uint16_t f_index) const;

    /// @brief Get ring buffer index increment
    /// @param [in]  f_startIndex           A valid index between 0 and ring buffer size
    /// @param [in]  f_endIndex             A valid index between 0 and ring buffer size
    /// @return uint16_t                    Difference between end index and start index
    uint16_t getIndexDifference(const uint16_t f_startIndex, const uint16_t f_endIndex) const;

    /// @brief Increment ring buffer read index by 1
    void incrementReadIndex(void);

    /// @brief Increment ring buffer write index by 1
    void incrementWriteIndex(void) const;

    /// @brief Set overflow flag to indicate possible Shared memory overflow
    void setOverflowIndication(void) const;

    /// @brief Get overflow flag to check if there is a possible Shared memory overflow
    bool getOverflowIndication(void) const;

    /// @brief Initialize the contents of RingBufferInfo type (with default values)
    void initialize(void) const;

protected:
    /// @brief Get ring buffer index increment
    /// @param [in]  f_index                A valid index between 0 and ring buffer size
    /// @return uint16_t                    Incremented ring buffer index
    ///                                     (leaps to 0 in case of call with ring buffer size-1).
    uint16_t getIndexIncrement(const uint16_t f_index) const;

private:
    /// Allowed number of Checkpoint reports in the shared memory
    /// upto the next cycle of PHM daemon.
    /// NOTE: Ideally, the values of the below 'size' variable and the 'size' variable
    /// in RingBufferInfo type should be the same, however, in case the application
    /// accidentally over-writes the content of RingBufferInfo.size, then PHM daemon would
    /// still have the original size of the Ring Buffer available in the internal variable
    /// 'size'.
    uint16_t size;

    /// Index of the Checkpoint ring buffer from where last
    /// checkpoint info was read
    uint16_t readIndex;

    /// Reference to the RingBufferInfo type
    RingBufferInfo& sharedBufferInfo_r;
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
