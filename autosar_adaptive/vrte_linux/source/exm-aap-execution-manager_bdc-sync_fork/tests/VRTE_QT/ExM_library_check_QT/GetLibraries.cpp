//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       GetLibraries.cpp
/// @brief      Get access to the libraries of an executable.
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#include "GetLibraries.hpp"
#include "utils/Try.hpp"

#include <algorithm>
#include <string.h>
#include <unistd.h>
#include <spawn.h>
#include <fcntl.h>
#include <sys/wait.h>

namespace exm
{
namespace testing
{

/**
 * @brief Custom implementation of memrchr as apparently only memchr is in
 * POSIX. Searches for a needle in a range from end to start. Returns nullptr if
 * the needle was not found.
 *
 * @param s The text to search through.
 * @param c The character needle to search for.
 * @param n The length of the text.
 * @return char const* The pointer to the needle or nullptr if it was not found.
 */
static char const* my_memrchr(const char* const s, int c, size_t n)
{
    const char* end = s + n;
    while (end > s)
    {
        end -= 1;
        if (*end == c)
        {
            return end;
        }
    }
    return nullptr;
}

/**
 * @brief Access the text before the needle.
 *
 * @param text The text to search through.
 * @param end A pointer pointing behind the text.
 * @param needle The needle to search for.
 * @return char const* Returns a pointer to the new end.
 */
static char const* before(char const* const text, char const* const end, char const needle)
{
    const char* const new_end = static_cast<char const*>(memchr(text, needle, end - text));
    if (new_end != nullptr)
    {
        return new_end;
    }
    else
    {
        return end;
    }
}

/**
 * @brief Access the text after the needle.
 *
 * @param text The text to search through.
 * @param end A pointer pointing behind the text.
 * @param needle The needle to search for.
 * @return char const* Returns a pointer to the new beginning, starting with the
 * needle if it was found.
 */
static char const* after_last(char const* const text, char const* const end, char const needle)
{
    const char* const new_begin = my_memrchr(text, needle, end - text);
    if (new_begin != nullptr)
    {
        return new_begin + 1;
    }
    else
    {
        return text;
    }
}

/**
 * @brief Parses the output of ldd, storing the names of the libraries in the
 * vector provided.
 *
 * @param libs The vector to store the names of the libraries into.
 * @param text The textual output of ldd.
 * @param end A pointer pointing behind the end of the textual output of ldd.
 */
static void parse_output(std::vector<std::string>& libs, char const* text, char const* const end)
{
    while ((text = static_cast<char const*>(memchr(text, '\t', end - text))) != nullptr)
    {
        text += 1;

        // \t/path/to/some/library.so.1 => ...[multiple lines]...
        //   ^             ^      ^    ^                         ^
        //   |             |      |    |                         |
        //  text           |      |   end_of_dependency         end
        //         library_name   |
        //               end_of_library_name

        char const* const end_of_dependency = before(text, end, ' ');
        char const* const library_name = after_last(text, end_of_dependency, '/');
        char const* const end_of_library_name = before(library_name, end_of_dependency, '.');

        libs.emplace_back(library_name, end_of_library_name - library_name);

        text = end_of_dependency;
    }
}

/**
 * @brief Reads a whole pipe into the buffer provided. The buffer is not going
 * to be null terminated.
 *
 * @param buf The buffer to write the contents into.
 * @param pipe The pipe to read from.
 * @return StdReturnType
 * @retval OK Success
 * @retval GENERAL_ERROR Error
 */
static StdReturnType read_to_end(std::vector<char>& buf, int const pipe)
{
    size_t bytes_read = 0;
    buf.clear();

    while (true)
    {
        if (bytes_read == buf.size())
        {
            buf.resize(buf.size() + 256);
        }
        ssize_t const inc = read(pipe, &buf[bytes_read], buf.size() - bytes_read);
        if (inc < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (inc == 0)
        {
            buf.resize(bytes_read);
            return StdReturnType::OK;
        }
        bytes_read += inc;
    }
}

/**
 * @brief Accesses the names of the libraries for the executable provided.
 *
 * @param libraries The vector to write the names of the libraries of the
 * executable into.
 * @param executable The path to the executable to read the libraries from.
 * @return StdReturnType
 * @retval OK Success
 * @retval GENERAL_ERROR Error
 */
StdReturnType LibrariesFor(std::vector<std::string>& libraries, std::string executable)
{
    char ldd[] = "/proc/boot/ldd";

    posix_spawn_file_actions_t file_actions;
    if (posix_spawn_file_actions_init(&file_actions) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    int captured_stdout[2];
    if (pipe(captured_stdout) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // We pipe stderr to /dev/null as otherwise we might see errors such as
    // libExMConfig.so not being found. We intentionally don't want to have
    // libExMConfig.so as ldd shows recursive dependencies.
    int stderr_pipe = open("/dev/null", O_WRONLY);
    if (stderr_pipe == -1)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (posix_spawn_file_actions_addclose(&file_actions, captured_stdout[0]) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (posix_spawn_file_actions_adddup2(&file_actions, captured_stdout[1], STDOUT_FILENO) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (posix_spawn_file_actions_adddup2(&file_actions, stderr_pipe, STDERR_FILENO) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    pid_t child_pid;
    char* const child_argv[] = { ldd, &executable.front(), nullptr };

    if (posix_spawnp(&child_pid, executable.c_str(), &file_actions, nullptr, child_argv, environ) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (close(stderr_pipe) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (close(captured_stdout[1]) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    std::vector<char> buf;
    TRY(read_to_end(buf, captured_stdout[0]));

    if (close(captured_stdout[0]) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    parse_output(libraries, &buf[0], &buf[0] + buf.size());

    return StdReturnType::OK;
}

} // namespace testing
} // namespace exm
