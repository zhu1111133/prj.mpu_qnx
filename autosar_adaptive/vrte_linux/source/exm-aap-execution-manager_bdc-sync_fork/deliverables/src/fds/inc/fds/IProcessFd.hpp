//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   IProcessFd.hpp
/// @brief  Definition of class IProcessFd
//=============================================================================

#ifndef _FDS_IPROCESSFD_HPP_
#define _FDS_IPROCESSFD_HPP_

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FileDesc.hpp"
#include "utils/IMutex.hpp"


namespace exm {
namespace fds {

    /// @brief Container for the close file action of a Process
    struct CloseFileAction
    {
        FileDesc* fds;           ///< Pointer to a file descriptor array
        uint32_t n_of_fds;  ///< Size of the file descriptor array
    };

    /// @brief class definition IProcessFd. This is the interface between PRD and FDS.
    class IProcessFd
    {
        public:
            virtual ~IProcessFd() {} // Not covered: Deleting destructors of pure virtual base classes can not be called.

            // rule of five
            IProcessFd() = default;
            IProcessFd(const IProcessFd&) = delete;
            IProcessFd(IProcessFd&&) = delete;
            IProcessFd& operator=(const IProcessFd&) = delete;
            IProcessFd&& operator=(IProcessFd&&) = delete;

            /// @brief Locks the FDS
            /// @return  StdReturnType
            /// @retval  OK Success, else an error occured
            virtual StdReturnType LockServer() = 0;

            /// @brief Releases the FDS
            /// @return  StdReturnType
            /// @retval  OK Success, else an error occured
            virtual StdReturnType ReleaseServer() = 0;

            /// @brief  Get the FDS lock variable
            /// @return FDS lock variable
            virtual utils::IMutex& getServerGuard() = 0;

            /// @brief Get the file descriptor information for a Process
            /// @param[in]  appId Process for which we need the file descriptor info.
            /// @param[out] envVarList Buffer of char* that the FDS will fill. This contains the envp needed by the user.
            /// @param[in]  envVarListMax Max size of the fdList buffer
            /// @param[out] close_file_action Where to store the file actions
            /// @return  StdReturnType::OK for success, else an error occurred
            virtual StdReturnType GetProcessFd( AppInstId appId, char** const envVarList, uint32_t envVarListMax, CloseFileAction& close_file_action ) = 0;
    };

}
}

#endif
