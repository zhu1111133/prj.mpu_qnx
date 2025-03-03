/*!
 * \file
 *
 * \brief      Engineering extensions
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ENGINEERING_H_INCLUDED
#define DIA_UCORE_ENGINEERING_H_INCLUDED

// project headers
#include "dia_core.h"
#include "dia_Event.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

//! Returns true if f_event_sp is an EngineeringEvent.
//!
//! \param[in] f_event_sp -- Event we want to check
//!
//! \return True if f_event_sp is an engineering event, otherwise false.
extern bool isEngineeringEvent( std::shared_ptr<Event> f_event_sp );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ENGINEERING_H_INCLUDED
