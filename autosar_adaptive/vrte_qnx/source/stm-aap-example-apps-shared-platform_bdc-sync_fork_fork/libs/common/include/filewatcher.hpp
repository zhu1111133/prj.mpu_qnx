//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      filewatcher.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#ifndef FILEWATCHER_HPP_INCLUDED
#define FILEWATCHER_HPP_INCLUDED

#include <functional>
#include <string>
#include <thread>

class CFileWatcher
{
public:
    typedef std::function<void(const std::string&)> callback_t;

    /// @brief Constructor
    ///
    /// The file will be created in c_namedPipesDir + "/" + f_filename
    ///
    /// @param f_filename       Name of the named pipe to create (basename)
    CFileWatcher(const std::string& f_filename);
    ~CFileWatcher();

    void start(callback_t f_callback);
    void stop();

private:
    void thread(callback_t f_callback);

    // Path to watched file.
    std::string m_filepath;

    // File watcher thread.
    std::thread m_thread;

    // Pipe used to send stop signal to thread.
    int m_pipe[2];
};

#endif  // FILEWATCHER_HPP_INCLUDED
