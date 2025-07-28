# -*- coding: utf-8 -*-
# !/bin/python

# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
#

import version
import adapterPluginRepo

import os
import sys
import shutil
import re
from argparse import ArgumentParser

from TemplateHandler import DiagModuleFileGenerator

# for logger
import logging


## Parse the command line
#  -p -P --name   -- name of the new generated module (plugin/adapter)
#  -t -T --type   -- type of the module plugin/adapter
#  -q --quiet     -- dont print any information (not yet completed)
#  -V -v          -- print Version of the Generator Tool
#
# @return pared command line object
def __parse_arguments():
    parser = ArgumentParser()
    parser.add_argument(
        "-n",
        "-N",
        "--name",
        dest="module_name",
        help="Name of the new Module",
        metavar="Tracer",
        required=True,
    )
    parser.add_argument(
        "-t",
        "-T",
        "--type",
        dest="module_type",
        help="Type: Plugin / Adapter.",
        metavar="Plugin",
        default="Plugin",
        required=True,
        choices=["Plugin", "Adapter"],
    )
    parser.add_argument(
        "-c",
        "-C",
        "--class",
        dest="module_class",
        help="Type: Custom / Core.",
        metavar="Custom",
        default="custom",
        required=True,
        choices=["Custom", "Core"],
    )
    parser.add_argument(
        "-q",
        "--quiet",
        action="store_false",
        dest="verbose",
        default=False,
        help="Don't print status messages to stdout",
    )

    return parser


## We will remove all non-word characters (everything except numbers and letters) and will replace it with an underscore
#
# @param[in] s
# @return cleaned string
def __clean_up_string(s):
    # Remove all non-word characters (everything except numbers and letters) with an underscore
    new_s = re.sub(r"[^\w\s]", "_", s)

    # Replace all whitespace with a underscore
    new_s = re.sub(r"\s+", "_", new_s)

    if s != new_s:
        logging.info("!! We fixed your input string")
        logging.info("Original: %s" % s)
        logging.info("New     : %s" % new_s)
    return new_s


def main():
    parser = __parse_arguments()
    args = parser.parse_args()

    if not args.verbose:
        logging.basicConfig(level=logging.DEBUG)
    else:
        logging.basicConfig(level=logging.WARNING)

    logging.info("#####################################################")
    logging.info("## Plugin/Adapter Template Generator for Diag Core ##")
    logging.info("#####################################################")

    # create a copy of the map with all Adapters and Plugins
    #   (later we will mark a depending plugin or adapter from this map)
    module_build_dependency_list = adapterPluginRepo.MODULE_DEPENDENCY_REPO.copy()
    module_runtime_dependency_list = adapterPluginRepo.MODULE_DEPENDENCY_REPO.copy()

    root_namespace = "dia"
    module_type = __clean_up_string(args.module_type)
    module_class = __clean_up_string(args.module_class)

    args.module_name = __clean_up_string(args.module_name)

    if args.module_name is None:
        parser.print_help(sys.stderr)
        sys.exit(1)

    logging.info(" Given Name       :  %s" % args.module_name)

    directory_name = (
        root_namespace.lower()
        + "_"
        + module_class.lower()
        + module_type.lower()
        + "_"
        + args.module_name.lower()
    )

    logging.info(" Name of Directory:  %s" % directory_name)
    logging.info("")

    # detect the current working directory and print it
    cwd = os.getcwd()
    if not args.verbose:
        logging.info("Current working directory: %s" % cwd)

    # /new_folder will be interpreted as an absolute path and will be used!

    new_directory = os.path.join(cwd, directory_name)
    logging.info("Final working directory  : %s" % new_directory)

    try:
        if not os.path.exists(new_directory):
            os.mkdir(new_directory)
        else:
            logging.warning("")
            logging.warning("!!!!")
            logging.warning("!! The provided Directory ")
            logging.warning("!! %s" % new_directory)
            logging.warning("!! already exists !!")
            logging.warning("!!!!")

            name = input(
                "\nShould we overwrite the existing directory? \nEverything will be removed!  (yes/no):  "
            )

            if (name.lower() == "yes") or (name.lower() == "y"):
                shutil.rmtree(new_directory)
                os.mkdir(new_directory)
            else:
                logging.error("This script exists now ... nothing was generated.")
                sys.exit(0)
            print("")
    except OSError:
        logging.warning("Creation of the directory %s failed" % new_directory)
    else:
        logging.info("Successfully created the directory:  %s " % new_directory)

    ###########################################

    has_build_deps = input(
        "\nDoes your "
        + module_class
        + " "
        + module_type
        + " have any BUILD dependencies to other plugins/adapters?  (yes/no):  "
    )

    if (has_build_deps.lower() == "yes") or (has_build_deps.lower() == "y"):
        print("Does your " + module_type + " depend on:")

        for k, v in module_build_dependency_list.items():
            t_deps = input(str(k) + "  (yes/no):  ")
            if (t_deps.lower() == "yes") or (t_deps.lower() == "y"):
                module_build_dependency_list[k] = "yes"

        logging.info("\nBuild Dependency Overview ( Name  ---  yes/no )")
        for k, v in module_build_dependency_list.items():
            if v is None:
                logging.info(k + "  ---  " + "no")
            else:
                logging.info(k + "  ---  " + v)

    print("")

    #########

    has_runtime_deps = input(
        "\nDoes your "
        + module_class
        + " "
        + module_type
        + " have any RUNTIME dependencies to other plugins/adapters?  (yes/no):  "
    )

    if (has_runtime_deps.lower() == "yes") or (has_runtime_deps.lower() == "y"):
        print("Does your " + module_type + " depend on:")

        for k, v in module_runtime_dependency_list.items():
            t_deps = input(str(k) + "  (yes/no):  ")
            if (t_deps.lower() == "yes") or (t_deps.lower() == "y"):
                module_runtime_dependency_list[k] = "yes"

        logging.info("\nRuntime Dependency Overview ( Name  ---  yes/no )")
        for k, v in module_runtime_dependency_list.items():
            if v is None:
                logging.info(k + "  ---  " + "no")
            else:
                logging.info(k + "  ---  " + v)
    print("")

    tmp_C = DiagModuleFileGenerator(
        args.module_name,
        new_directory,
        root_namespace,
        module_class.lower(),
        module_type,
        module_build_dependency_list,
        module_runtime_dependency_list,
    )


if __name__ == "__main__":
    main()
