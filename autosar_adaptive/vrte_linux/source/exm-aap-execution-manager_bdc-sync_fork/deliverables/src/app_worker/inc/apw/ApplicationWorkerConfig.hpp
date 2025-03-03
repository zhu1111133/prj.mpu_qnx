//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationWorkerConfig.hpp
/// @brief       ApplicationWorker configuration
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess


#ifndef APPLICATIONWORKERCONFIG_HPP_
#define APPLICATIONWORKERCONFIG_HPP_

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm {
namespace apw {

    static constexpr uint32_t MAX_APP_WORKER_REQUESTS = utils::PROCESS_MAX;        ///< Max number of supported worker requests
    static constexpr uint32_t WAIT_FOR_NEW_DATA_TIMEOUT = utils::SYSCALL_TIMEOUT;  ///< Timeout value of the NotificationChannel read, in millisecond

}
}

#endif // APPLICATIONLAUNCHER_HPP_
