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

#ifndef COM_IAM_IAM_HPP
#define COM_IAM_IAM_HPP

#include "IamTypes.hpp"

namespace com
{
namespace iam
{
/**
 * @brief IAM interface used for Grant checking.
 */
class Iam
{
public:
    /**
     * @brief Destroy the Iam object.
     */
    virtual ~Iam() = default;

    /**
     * @brief Method used to check if an OfferService should be granted.
     *
     * @return true if the OfferService is allowed.
     */
    virtual bool isOfferGranted(OfferGrantInfo grantInfo) const = 0;

    /**
     * @brief Method used to check if a FindService should be granted.
     *
     * @return true if the FindService is allowed.
     */
    virtual bool isFindGranted(FindGrantInfo grantInfo) const = 0;

    /**
     * @brief Method used to check if a Provider Component should be granted.
     *
     * @return true if the Provider Component is allowed.
     */
    virtual bool isProviderComponentGranted(ComponentGrantInfo grantInfo) const = 0;

    /**
     * @brief Method used to check if a Required Component should be granted.
     *
     * @return true if the Required Component is allowed.
     */
    virtual bool isRequiredComponentGranted(ComponentGrantInfo grantInfo) const = 0;
};
} // namespace iam
} // namespace com

#endif