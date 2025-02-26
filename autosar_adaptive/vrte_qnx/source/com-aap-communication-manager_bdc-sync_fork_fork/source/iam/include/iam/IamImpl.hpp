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

#ifndef COM_IAM_IAMIMPL_HPP
#define COM_IAM_IAMIMPL_HPP

#include "Iam.hpp"
#include "ara/iam/IamFactory.hpp"
#include "ara/iam/iam.hpp"

namespace com
{
/**
 * @brief IAM namespace.
 */
namespace iam
{
class IamImpl : public Iam
{
public:
    IamImpl() : Iam{}, grantRequestPIPC_{nullptr}, iamInitializedSuccessfully_{false}
    {
        auto& iamInstance{::ara::iam::GetIamInstance()};
        auto initResult{iamInstance.Init()};
        if (initResult.HasValue() && initResult.Value())
        {
            grantRequestPIPC_           = iamInstance.GenerateGrantRequestPIPC();
            iamInitializedSuccessfully_ = true;
        }
    }

    ~IamImpl() = default;

    /**
     * @brief Method used to check if an OfferService should be granted.
     *
     * @return true if the OfferService is allowed.
     */
    bool isOfferGranted(OfferGrantInfo grantInfo) const override
    {
        if (grantInfo.binding == NetworkBindingEnum::IPC)
        {
            if (!iamInitializedSuccessfully_)
            {
                return false;
            }

            // Call sec IAM
            return grantRequestPIPC_->IsGrantedOfferService(static_cast<uint64_t>(grantInfo.uid),
                                                            grantInfo.serviceId,
                                                            grantInfo.instanceId);
        }
        return true;
    }

    /**
     * @brief Method used to check if a FindService should be granted.
     *
     * @return true if the FindService is allowed.
     */
    bool isFindGranted(FindGrantInfo grantInfo) const override
    {
        if (grantInfo.binding == NetworkBindingEnum::IPC)
        {
            if (!iamInitializedSuccessfully_)
            {
                return false;
            }
            // Call sec IAM
            return grantRequestPIPC_->IsGrantedFindService(static_cast<uint64_t>(grantInfo.uid),
                                                           grantInfo.serviceId,
                                                           grantInfo.instanceId);
        }
        return true;
    }

    /**
     * @brief Method used to check if a Provider Component should be granted.
     *
     * @return true if the Provider Component is allowed.
     */
    bool isProviderComponentGranted(ComponentGrantInfo grantInfo) const override
    {
        if (grantInfo.binding == NetworkBindingEnum::IPC)
        {
            if (!iamInitializedSuccessfully_)
            {
                return false;
            }
            // Call sec IAM
        }
        return true;
    }

    /**
     * @brief Method used to check if a Required Component should be granted.
     *
     * @return true if the Required Component is allowed.
     */
    bool isRequiredComponentGranted(ComponentGrantInfo grantInfo) const override
    {
        if (grantInfo.binding == NetworkBindingEnum::IPC)
        {
            if (!iamInitializedSuccessfully_)
            {
                return false;
            }

            // Call sec IAM
            return grantRequestPIPC_->IsGrantedRequiredComponent(static_cast<uint64_t>(grantInfo.uid),
                                                                 grantInfo.serviceId,
                                                                 grantInfo.instanceId,
                                                                 grantInfo.componentId);
        }
        return true;
    }

private:
    /* @brief A shared pointer to the grant request for PIPC */
    std::shared_ptr<::ara::iam::grantrequest::IGrantRequest<uint64_t>> grantRequestPIPC_;

    /* @brief A flag indicating whether the iam initialization was successful */
    bool iamInitializedSuccessfully_;
};

} // namespace iam
} // namespace com

#endif
