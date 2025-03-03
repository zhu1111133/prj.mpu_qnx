# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
pete main script for running COM tests.
"""

import logging
import os
import sys
from typing import List

# Stub required due to auto-format
if True:
    # Append the package to sys path to make it available
    # to the modules
    script_dir = os.path.dirname(__file__)
    pete_dir = os.path.abspath(os.path.join(script_dir, ".."))
    sys.path.append(pete_dir)
    import pete

# All internal imports need to be absolute or relative, depending on
# whether we are running in script mode or module mode
if __name__ == "__main__":
    from lib.test_runner_it_ipc import TestRunnerItIpc
    from lib.test_runner_it_someip import TestRunnerItSomeIp
    from lib.test_runner_it_someip_with_secoc import TestRunnerItSomeIpWithSecOC
else:
    from .lib.test_runner_it_ipc import TestRunnerItIpc
    from .lib.test_runner_it_someip import TestRunnerItSomeIp
    from .lib.test_runner_it_someip_with_secoc import TestRunnerItSomeIpWithSecOC


logger = logging.getLogger(__name__)

######################################################
# Start of script
######################################################


def run(argv: List[str] = sys.argv[1:]):
    environment = pete.get_default_environment()
    # Token where *_nodeData.ecucfg need to be placed
    # TODO: Make independent from ar version
    environment.token_replacer.insertEntry("${tgtEcuCfgRootDir}", "/opt/vrte/rb-com/etc/flat-cfg")
    environment.add_test_runner("IntegrationTest_Ipc", TestRunnerItIpc)
    environment.add_test_runner("IntegrationTest_SomeIp", TestRunnerItSomeIp)
    environment.add_test_runner("IntegrationTest_SomeIpWithSecOC", TestRunnerItSomeIpWithSecOC)
    return pete.run(argv, environment)


if __name__ == "__main__":
    try:
        ret = run()
        # Exit without raising an exception, we use the exit status to report a failed test
        os._exit(ret)  # pylint: disable=protected-access
    except Exception as e:
        logger.error("Exiting due to uncaught exception")
        logger.exception(e)
        raise
