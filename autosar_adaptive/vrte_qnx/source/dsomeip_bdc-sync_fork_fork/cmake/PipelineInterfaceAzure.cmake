# Helper file to set a couple of variables for builds in the pipeline
# We set a couple of variables extracted from an Azure Pipeline context
# to configure our build accordingly

# Manual negation to use this in options
if(DEFINED ENV{BUILD_REASON})
    set(IS_PIPELINE_BUILD ON)
else()
    set(IS_PIPELINE_BUILD OFF)
endif()

if(IS_PIPELINE_BUILD AND "$ENV{BUILD_REASON}" STREQUAL "PullRequest")
    set(PIPELINE_IS_PULL_REQUEST TRUE)
else()
    set(PIPELINE_IS_PULL_REQUEST FALSE)
endif()

if(DEFINED ENV{SYSTEM_PULLREQUEST_TARGETBRANCHNAME})
    set(TARGET_BRANCH_NAME "$ENV{SYSTEM_PULLREQUEST_TARGETBRANCHNAME}")
else()
    set(TARGET_BRANCH_NAME "")
endif()

if(IS_PIPELINE_BUILD AND "$ENV{BUILD_REASON}" STREQUAL "Manual")
    set(PIPELINE_IS_MANUAL TRUE)
else()
    set(PIPELINE_IS_MANUAL FALSE)
endif()

if(IS_PIPELINE_BUILD AND "$ENV{BUILD_REASON}" STREQUAL "BatchedCI")
    set(PIPELINE_IS_BATCHED_CI TRUE)
else()
    set(PIPELINE_IS_BATCHED_CI FALSE)
endif()

if(PIPELINE_IS_PULL_REQUEST AND "${TARGET_BRANCH_NAME}" STREQUAL "develop-vrte")
    message(WARNING "PullRequest targeting develop-vrte: Quick build enabled.")
    set(PIPELINE_IS_QUICK_BUILD TRUE)
else()
    message(NOTICE "Full build enabled.")
    set(PIPELINE_IS_QUICK_BUILD FALSE)
endif()

if(DEFINED ENV{DO_QUICK_BUILD})
    set(PIPELINE_IS_QUICK_BUILD TRUE)
endif()