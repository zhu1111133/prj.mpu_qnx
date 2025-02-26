//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      DependencyVerifier.cpp
/// @brief     DependencyVerifier Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#include "mfe/DependencyVerifier.hpp"

namespace exm
{
namespace mfe
{
DependencyVerifier::DependencyVerifier(ldr::ILoaderRegistrar& mfe_) : mfe(mfe_) {}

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

// We push the root node into the traversal stack, such that we can
// start doing the depth first search.

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        TRY(visitStack.try_push_back(rootInst));

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        // rootId is by definition within the proper range
        visited[static_cast<uint32_t>(rootId)] = true;

        // We traverse until there is nothing else we can visit.
        while (!visitStack.empty())
        {
            TRY_MSG(DependencyTraversal(visitStack, visited, rootId),
                    "DependencyTraversal() failed"); // PRQA S 4127 #No further check required for arguments with TRY statement
        }
    }

    // We didn't find any circles if we get here.
    log::Log(Severity::CT_DEBUG, "DependencyVerifier::Verify() - Succeeded: there are no circular dependencies");
    return StdReturnType::OK;
}

StdReturnType DependencyVerifier::DependencyTraversal(
        utils::vector<ldr::InstanceIf*, utils::PROCESS_MAX>& visitStack,
        utils::vector<bool, utils::PROCESS_MAX>& visited,
        ldr::id_t const& rootId)
{

    // Visited nodes get removed from the top of the stack.
    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that overflows do not occur.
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

        // Additional range check added to check proper vector access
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

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            TRY(visitStack.try_push_back(depInst));
            
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            visited[static_cast<uint32_t>(depInstId)] = true;
        }
    }

    return StdReturnType::OK;
}
} // namespace mfe
} // namespace exm
