//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "Logger.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

ara::log::Logger& bosch::vrte::dia::rb_diag_common::Logger::getLogger()
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static Logger loggerInstance {};

   return loggerInstance.Logger::m_rbdiagAraLogger;
}

}

} // namespace dia

} // namespace vrte

} // namespace bosch
