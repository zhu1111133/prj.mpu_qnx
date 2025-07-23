// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/cfg/model/devices.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVICEFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVICEFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/memslots.h"
#include "ucm/lib/cfg/model/memslots_list.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class Device devices.h ucm/lib/cfg/model/devices.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class Device final
{
public:
    explicit Device(const UCMSFlatBuffer::Device& device) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Device(Device&&)      = default;
    Device(const Device&) = delete;

    Device& operator=(Device&&)      = delete;
    Device& operator=(const Device&) = delete;

    ~Device() = default;

    lib::err::Error parse() const noexcept;

    /// @brief Retrieves the identifier for the object
    /// @return The identifier as an integer
    int id() const noexcept;

    /// @brief Retrieves the type of the object
    /// @return A string view representing the type
    lib::fun::string_view type() const noexcept;

    /// @brief Retrieves the node associated with the object
    /// @return A string view representing the node
    lib::fun::string_view node() const noexcept;

    /// @brief Indicates whether exclusive I/O is enabled
    /// @return A boolean value: true if exclusive I/O is enabled, false otherwise
    bool exclusive_io() const noexcept;

    /// @brief Indicates whether synchronous I/O is enabled
    /// @return A boolean value: true if synchronous I/O is enabled, false otherwise
    bool sync_io() const noexcept;

    /// @brief Indicates whether I/O alignment is enabled
    /// @return A boolean value: true if I/O alignment is enabled, false otherwise
    bool align_io() const noexcept;

    /// @brief Indicates whether erasing is enabled
    /// @return A boolean value: true if erasing is enabled, false otherwise
    bool erase() const noexcept;

    /// @brief Retrieves the size of the object
    /// @return The size as an integer
    ssize_type size() const noexcept;

    /// @brief Retrieves the block size of the object
    /// @return The block size as an integer
    int block_size() const noexcept;

    /// @brief Retrieves the erase size of the object
    /// @return The erase size as an integer
    int erase_size() const noexcept;

    /// @brief Retrieves the address of the object
    /// @return The address as an integer
    ssize_type address() const noexcept;

private:
    const UCMSFlatBuffer::Device& device_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVICEFBS_H_
