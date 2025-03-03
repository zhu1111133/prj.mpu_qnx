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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_LOGGER_DEFAULT_H_INCLUDED
#define DIA_UCORE_ADAPTER_LOGGER_DEFAULT_H_INCLUDED
// project headers
#include <dia_Logger.h>
#include <dia_AdapterLogger.h>

// 3rd library headers

// C++ standard library headers
#include <string>


namespace dia {

namespace ukernel {

class AdapterLoggerDefault
   : public AdapterLogger
{
public:
   AdapterLoggerDefault() = delete;

   AdapterLoggerDefault( std::string const& f_str )
      : Object(),
        AdapterLogger( f_str )
   {
   }

   ~AdapterLoggerDefault() noexcept override
   {
   }

   //! Log a Fatal message
   //!
   //! \param[in] f_str -- Log message
   //!
   void logFatal( std::string const& f_str ) const noexcept override;

   //! Log a Error message
   //!
   //! \param[in] f_str -- Log message
   //!
   void logError( std::string const& f_str ) const noexcept override;

   //! Log a Warning message
   //!
   //! \param[in] f_str -- Log message
   //!
   void logWarning( std::string const& f_str ) const noexcept override;

   //! Log a Minimal message
   //!
   //! \param[in] f_str -- Log message
   //!
   void logMinimal( std::string const& f_str ) const noexcept override;

   //! Log a Info message
   //!
   //! \param[in] f_str -- Log message
   //!
   void logInfo( std::string const& f_str ) const noexcept override;

   //! Log a Debug message
   //!
   //! \param[in] f_str -- Log message
   //!
   void logDebug( std::string const& f_str ) const noexcept override;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ADAPTER_LOGGER_DEFAULT_H_INCLUDED
