//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      SkeletonFactory.hpp
/// @brief     Implementation of a Factory for Skeleton objects
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP
#define COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP

#include "com/Types.hpp"

// Dependent includes of the old factory
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"

namespace com
{
namespace service_deployment
{
inline namespace stub
{
class SkeletonFactoryStub
{
public:
    template<typename... TArgs>
    SkeletonFactoryStub(TArgs&&...)
    {
    }

    template<typename... TArgs>
    void createObjects(TArgs&&...)
    {
    }
};

template<NetworkBindingEnum NetworkBinding>
class SkeletonFactory;

template<>
class SkeletonFactory<NetworkBindingEnum::IPC> : public SkeletonFactoryStub
{
public:
    using SkeletonFactoryStub::SkeletonFactoryStub;
};

template<>
class SkeletonFactory<NetworkBindingEnum::SOME_IP> : public SkeletonFactoryStub
{
public:
    using SkeletonFactoryStub::SkeletonFactoryStub;
};

} // namespace stub
} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP
