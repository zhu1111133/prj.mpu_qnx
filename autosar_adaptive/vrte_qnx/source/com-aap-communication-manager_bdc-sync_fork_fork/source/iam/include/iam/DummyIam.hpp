//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_IAM_DUMMYIAM_HPP
#define COM_IAM_DUMMYIAM_HPP

#include "Iam.hpp"

namespace com
{
namespace iam
{
/**
 * @brief Dummy implementation of Iam interface. All methods returns True.
 */
class DummyIam : public Iam
{
public:
    ~DummyIam() = default;

    /**
     * @brief Dummy implementation that always returns True.
     */
    bool isOfferGranted(OfferGrantInfo) const override
    {
        return true;
    }

    /**
     * @brief Dummy implementation that always returns True.
     */
    bool isFindGranted(FindGrantInfo) const override
    {
        return true;
    }

    /**
     * @brief Dummy implementation that always returns True.
     */
    bool isProviderComponentGranted(ComponentGrantInfo) const override
    {
        return true;
    }

    /**
     * @brief Dummy implementation that always returns True.
     */
    bool isRequiredComponentGranted(ComponentGrantInfo) const override
    {
        return true;
    }
};
} // namespace iam
} // namespace com

#endif