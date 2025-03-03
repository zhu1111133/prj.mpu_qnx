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
#ifndef IFAPPL_SUPERVISEDENTITYIFAPPL_HPP_INCLUDED
#define IFAPPL_SUPERVISEDENTITYIFAPPL_HPP_INCLUDED

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIf.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// @brief Supervised Entity Interface for Application (PHM shared library)
/// @details The SupervisedEntityIfAppl class provides methods to write/read information to the
/// data exchange between PHM deamon and Application, which are only required on Application side.
class SupervisedEntityIfAppl : public SupervisedEntityIf
{
public:
    /// @brief No Default Constructor.
    SupervisedEntityIfAppl() = delete;

    /// @brief No Copy Constructor
    SupervisedEntityIfAppl(const SupervisedEntityIfAppl&) = delete;
    /// @brief No Copy Assignment
    SupervisedEntityIfAppl& operator=(const SupervisedEntityIfAppl&) = delete;
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /// @brief Default Move Constructor
    SupervisedEntityIfAppl(SupervisedEntityIfAppl&&) = default;
    /// @brief No Move Assignment
    SupervisedEntityIfAppl& operator=(SupervisedEntityIfAppl&&) = delete;

    /// @brief Constructor
    /// @param [in] f_dataExchangeStartLocation_p   Pointer to shared memory of layout:
    ///                                             - SupervisedEntityHeader
    ///                                             - CheckpointRingBuffer[ringBufferSize] (dynamic size)
    /// @warning Please ensure that the pointer arguments passed to the constructor are always valid
    /// pointers, as the constructor doesn't check for null pointer access!
    explicit SupervisedEntityIfAppl(SupervisedEntityHeader* const f_dataExchangeStartLocation_p);

    /// @brief Default destructor
    ~SupervisedEntityIfAppl() override = default;

    /// @brief Report checkpoint
    /// @details A timestamp along with the f_checkpointId is entered into the checkpoint ring buffer.
    /// After writing the entries the write index will be incremented.
    /// @param [in] f_checkpointId  Checkpoint id to be entered along with the timestamp.
    /// @return bool                  Indication whether checkpoint reporting
    ///                               was successful or not.
    bool reportCheckpoint(const uint32_t f_checkpointId) const;

protected:
    /// @brief Check data exchange compatibility
    /// @details Check if the data structure used by the supervised entity interface (PHM library) is compatible
    /// with the one used by PHM daemon. The result of the check is updated in the member variable
    /// 'isDataExchangeCompatible'.
    /// For the compatibility check, the version information in the data structure
    /// 'VersionInfo' is used.
    void checkDataExchangeCompatibility(void);

private:
    /// Result of compatibility check between the data structures used by
    /// supervised entity interface (PHM library) and daemon
    bool isDataExchangeCompatible;
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
