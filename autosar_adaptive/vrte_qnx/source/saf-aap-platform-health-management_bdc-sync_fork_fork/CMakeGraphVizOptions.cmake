#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

#Settings to control the GraphViz dependencies graph generation
set(GRAPHVIZ_GRAPH_NAME "PHM Component Dependencies")
set(GRAPHVIZ_GENERATE_DEPENDERS "FALSE")
set(GRAPHVIZ_GENERATE_PER_TARGET "TRUE")
set(GRAPHVIZ_UNKNOWN_LIBS "FALSE")
set(GRAPHVIZ_EXTERNAL_LIBS "FALSE")
set(GRAPHVIZ_IGNORE_TARGETS "UT;SCT")
