/*!
 * \file
 *
 * \brief      Default logger implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2023 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_AdapterLoggerDefault.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logFatal( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logError( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logWarning( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logMinimal( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logInfo( std::string const& ) const noexcept
{
}

void AdapterLoggerDefault::logDebug( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
