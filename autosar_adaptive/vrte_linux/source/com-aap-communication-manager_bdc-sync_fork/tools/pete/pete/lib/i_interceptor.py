# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of an interface for interceptors.
"""

from .app import App


class IInterceptor:
    """
    Interface for an interceptor.

    Test interceptors are called whenever pre-defined steps in pete's execution are reached.
    They can be used to customize the behavior of the test when required.

    Example for an interceptor, which takes care that gtest xmls are generated and copied to the host:
    - pre_run_app_hook : Add the "--gtest_output=xml" argument to the app
    - post_run_test_hook : Copy the test's xml file from target to host
    """

    def pre_run_app_hook(self, app: App, machine_client):
        """Hook called whenever an App is about to be run on the target."""

    def post_run_app_hook(self, app: App, machine_client):
        """Hook called whenever an App has finished running on the target."""

    # def file_pre_copy_hook(self, file: FileConfig):
    #     """Hook called whenever an App is about to be run on the target."""

    # def file_post_copy_hook(self, file: FileConfig):
    #     """Hook called whenever an App has finished running on the target."""

    # def test_pre_run_hook(self):
    #     """Hook called whenever a test is about to be run."""

    # def test_post_run_hook(self):
    #     """Hook called whenever a test is has finished running."""
