# Helper file to set a couple of variables for builds in the pipeline
# We set a couple of variables extracted from an Azure Pipeline context
# to configure our build accordingly

# Manual negation to use this in options
if(DEFINED ENV{BUILD_REASON})
    set(IS_NOT_PIPELINE_BUILD OFF)
else()
    set(IS_NOT_PIPELINE_BUILD ON)
endif()

if(DEFINED ENV{BUILD_REASON} AND "$ENV{BUILD_REASON}" STREQUAL "PullRequest")
    set(PIPELINE_IS_PULL_REQUEST TRUE)
else()
    set(PIPELINE_IS_PULL_REQUEST FALSE)
endif()
