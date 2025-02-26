//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_LOGGER_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_LOGGER_H_

#include <ara/core/string_view.h>
#include <ara/log/logger.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

class Logger
{
public:
   static ara::log::Logger& getLogger();

private:
   Logger()
   {
   }

   Logger( const Logger& ) = delete;            // delete copy constructor

   Logger( Logger&& ) = delete;                 // delete move constructor

   Logger& operator=( const Logger& ) = delete; // delete copy assignment operator

   Logger& operator=( Logger&& ) = delete;      // delete move assignment operator

   ~Logger() = default;                         // default destructor

   ara::log::Logger& m_rbdiagAraLogger = ara::log::CreateLogger( ara::core::StringView( "#DIA" ), ara::core::StringView( "VRTE rb-diag (ara::diag)" ) );
};

} // namespace dia

} // namespace vrte

} // namespace bosch

}
#endif // include protection
