//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "message_component_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
message_component_impl::message_component_impl()
{
}

/**
 * \brief Destructor
 */
message_component_impl::~message_component_impl()
{
}

/**
 * \brief Sets Parent Message
 * \param[out] parent_message as message_sd_impl
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void message_component_impl::set_parent_message(std::weak_ptr<message_sd_impl> parent_message)
{
    m_parent_message = parent_message;
}

/**
 * \brief Gets Parent Message
 * \return parent message as message_sd_impl
 */
std::weak_ptr<message_sd_impl> message_component_impl::get_parent_message() const
{
    return m_parent_message;
}

} // namespace someip
} // namespace com
} // namespace ara
