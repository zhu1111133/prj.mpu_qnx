#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================
# @file      do_checkout_dependencies.py
# @brief     Script for checking out package dependencies
# @author    Christian Granzin
#=============================================================================


# GENERAL INFORMATION:
# -----------------------------------------------
# This script was meant to be used as an in-place replacement for
# the other dependency downloader, due to the multi package hassle with
# the different dependency files. It's not working on azure pipelines
# and is therefore no replacement. It can still be used locally, though.


# TODOs:
# - Enable possibilty to overwrite env vars as cmdline args, if this is helpful


############################################
# Imports
############################################

import argparse
import git
import os
import re
import shutil
import sys


############################################
# Global Vars

# ... best kept empty ;-)
############################################




############################################
# Classes
############################################

class CheckoutDependencies():
    """Main class with the script implementation."""
    
    def __init__(self, workingPath, ccfb):
        """Main method, which handles a clean clone of the config repo and calling the config script."""

        # Get the active branch name
        repo = git.Repo(search_parent_directories=True)
        # Workaround for azure: Ignore detached state
        try:
            branchName = repo.active_branch.name
        except TypeError as err:
            branchName = re.search(r"(\w)+ is a detached", err.args[0]).group(1)
            pass
        print("Active branch: " + branchName)

        # Set VRTE_DEPENDENCY_VERSION if required
        if (ccfb is None):
            if ("VRTE_DEPENDENCY_VERSION" not in os.environ):
                vrteDependencyVersion = "HEAD"
                match = re.match(r"release/(.*)", branchName)
                if (match):
                    vrteDependencyVersion = match.group(1)
            else:
                vrteDependencyVersion = os.environ["VRTE_DEPENDENCY_VERSION"]
        elif (ccfb == ""):
            vrteDependencyVersion = re.match(r"\w+/(.*)", branchName).group(1)
        else:
            vrteDependencyVersion = ccfb
        os.environ["VRTE_DEPENDENCY_VERSION"] = vrteDependencyVersion
        print("VRTE_DEPENDENCY_VERSION: " + vrteDependencyVersion)

        # Set PIPELINETOOLS_BASELINE_BRANCH_NAME if required
        if ("PIPELINETOOLS_BASELINE_BRANCH_NAME" not in os.environ):
            pipelineToolsBaselineBranchName = "develop-vrte"
            match = re.match(r"(release/.*)", branchName)
            if (match):
                pipelineToolsBaselineBranchName = match.group(1)
            os.environ["PIPELINETOOLS_BASELINE_BRANCH_NAME"] = pipelineToolsBaselineBranchName
        else:
            pipelineToolsBaselineBranchName = os.environ["PIPELINETOOLS_BASELINE_BRANCH_NAME"]
        print("PIPELINETOOLS_BASELINE_BRANCH_NAME: " + pipelineToolsBaselineBranchName)

        # Remove old folders
        releasesPath = os.path.join(workingPath, "_releases")
        shutil.rmtree(releasesPath, ignore_errors=True)
        shutil.rmtree(os.path.join(workingPath, "_tools"), ignore_errors=True)
        shutil.rmtree(os.path.join(workingPath, "_misc"), ignore_errors=True)

        # Clone the config repo
        print("Cloning VRTE-configuration repo...")
        # Original command:
        # git clone --depth 1 --branch "${PIPELINETOOLS_BASELINE_BRANCH_NAME}" https://bosch-denso-common${_AZURETOKEN}@dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/releases .
        azureToken = ""
        # 
        #if ("_AZURETOKEN" in os.environ):
        #    azureToken = os.environ["_AZURETOKEN"]
        url = "".join(("https://bosch-denso-common", azureToken, "@dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/releases"))

        git.Repo.clone_from(url, releasesPath, branch=pipelineToolsBaselineBranchName, depth=1)

        # Run the dependency downloader script
        print("Running dependency downloader...")
        # Workaround: Set OS env vars for "USR" and "PW" so the script doesn't ask for a password
        if ("USR" not in os.environ):
            os.environ["USR"] = "abcd"
        if ("PW" not in os.environ):
            os.environ["PW"] = "1234"
        vrteDependencyDownloaderFilePath = os.path.join(releasesPath, "vrte_dependency_downloader.py")
        os.system("python3 " + vrteDependencyDownloaderFilePath)


############################################
# Script implementation
############################################

"""Main implementation, which is executed if the py file is run directly as a script."""
if __name__ == "__main__":

    # Set up & parse arguments
    parser = argparse.ArgumentParser(description="CheckoutDepencies - Steering of invocation of the dependency downloader")
    parser.add_argument("--ini", default="dependencies-common-daemon-prog.ini",
                                help="Alternative ini file which is to be taken by the dependency downloader\n" +
                                     "(only considered if dependencies.ini not present).")
    parser.add_argument("--ccfb", const="", default=None, action="store", nargs="?",
                                help="Select whether a cross-cutting feature branch is to be used for dependencies.\n" +
                                     "The branch name is derived from the active branch, it can optionally be overriden by giving\n" +
                                      "a specific name after the parameter.")
    
    args = parser.parse_args(sys.argv[1:])

    # Main code for the script

    print("\n--------------------------------------------")
    print("START OF SCRIPT: do_checkout_dependencies.py")
    print("--------------------------------------------\n")

    scriptPath = os.path.dirname(os.path.realpath(__file__))
    dependenciesIniFilePath = os.path.join(scriptPath, "dependencies.ini")

    # Copy an ini file if not present
    iniFileCopied = False
    if not (os.path.exists(dependenciesIniFilePath)):
        iniFileCopied = True
        shutil.copyfile(os.path.join(scriptPath, args.ini), dependenciesIniFilePath)
        print("Using alternative ini file: " + args.ini)

    # Call the main code for the dependency downloader
    checkoutDependencies = CheckoutDependencies(scriptPath, args.ccfb)

    # Clean up
    if (iniFileCopied):
        os.remove(dependenciesIniFilePath)

    print("\n--------------------------------------------")
    print("END OF SCRIPT: do_checkout_dependencies.py")
    print("--------------------------------------------\n")