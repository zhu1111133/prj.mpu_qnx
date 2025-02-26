#!/usr/bin/env python

# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
# Script to generate User-Documentation and / or Doxygen-Documentation
#
# For more information please call:
# python3 do_build_doc.py -h
#
import subprocess
import pathlib
import sys
import os
import shutil

script_path = pathlib.Path( __file__ ).parent

from argparse import ArgumentParser

# for logger
import logging

#######################################################################################################################

## Parse the command line
#
# @return pared command line object
def __parse_arguments( ):
   parser = ArgumentParser( )
   parser.add_argument( '-b', "-B", "--buildFolder",
                        dest="BUILD_DIR",
                        default=script_path/"_doc",
                        help="Build directory for Documentation.",
                        metavar="_doc/"
                     )

   parser.add_argument( '-i', '-I', "--inputFolder",
                        dest="INPUT_DIR",
                        default=script_path,
                        help="Documentation folder",
                        metavar='docs'
                     )
   parser.add_argument( "-nd", "-ND", "--noDoxygen",
                        action="store_true",
                        default=False,
                        dest="DONT_USE_DOXYGEN",
                        help="Give this flag if you want disable doxygen generation step."
                     )
   parser.add_argument( "-l", "-L", "--localInstallation",
                        action="store_true",
                        default=False,
                        dest="USE_LOCAL_INSTALLATION",
                        help="Give this flag if you want to use your local installation for documentation generation."
                     )
   parser.add_argument( "-t", "-T", "--type",
                        dest="OUTPUT_TYPE",
                        default="html",
                        help="Output type of the User Documentation. Supported: html, needs",
                        metavar="Output_Type"
                     )
   parser.add_argument( "-q", "--quiet",
                        action="store_false",
                        dest="VERBOSE_OUTPUT",
                        default=False,
                        help="Don't print status messages to stdout"
                     )
   parser.add_argument( "-V", "-v", "--version",
                        action="store_true",
                        help="Show program version"
                     )

   return parser

#######################################################################################################################

## Check whether provided application is on PATH.
#
# @param[in] f_Name -- Name of the application which shall be check
#
# @return True if application could be found otherwise, False.
def is_tool( f_Name ):
   from distutils.spawn import find_executable

   return find_executable( f_Name ) is not None

#######################################################################################################################

CODE_API_DOCU_APP       = "doxygen"
DOCUMENTATION_GENERATOR = "sphinx-build"
DOCKER_APP              = "docker"

#######################################################################################################################

# Main function
#
# Will handle all steps to generate the documentations
def main( ):
   logging.info( "Path to script = %s", str( script_path.resolve() ) )

   # check arguments
   parser = __parse_arguments( )
   args = parser.parse_args( )

   if args.VERBOSE_OUTPUT:
      logging.basicConfig( level=logging.WARNING )

   # place where we will build user documentation (temporary folder)
   local_input_dir_path      = pathlib.Path( args.INPUT_DIR )
   local_build_dir_path      = pathlib.Path( args.BUILD_DIR )
   if args.USE_LOCAL_INSTALLATION:
      input_dir_path      = local_input_dir_path
      build_dir_path      = local_build_dir_path
   else:
      input_dir_path      = pathlib.PurePosixPath( args.INPUT_DIR )
      build_dir_path      = pathlib.PurePosixPath( args.BUILD_DIR )

   input_dir_path_doxyfile = input_dir_path/"Doxyfile"

   build_dir_path_doxy = build_dir_path/"doxy"
   local_build_dir_path_doxy = local_build_dir_path/"doxy"
   local_build_dir_path_doxy.mkdir( parents=True, exist_ok=True )

   build_dir_path_sphinx = build_dir_path/args.OUTPUT_TYPE
   local_build_dir_path_sphinx = local_build_dir_path/args.OUTPUT_TYPE
   local_build_dir_path_sphinx.mkdir( parents=True, exist_ok=True )

   build_dir_path_sphinx_report = build_dir_path_sphinx/"_sphinx_reports"/"_sphinx_warnings.log"
   local_build_dir_path_sphinx_report = local_build_dir_path_sphinx/"_sphinx_reports"/"_sphinx_warnings.log"
   local_build_dir_path_sphinx_report.parent.mkdir( parents=True, exist_ok=True )

   doxygen_found = False

   logging.info("Copy over local test results ...")
   # Changes to copy the unit, binary and component test reports to newly created test reports folders
   # Create a reference for test reports directory
   test_reports_dir = pathlib.Path('_test_reports')

   # Delete the existing test reports directory
   if test_reports_dir.exists():
      shutil.rmtree(test_reports_dir)

   # Create the test report directory
   test_reports_dir.mkdir(parents=True, exist_ok=True)

   # Create a reference for ut, bt and ct reports directory
   ut_reports_dir = pathlib.Path('_test_reports/_ut_reports')
   bt_reports_dir = pathlib.Path('_test_reports/_bt_reports')
   ct_reports_dir = pathlib.Path('_test_reports/_ct_reports')

   # Create ut, bt and ct reports directories
   ut_reports_dir.mkdir(parents=True, exist_ok=True)
   bt_reports_dir.mkdir(parents=True, exist_ok=True)
   ct_reports_dir.mkdir(parents=True, exist_ok=True)

   # Copy the xml files of from _ut folder to ut reports folder
   ut_dir = pathlib.Path('_ut/UTReports')
   files = ut_dir.glob('*.xml')
   for file in files:
      shutil.copy2(file, ut_reports_dir)

   # Copy the xml files of from _bt folder to bt reports folder
   bt_dir = pathlib.Path('_bt/BTReports')
   files = bt_dir.glob('*.xml')
   for file in files:
      shutil.copy2(file, bt_reports_dir)

   # Copy the xml files of from _ct folder to ct reports folder
   ct_dir = pathlib.Path('_ct/CTReports')
   files = ct_dir.glob('*.xml')
   for file in files:
      shutil.copy2(file, ct_reports_dir)

   logging.info("Installing conan dependencies")
   for package in (
            "vrte-process-bundle/[^4.0.0]@vrte-ci/stable",
   ):
      if subprocess.call(["conan", "install", package], cwd=local_input_dir_path.resolve()):
         logging.error(f"Failed to install conan package {package}")

   cmd_prefix = ""

   if not args.USE_LOCAL_INSTALLATION:
      # check if docker tool is available
      if is_tool( DOCKER_APP ):
         logging.info( "%s is available.", DOCKER_APP )
      else:
         logging.error( "%s is not available.", DOCKER_APP )
         sys.exit( 1 )

      sphinxNeedsStringWithVersion = 'cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.1.1'

      cmd_checkSphinxImage = [DOCKER_APP, "images", sphinxNeedsStringWithVersion]
      logging.info( "CALL:  %s", cmd_checkSphinxImage )
      checkOut = subprocess.check_output( cmd_checkSphinxImage, cwd=script_path ).splitlines()

      # We want to see the searched image only
      if 2 != len( checkOut ):
         # \TODO: Improvements: use python binding for Azure to perform the calls and download the image
         #        Since this has to be done only once per version, the user can do it currently. Otherwise we need to
         #        setup a story for this.
         logging.error( "Docker image %s not available. You need to download it!", sphinxNeedsStringWithVersion )
         logging.error( "Therefore, please execute:" )
         logging.error( "  az login" )
         logging.error( "  az acr login -n cloudia5customerdtr" )
         logging.error( "  docker pull %s", sphinxNeedsStringWithVersion)
         logging.error( "We will exit now." )
         sys.exit( 1 )

      logging.info( "Using docker for generation process.")
      cmd_prefix = [DOCKER_APP, "run", "--rm", "-it",
         "-v", str(local_input_dir_path.resolve())+":/sphinxneeds",
         "-v", str(local_input_dir_path.resolve()/"vrte-docs-conf")+":/conf",
         sphinxNeedsStringWithVersion]
      doxygen_found = True
   else:
      # check if generation tool is available
      if is_tool( DOCUMENTATION_GENERATOR ):
         logging.info( "%s is available.", DOCUMENTATION_GENERATOR )
      else:
         logging.error( "%s is not available.", DOCUMENTATION_GENERATOR )
         sys.exit( 1 )
      logging.info( "Using local installation for generation process.")

      # check if generation tool is available
      if is_tool( CODE_API_DOCU_APP ):
         logging.info( "%s is available.", CODE_API_DOCU_APP )
         doxygen_found = True
      else:
         logging.error( "%s is not available.", CODE_API_DOCU_APP )

   ##
   ## DOXYGEN
   ##
   if doxygen_found and not args.DONT_USE_DOXYGEN:
      cmd_call = cmd_prefix + ["doxygen", str( input_dir_path_doxyfile )]
      logging.info( "CALL:  %s", cmd_call )
      subprocess.call( cmd_call, cwd=script_path )

   ##
   ## Build sphinx html.
   ##
   ## Note: '-W' will stop the build and return an error on warning.
   cmd_call = cmd_prefix + [
      # sphinx-build
      DOCUMENTATION_GENERATOR,

      # Build type
      "-b", args.OUTPUT_TYPE,

      str( input_dir_path ),
      str( build_dir_path_sphinx ),

      # Warnings log file
      "-w", str( build_dir_path_sphinx_report ),

      # parallel generation
      "-j", "auto",

      # Treat warnings as errors
      "-W",
   ]
   logging.info( "CALL:  %s", cmd_call )
   subprocess.call( cmd_call, cwd=script_path )

   logging.info( "Calling design check script (check_design.sh)" )
   os.system('./docs/scripts/check_design.sh')

#######################################################################################################################

# Main wrapper
#  - set log-level
#
if __name__ == "__main__":
   logging.basicConfig( level=logging.DEBUG )
   main( )
