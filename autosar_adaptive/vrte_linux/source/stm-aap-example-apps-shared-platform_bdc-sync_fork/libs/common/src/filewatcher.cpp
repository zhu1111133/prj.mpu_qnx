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
/// @file      filewatcher.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "filewatcher.hpp"
#include "constants.hpp"
#include "logging.hpp"

#include <algorithm>  // std::max()

#include <cstring>       // std::strerrror()
#include <fcntl.h>       // open()
#include <sys/select.h>  // select()
#include <sys/stat.h>    // mkfifo()
#include <sys/types.h>   // mkfifo()
#include <unistd.h>      // pipe(), read(), write()

CFileWatcher::CFileWatcher(const std::string& f_filepath)
    : m_filepath(c_namedPipesDir + f_filepath)
{
    // cleanup the tmp file
    std::remove(m_filepath.c_str());

    if (0 != ::pipe(m_pipe))
    {
        LOG_FATAL() << "Failed to create internal pipe";
        std::exit(EXIT_FAILURE);
    }

    LOG_DEBUG() << "Installing FileWatcher: " << quote(m_filepath);
    if (0 != ::mkfifo(m_filepath.c_str(), 0666))
    {
        LOG_ERROR() << "Failed to create named pipe in " << quote(m_filepath) << ": " << std::strerror(errno)
                    << " (errno: " << errno << ")";
        std::exit(EXIT_FAILURE);
    }
}

CFileWatcher::~CFileWatcher()
{
    stop();
    std::remove(m_filepath.c_str());
}

void CFileWatcher::start(callback_t f_callback)
{
    m_thread = std::thread(std::bind(&CFileWatcher::thread, this, f_callback));
}

void CFileWatcher::stop()
{
    if (m_thread.joinable())
    {
        LOG_DEBUG() << "Stop monitor: " << quote(m_filepath);

        // It does not matter which value we send to the thread.
        // It will abort as soon as it receives anything.
        int signal = 42;
        if (-1 == ::write(m_pipe[1], &signal, sizeof(signal)))
        {
            LOG_ERROR() << "Failed to write: " << std::strerror(errno);
        }

        m_thread.join();
    }
}

void CFileWatcher::thread(callback_t f_callback)
{
    int pipe_fd = ::open(m_filepath.c_str(), O_RDWR);
    if (-1 == pipe_fd)
    {
        LOG_ERROR() << "Failed to open " << m_filepath << ": " << std::strerror(errno);
    }
    else
    {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(pipe_fd, &rfds);
        FD_SET(m_pipe[0], &rfds);
        auto maxfd = std::max(pipe_fd, m_pipe[0]);

        bool stop{false};
        while (!stop)
        {
            switch (::select(maxfd + 1, &rfds, nullptr, nullptr, nullptr))
            {
            case 0:
            {
                // timeout, no data
            }
            break;
            case -1:
            {
                // If we received a signal, we simply continue.
                if (errno != EINTR)
                {
                    // Otherwise we abort, as we cannot recover.
                    LOG_ERROR() << "select() failed: " << std::strerror(errno);
                    stop = true;
                }
            }
            break;
            default:
            {
                if (FD_ISSET(pipe_fd, &rfds))
                {
                    // read one line
                    bool        read_failed{false};
                    std::string content;
                    char        buf{0};
                    while (buf != '\n')
                    {
                        if (-1 == ::read(pipe_fd, &buf, sizeof(char)))
                        {
                            LOG_ERROR() << "read() failed: " << std::strerror(errno);
                            read_failed = true;
                            break;
                        }

                        if (buf != '\n')
                        {
                            content += buf;
                        }
                    }

                    if (!read_failed)
                    {
                        LOG_INFO() << "Read " << quote(content) << " from " << m_filepath;
                        f_callback(content);
                    }
                }

                if (FD_ISSET(m_pipe[0], &rfds))
                {
                    LOG_INFO() << "Stop filewatcher thread";
                    stop = true;
                }
            }
            break;
            }
        }
    }
}
