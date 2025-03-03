# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of module for a gtest interceptor.
"""

from .app import App
import logging
import os

logger = logging.getLogger(__name__)


class InterceptorGtest:
    """
    Interceptor for gtest apps.

    This interceptor adds arguments to gtest apps to enable xml output.

    TODO: We still have to retrieve the xmls from the target after the test has run.
    The file interfaces are still missing download functions, so we don't do that yet.
    For tests with nfs the xmls will still be available in the local share,
    for other cases we need to provide the download functions.
    """

    def pre_run_app_hook(self, app: App, machine_client):
        if "gtest" in app.attributes:
            executable = os.path.basename(app.path)
            arg = f"--gtest_output=xml:offline_{executable}_test_result.xml"
            logger.debug(f"Adding arg '{arg}' for {app.name}")
            app.args.append(arg)
            # TODO: Remember the path to the xml and copy it to the test output folder via
            # the machine client's file interface
