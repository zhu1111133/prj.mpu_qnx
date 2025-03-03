# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
#
# Script to generate User-Documentation and / or Doxygen-Documentation
#
# We will build the document inside of the 'build' folder (can be configured). 
# Output will be generated into 'doc' directory.
#
# Requirements:
#
# Software needed for User-Documentation -- ReST (reStructuredText)
# - Sphinx build engine
#    pip install sphinx
#    pip install sphinxcontrib-plantuml
#    pip install sphinx-rtd-theme
#    pip install breathe
#  - PlantUML
#    pip install sphinxcontrib-plantuml -- for inlining PlantUML files
# - For PDF output -- xelatex as engine
#    sudo apt-get install -y texlive-xetex
#    sudo apt-get install -y latexmk
#    
#    pip install future
#    sudo apt-get install -y xindy
#
# Software needed for Doxygen
# - Doxygen
#    apt-get install doxygen
#
#
# Software needed for Visual Studio Code
#   - pip install rstcheck               -- for Visual Studio Code lint check on RST files
#
# Run example for all elements:
#  python3 generateDocumentation.py -t html
#
# Run example for given element (html or pdf version):
#  python3 generateDocumentation.py -i dia_coreplugin_engine -t html
#  python3 generateDocumentation.py -i dia_coreplugin_engine -i dia_coreplugin_dem_base -t pdf

import subprocess
import pathlib
import argparse
import sys
import shutil
from argparse import ArgumentParser
import os

# for logger
import logging

# for sphinx installed via pip
pip_home = str( pathlib.Path( pathlib.Path.home(), ".local" , "bin" ) )
os.environ["PATH"] += os.pathsep + pip_home

#######################################################################################################################

## Extend argparse to handle extend action (needed for python < 3.8)
#
class ExtendAction(argparse.Action):

  def __call__(self, parser, namespace, values, option_string=None):
    items = getattr(namespace, self.dest) or []
    items.extend(values)
    setattr(namespace, self.dest, items)

#######################################################################################################################

## Parse the command line
#
# @return pared command line object
def __parse_arguments( ):
  parser = ArgumentParser( )

  if sys.version_info < (3, 8):
    logging.warning( "You use a Python version < 3.8, we will add extend to argparse." )
    parser.register('action', 'extend', ExtendAction)

  parser.add_argument( '-b', "-B", "--buildFolder", 
                        dest="BUILD_DIR", 
                        default="build",
                        help="Build directory for User Documentation.", 
                        metavar="build/" 
                     )
  #parser.add_argument( "-o", "-O", "--output", dest="OUTPUT_DIR", help="Output directory for User Documentation.", metavar="Output" )

  # we need at least one element ('+' instead of '*') --> [A,B, ... ]
  parser.add_argument( '-i', '-I', "--input", 
                        action='extend', 
                        nargs='+', 
                        dest="INPUT_PLUGIN", 
                        default=[  
                           'dia_coreadapter_app_state_management',
                           'dia_coreadapter_trace',
                           'dia_coreadapter_trace_aralog',
                           'dia_coreplugin_command',
                           'dia_coreplugin_dem_base',
                           'dia_coreplugin_dem_srvhdl',
                           'dia_coreplugin_doip',
                           'dia_coreplugin_dynamic_loader',
                           'dia_coreplugin_ecureset',
                           'dia_coreplugin_engine',
                           'dia_coreplugin_props',
                           'dia_coreplugin_routines',
                           'dia_coreplugin_security',
                           'dia_coreplugin_srvhdl_internal',
                           'dia_coreplugin_udd',
                           'dia_coreplugin_updownload',
                           'dia_plugin_persistence',
                           'dia_ukernel'
                        ],
                        help="Input plugin root directory to generate User Documentation for.", 
                        metavar='dia_ukernel' 
                     )
  parser.add_argument( "-u", "-U", "--userDocu",
                        action="store_true",
                        dest="GENERATE_USERDOCU", 
                        help="Give this flag if you want User Documentation be generated."
                     )
  parser.add_argument( "-d", "-D", "--doxygen",
                        action="store_true",
                        dest="GENERATE_DOXYGEN", 
                        help="Give this flag if you want Doxygen to be executed on given element."
                     )
  parser.add_argument( "-s", "-S", "--single",
                        action="store_true",
                        dest="SINGLE_DOCUMENTATION",
                        help="Generate a single user documentation."
                     )
  parser.add_argument( "-t", "-T", "--type", 
                        dest="OUTPUT_TYPE", 
                        default="html",
                        help="Output type of the User Documentation. Supported: pdf, epub, html", 
                        metavar="Output_Type"
                     )
  parser.add_argument( "-q", "--quiet", 
                        action="store_false", 
                        dest="verbose", 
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

# project generator tool
cmake_generation="cmake"
sphinx_generation="sphinx-build"

#######################################################################################################################

## This method will copy all user docu into the given build folder. Generates a root index.rst file and a single conf.py
#
#
def build_documentation_single( f_root_dir, f_build_dir_path, f_arguments ):

  build_dir_path = pathlib.Path( f_build_dir_path, "UserDocumentation" )
  build_dir_path.mkdir( parents=True, exist_ok=True )

  conf_file_rest_source      = pathlib.Path( f_root_dir, "CMakeModules", "conf_ReST", "conf.py.in" )
  conf_file_rest_destination = pathlib.Path( build_dir_path, "conf.py" )

  # replace placeholder in config file
  with open( conf_file_rest_source,'r' ) as f:
    newlines = []
    for line in f.readlines():
      # @DOXYREST_ROOT@
      # @UCORE_SDK_ROOT_DIR@
      # @USERDOCU_MAINNAM@
      # @SPHINX_BUILD@
      # @PROJECT_VERSION_MAJOR@
      # @PROJECT_VERSION_MINOR@
      # @PROJECT_NAME@
      #line = line.replace('A', 'Orange' )
      line = line.replace( '@UCORE_SDK_ROOT_DIR@', str( f_root_dir.resolve() ) )
      line = line.replace( '@USERDOCU_MAINNAME@', 'Diagnostics')
      line = line.replace( '@SPHINX_BUILD@', 'Orange')
      line = line.replace( '@PROJECT_VERSION_MAJOR@', '0')
      line = line.replace( '@PROJECT_VERSION_MINOR@', '1')
      line = line.replace( '@PROJECT_NAME@', 'Diagnostic_Core')
      line = line.replace( '@USERDOCU_TOC_FILTER_TAG@', "'uCoreGenericDocumentation'")

      docuInstallDir = f_root_dir / "doc"
      line = line.replace( '@DOCUMENTATION_DIR_INSTALL@', str( docuInstallDir.resolve() ))
      newlines.append( line )

  # write out config file
  with open( conf_file_rest_destination, 'w') as f:
    for line in newlines:
        f.write(line)

  file_root_index         = pathlib.Path( build_dir_path, "index.rst" )
  file_root_index_handler = open( file_root_index.resolve(), "w+" )

  file_root_index_handler.write( ".. \n" )
  file_root_index_handler.write( "   (c) 2021 Robert Bosch GmbH. All rights reserved.\n" )
  file_root_index_handler.write( "   ============== -- H1\n" )
  file_root_index_handler.write( "   -------------- -- H2\n" )
  file_root_index_handler.write( "   ~~~~~~~~~~~~~~ -- H3\n" )
  file_root_index_handler.write( "   ^^^^^^^^^^^^^^ -- H4\n" )
  file_root_index_handler.write( "\n" )
  file_root_index_handler.write( "==============================\n" )
  file_root_index_handler.write( "Diagnostics User Documentation\n" )
  file_root_index_handler.write( "==============================\n" )
  file_root_index_handler.write( "\n" )
  file_root_index_handler.write( ".. toctree::\n" )
  file_root_index_handler.write( "   :name: User Documentation\n" )
  file_root_index_handler.write( "   :maxdepth: 4\n" )
  file_root_index_handler.write( "\n" )

  # copy for each plugin doc parts
  for input_plugin_name in f_arguments.INPUT_PLUGIN:
    plugin_source          = pathlib.Path( f_root_dir, input_plugin_name )
    plugin_source_doc      = pathlib.Path( f_root_dir, input_plugin_name, "docs" )

    if plugin_source_doc.is_dir():
      plugin_destination     = pathlib.Path( build_dir_path, input_plugin_name )
      plugin_destination_doc = pathlib.Path( plugin_destination, "docs" )

      plugin_destination.mkdir( parents=True, exist_ok=True )

      if plugin_destination_doc.is_dir():
        shutil.rmtree( plugin_destination_doc )
      shutil.copytree( plugin_source_doc, plugin_destination_doc )

      if "dia_ukernel" == input_plugin_name:
        plugin_generic_rst_folder = pathlib.Path( plugin_destination_doc, "user_docu", "generic" )
        if plugin_generic_rst_folder.is_dir():
          shutil.rmtree( plugin_generic_rst_folder )
        shutil.copytree( pathlib.Path( f_root_dir, "dia_ukernel", "docs", "generic" ), plugin_generic_rst_folder )

#      plugin_generic_rst_folder = pathlib.Path( plugin_destination_doc, "user_docu", "generic" )
#      if plugin_generic_rst_folder.is_dir():
#        shutil.rmtree( plugin_generic_rst_folder )
#      shutil.copytree( pathlib.Path( f_root_dir, "dia_ukernel", "docs", "generic" ), plugin_generic_rst_folder )

      plugin_destination_doc_index = pathlib.Path( plugin_destination_doc, "user_docu", "index.rst" )

      file_root_index_handler.write( "   " + str( input_plugin_name ) + " <"  + str( plugin_destination_doc_index.relative_to( build_dir_path ) ) + ">\n" )
    else:
      logging.warning( "Directory %s does not exist.", str( plugin_source_doc.resolve() ) )

  # close root index rst file
  file_root_index_handler.close()

# copy extensions
  ext_dir_sphinx_needs_source      = pathlib.Path( f_root_dir, "CMakeModules", "conf_ReST", "_extensions" )
  ext_dir_sphinx_needs_destination = pathlib.Path( build_dir_path, "_extensions" )
  if ext_dir_sphinx_needs_destination.is_dir():
    shutil.rmtree( ext_dir_sphinx_needs_destination )
  shutil.copytree( ext_dir_sphinx_needs_source, ext_dir_sphinx_needs_destination )

  rest_static_dir_source      = pathlib.Path( f_root_dir, "CMakeModules", "conf_ReST", "_static" )
  rest_static_dir_destination = pathlib.Path( build_dir_path, "_static" )

  if rest_static_dir_destination.is_dir():
    shutil.rmtree( rest_static_dir_destination )
  shutil.copytree( rest_static_dir_source, rest_static_dir_destination )

  # copy sphinx needs files
  conf_file_sphinx_needs_source      = pathlib.Path( f_root_dir, "CMakeModules", "conf_ReST", "sphinxNeedsConf.py" )
  conf_file_sphinx_needs_destination = pathlib.Path( build_dir_path, "sphinxNeedsConf.py" )
  shutil.copyfile( conf_file_sphinx_needs_source, conf_file_sphinx_needs_destination )

  conf_file_sphinx_needs_service_source      = pathlib.Path( f_root_dir, "CMakeModules", "conf_ReST", "cmservice.py" )
  conf_file_sphinx_needs_service_destination = pathlib.Path( build_dir_path, "cmservice.py" )
  shutil.copyfile( conf_file_sphinx_needs_service_source, conf_file_sphinx_needs_service_destination )

  cmd_call = str( sphinx_generation) + " -b html " + str( build_dir_path ) + " " + str( pathlib.Path( f_root_dir, "doc", "UserDocumentationAll" ).resolve() )
  logging.info( "CALL:  %s", cmd_call )
  subprocess.call( cmd_call, shell=True, cwd=build_dir_path )

#######################################################################################################################

# Main function
#
# Will handle all steps to generate the documentations
def main( ):
  script_path = pathlib.Path( __file__ ).resolve( ).parent
  logging.info( "Path to script = %s", str( script_path ) )

  # check arguments
  parser = __parse_arguments( )
  args = parser.parse_args( )

  # place where we will build user documentation (temporary folder)
  build_dir_path = pathlib.Path( script_path, args.BUILD_DIR )
  build_dir_path.mkdir( parents=True, exist_ok=True )

  if args.SINGLE_DOCUMENTATION:
    if is_tool( sphinx_generation ):
      logging.info( "%s is available.", sphinx_generation )
    else:
      logging.error( "%s is not available.", sphinx_generation )
      logging.error( "(Ubuntu/OSD) Install %s via: pip install sphinx", sphinx_generation )
      sys.exit( 1 )

    logging.info( "We will generate a single Documentation" )
    build_documentation_single( script_path, build_dir_path, args )
  else:
    # check if generation tool is available
    if is_tool( cmake_generation ):
      logging.info( "%s is available.", cmake_generation )
    else:
      logging.error( "%s is not available.", cmake_generation )
      logging.error( "(Ubuntu/OSD) Install %s via: sudo apt-get install cmake", cmake_generation )
      sys.exit( 1 )

    # is config from debug build the correct one used for documentation generation?
    # Create all Targets via CMake -- afterwards we can call make TARGET
    #  - will create configuration files for all elements
    cmd_call = "cmake -DCMAKE_BUILD_TYPE=Debug .. "
    logging.info( "CALL:  %s", cmd_call )
    subprocess.call( cmd_call, shell=True, cwd=build_dir_path )

    # walk through all Elements we want to create a UserDocu for
    for input_plugin_name in args.INPUT_PLUGIN:

      if input_plugin_name is None:
        logging.info( "None element in argumentation list! Skipped this element" )
        continue

      # User Documentation
      if( args.GENERATE_USERDOCU ):
        logging.info( "Handling UserDocu for %s", input_plugin_name )

        cmd_generateUserDocu = "make docUserDocu_" + input_plugin_name

        if args.OUTPUT_TYPE.casefold( ) == "pdf":
          cmd_generateUserDocu = cmd_generateUserDocu + "_pdf"
        # html will be the fallback
        else:
          cmd_generateUserDocu = cmd_generateUserDocu + "_html"

        logging.info( "CALL:  %s", cmd_generateUserDocu )
        subprocess.call( cmd_generateUserDocu, shell=True, cwd=build_dir_path )

      # User Doxygen
      if( args.GENERATE_DOXYGEN ):
        logging.info( "Handling Doxygen for %s", input_plugin_name )

        cmd_generateUserDocu = "make docDoxygen_" + input_plugin_name

        logging.info( "CALL:  %s", cmd_generateUserDocu )
        subprocess.call( cmd_generateUserDocu, shell=True, cwd=build_dir_path )

#######################################################################################################################

# Main wrapper
#  - set log-level
#
if __name__ == "__main__":
  logging.basicConfig( level=logging.DEBUG )
  main( )
