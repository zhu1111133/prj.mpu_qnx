#ifndef CONFIG_READER_H_INCLUDED
#define CONFIG_READER_H_INCLUDED

#include <LogManager.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
enum class EErrorCode : uint8_t
{
    ok = 0x00U,         ///< The config file is valid and can be opened, or can be loaded.
    cannotOpen,         ///< The config file cannot be opened.
    cannotStartParsing, ///< Cannot start parsing.
    invalidFormat,      ///< The config file is in invalid format.
};

} // namespace nm

#endif