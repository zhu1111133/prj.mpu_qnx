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

#ifndef SOMEIP_MESSAGE_COMPONENT_IMPL_H
#define SOMEIP_MESSAGE_COMPONENT_IMPL_H

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Message class used for methods used for sd message
 */
class message_sd_impl;
/**
 * \brief Message class used for methods used for implementation for message component
 */
class message_component_impl
{
public:
    /**
     * \brief Constructor
     */
    message_component_impl();
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    ~message_component_impl();
    // rule of five
    message_component_impl& operator=(const message_component_impl&) = delete;
    message_component_impl& operator=(message_component_impl&&) = delete;
    /**
     * \brief Sets Parent Message
     * \param[out] parent_message as message_sd_impl
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void set_parent_message(std::weak_ptr<message_sd_impl> parent_message);
    /**
     * \brief Gets Parent Message
     * \return parent message as message_sd_impl
     */
    std::weak_ptr<message_sd_impl> get_parent_message() const;

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    message_component_impl(const message_component_impl&) = default;
    message_component_impl(message_component_impl&&)      = default;

private:
    std::weak_ptr<message_sd_impl> m_parent_message{};
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
