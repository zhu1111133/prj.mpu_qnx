//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 Robert-Bosch-GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/mocks/flatcfg/flatcfg/flatcfg.h
/// @brief
/// @copyright    Robert-Bosch-GmbH and ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef FLATCFG_H
#define FLATCFG_H

#include "flatcfg/flatcfg_error.h"

#include "flatbuffers/vrte.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include <ara/core/string_view.h>
#include "ara/core/vector.h"
#pragma GCC diagnostic pop

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <mutex>

#include "ucm/mock/sequence.h"

namespace flatcfg {

/////////////
/// @brief   FlatCfg provides access to the configuration data of an application
/// @details FlatCfg manages the access to the configuration of the using application (= where this lib is included)
///          FlatCfg ensures that the parts of configuration are only accessible by the application/libs that are
///          allowed to access it.
///          The configuration data itself is stored as Flatbuffers which have to be handled by the application/libs.
class FlatCfg : virtual protected bosch::vrte::ucm::mock::Sequence
{
public:
    /// @brief     Constructor
    /// @details   Default constructor is not allowed as the FC-name is needed
    FlatCfg() = delete;

    /// @brief     Constructor
    /// @details   Constructor for the FlatCfg class
    /// @param[in] fcInfo FC Information from FlatBuffers generated header
    template <typename T>
    FlatCfg(const flatbuffers::vrte::FcBase<T>&) noexcept
    {}

    /// @brief     Destructor
    virtual ~FlatCfg()                 = default;

    /// @brief     Copying of FlatCfg objects is not allowed
    FlatCfg(const FlatCfg& obj)        = delete;
    FlatCfg& operator=(const FlatCfg&) = delete;

    /// @brief     Move semantics, deleted because we have a mutex as a member
    FlatCfg(FlatCfg&& obj)             = delete;
    FlatCfg& operator=(FlatCfg&&)      = delete;

    /// @brief     Returns the available SWClusters for the requested FC
    /// @details   getSwClusterList searches the configuration path for the application
    ///            and returns all SWClusters for the requested fc.
    /// @return    Names of the SWClusters that are available for the fc,
    ///            error if more than one process is configured in the configuration path.
    virtual ara::core::Result<ara::core::Vector<ara::core::String>>
    getSwClusterList(void) noexcept
    {
        return pop<ara::core::Result<ara::core::Vector<ara::core::String>>>();
    }

    /// @brief     Load
    /// @param[in] SwCluster to load
    /// @details   Allocate memory and load the config file for the requested SWCluster
    ///            Memory is allocated and client have to take care about releasing when not needed
    /// @return    Shared pointer to FlatBuffer, error when file can't be loaded
    virtual ara::core::Result<std::shared_ptr<void>> load(
        const ara::core::String&) noexcept
    {
        return pop<ara::core::Result<std::shared_ptr<void>>>();
    }
};

}  // namespace flatcfg

#endif /* FLATCFG_H */
