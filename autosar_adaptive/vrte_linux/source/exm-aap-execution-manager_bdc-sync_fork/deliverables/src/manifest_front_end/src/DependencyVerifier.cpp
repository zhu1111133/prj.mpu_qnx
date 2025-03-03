//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      DependencyVerifier.cpp
/// @brief     DependencyVerifier Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author

#include "mfe/DependencyVerifier.hpp"

namespace exm
{
namespace mfe
{
DependencyVerifier::DependencyVerifier(ldr::ILoaderRegistrar& mfe_):
        mfe(mfe_) {}

DependencyVerifier::~DependencyVerifier() {}

StdReturnType DependencyVerifier::Verify()
{
    // The algorithm here does a depth first traversal of the dependency graph.
    // The visit stack models the instances we saw as dependencies and still
    // need to traverse.
    utils::vector<ldr::InstanceIf*, utils::PROCESS_MAX> visitStack;

    // However since the visit stack is limited to only be able to store the
    // amount of instances we can have in total, we could theoretically overflow
    // the stack in cases such as this:
    //
    //      .----.----.
    //      |    |    |
    //      |    v    v
    // A    B    C    D
    // |    ^    ^    ^
    // |    |    |    |
    // '----'----'----'
    //
    // A depends on B, C and D and B depends on C and D. This makes it four
    // processes total, but 5 dependencies, as C and D are depended on multiple
    // times. This is why we introduce a bit map which we can use to tell if a
    // process has already been seen as a dependency and therefore we don't push
    // it into the visit stack. The visit stack can therefore only ever contain
    // each process once, meaning it will never overflow.

    // The algorithm itself starts the depth first traversal multiple times -
    // once for each instance. The instance we start the traversal with is
    // considered the root node.
    for (ldr::id_t rootId = 0; rootId < static_cast<ldr::id_t>(utils::PROCESS_MAX); rootId++)
    {
        utils::vector<bool, utils::PROCESS_MAX> visited;

        ldr::InstanceIf* const rootInst = mfe.GetAppInstanceById(rootId);

        // Not every instance in the array is actually used, so we skip the
        // unused ones.
        if (nullptr == rootInst)
        {
            // This line cannot be reached with the current implementation,
            // because the only way to get a nullptr from GetAppInstanceById
            // is to ask for an ID out of range, and this function does not do that.
            continue;
        }

        if (!rootInst->isInstalled())
        {
            continue;
        }

        // We reset the visit array, as it is only meaningful per traversal.
        for (size_t i = 0U; i < visited.capacity(); i++)
        {
            //Can call push_back as index is already within range
            (void)visited.try_push_back(false);
        }

        // We push the root node into the traversal stack, such that we can
        // start doing the depth first search.
        TRY(visitStack.try_push_back(rootInst));

        //rootId is by definition within the proper range
        visited[static_cast<uint32_t>(rootId)] = true;

        // We traverse until there is nothing else we can visit.
        while (!visitStack.empty())
        {
            TRY_MSG(DependencyTraversal(visitStack, visited, rootId), "DependencyTraversal() failed"); //PRQA S 4127 #No further check required for arguments with TRY statement
        }
    }

    // We didn't find any circles if we get here.
    return StdReturnType::OK;
}

StdReturnType DependencyVerifier::DependencyTraversal(utils::vector<ldr::InstanceIf*, utils::PROCESS_MAX> &visitStack, utils::vector<bool, utils::PROCESS_MAX> &visited, ldr::id_t const& rootId)
{
    // Visited nodes get removed from the top of the stack.
    ldr::InstanceIf& instance = *visitStack[visitStack.size() - 1U];

    visitStack.pop_back();

    // We populate the stack with all the dependencies of the visited
    // instance.

    uint32_t const depCount = instance.get_dependency_cnt();

    for (uint32_t depIdx = 0U; depIdx < depCount; depIdx++)
    {
        ldr::Dependency& dep = instance.get_dependency(depIdx);

        // If we notice that the dependency is the root node, we found a
        // circle and error out.
        ldr::id_t const depInstId = dep.get_id();
        if ((depInstId == rootId))
        {
            return StdReturnType::GENERAL_ERROR;
        }

        //Additional range check added to check proper vector access
        if ((depInstId < 0) || (depInstId >= static_cast<ldr::id_t>(utils::PROCESS_MAX)))
        {
            return StdReturnType::GENERAL_ERROR;
        }

        // This is where the deduplication happens. If we already looked
        // at an instance during the traversal, we shouldn't push it
        // again, as that could overflow the stack.
        if (!visited[static_cast<uint32_t>(depInstId)])
        {
            ldr::InstanceIf* const depInst = mfe.GetAppInstanceById(depInstId);

            // If we depend on an instance that doesn't exist, then
            // something is fundamentally broken.
            if (nullptr == depInst)
            {
                return StdReturnType::FATAL_ERROR;
            }

            if (!depInst->isInstalled())
            {
                return StdReturnType::FATAL_ERROR;
            }

            // Populate the stack with more instances to visit and mark
            // it as visited.
            TRY(visitStack.try_push_back(depInst));
            visited[static_cast<uint32_t>(depInstId)] = true;
        }
    }

    return StdReturnType::OK;
}
}
}
