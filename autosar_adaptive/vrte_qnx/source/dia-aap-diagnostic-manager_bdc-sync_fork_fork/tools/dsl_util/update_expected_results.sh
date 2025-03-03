#!/bin/bash

####################################################################################################
# \file
#
# \brief Script for updating the expected results of DSL tests.
#        Precondition (to do manually once before running the script):
#        - Download conan dependency for DSL Test:
#          conan install tests/studioartifacts/conanfile.py --update
#          . activate.sh
#
# \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
####################################################################################################

# execute dsl test for ARADIAGD.ecucfgdsl
python3 -u tests/studioartifacts/dsls/test_dsl_aradiagd.py

# execute dsl test for LIBARADIAG.ecucfgdsl
python3 -u tests/studioartifacts/dsls/test_dsl_libaradiag.py

# command for model update test
python3 -u tests/studioartifacts/modelupdate/test_CommunicationDeployment.py

# update expected results for ARADIAGD.ecucfgdsl
python3 -u tests/studioartifacts/dsls/test_dsl_aradiagd.py -o

# update expected results for LIBARARDIAG.ecucfgdsl
python3 -u tests/studioartifacts/dsls/test_dsl_libaradiag.py -o

# command for model update test
python3 -u tests/studioartifacts/modelupdate/test_CommunicationDeployment.py -o
