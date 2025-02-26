# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#

import sys
import os
import re
import subprocess
import pathlib
from argparse import ArgumentParser

# for logger
import logging

VERSION=1.0

#######################################################################################################################

## Parse the command line
#  -i -I --input  -- Input UT executable
#  -o -O --output -- Directory used as Output for User Documentation
#  -n -N --nm     -- nm tool can be provided to the script
#  -q --quiet     -- dont print any information (not yet completed)
#  -V -v          -- print Version of the Generator Tool
#
# @return pared command line object
def __parse_arguments( ):
  parser = ArgumentParser( )
  parser.add_argument( "-o", "-O", "--output", dest="OUTPUT_DIR", help="Output directory for Scripts.", metavar="Output" )
  parser.add_argument( "-i", "-I", "--input", dest="INPUT_FILE", help="UT executable.", metavar="dia_Test_UT",
                      required=True )
  parser.add_argument( "-n", "-N", "--nm", dest="NM_TOOL", help="nm tool executable.", metavar="/bin/nm",
                      required=False )
  parser.add_argument( "-q", "--quiet", action="store_false", dest="verbose", default=False,
                      help="Don't print status messages to stdout" )
  parser.add_argument( "-V", "-v", "--version", help="Show program version", dest="SHOW_VERSION", action="store_true" )

  return parser

#######################################################################################################################

## Get version of this script
#
# @return version number
def __get_version( ):
   return str( VERSION )

#######################################################################################################################

## Check if the provided tool is available on the system (in PATH)
#
# @param[in] f_Name -- Tool we want to vaildate if it is available
#
# @return True if the tool is available, otherwise return False
def __is_tool( f_Name ):
   from distutils.spawn import find_executable

   return find_executable( f_Name ) is not None

#######################################################################################################################

##
#
# @param[in] f_Exec        -- Unit Test script file (main file)
# @param[in] f_OutputDir   -- where should scripts be stored
# @param[in] f_SubTest     -- Name of the new subscript
#
# @return no return statement
def createScript( f_Exec, f_OutputDir, f_SubTest ):
   logging.info( "f_Exec      %s", f_Exec )
   logging.info( "f_OutputDir %s", f_OutputDir )
   logging.info( "f_SubTest   %s", f_SubTest )

   # Get directory
   tmp_path = os.path.dirname( f_Exec )
   # Get executable
   tmp_exec = os.path.basename( f_Exec )
   # remove '.' from end
   tmp_sub  = f_SubTest.replace( ".","" )
   # create file name for the script
   tmp_newExec = tmp_exec + "_" + tmp_sub + "_UT"
   # create complete path for new script
   tmp_outFile = os.path.join( f_OutputDir, tmp_newExec )

   logging.info( "Writing script to: %s", tmp_outFile )

   # open file
   file_handler = open( tmp_outFile, 'w', newline='\n' )
   # Write script commands into file
   file_handler.write( "#!/bin/sh \n" )
   file_handler.write( "# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.\n" )
   file_handler.write( "# \n\n" )
   file_handler.write( "./" + tmp_exec + " --gtest_filter=" + f_SubTest + ".* $@ \n" )
   file_handler.write( "exit $? \n" )

   # close file
   file_handler.close( )
   # make file executable
   os.chmod( tmp_outFile, 0o775 )

#######################################################################################################################

## Main function
#
def main( ):
   # check arguments
   parser = __parse_arguments( )
   args   = parser.parse_args( )

   if args.SHOW_VERSION:
      print( "Version: " + __get_version( ) )
      sys.exit( 0 )

   # nm tool
   cmd_nm="nm"
   if args.NM_TOOL:
      cmd_nm = args.NM_TOOL

   # get executable from arguments (since this is a required argument, we don't have to check if it set.)
   ut_exe = os.path.normpath( args.INPUT_FILE )

   # check input executable
   if os.path.isfile( ut_exe ):
      logging.info( "Input-File:  %s exists.", ut_exe )
   else:
      logging.error( "Input-File:  %s does not exists. Exit now!.", ut_exe )
      parser.print_help( sys.stderr )
      sys.exit( 1 )

   # check output directory
   output_dir_path = ""

   if( args.OUTPUT_DIR ):
      if os.path.isdir( args.OUTPUT_DIR ):
         output_dir_path = os.path.normpath( args.OUTPUT_DIR )
         # check output directory
         if os.path.isdir( output_dir_path ):
            logging.info( "Output-Directory: %s exists.", output_dir_path )
         else:
            logging.error( "Output-Directory: %s does not exists. Exit now!", output_dir_path )
            parser.print_help( sys.stderr )
            sys.exit( 1 )
      else:
         logging.error( "Output-Directory: %s is not an directory. Exit now!", str( args.OUTPUT_DIR ) )
         parser.print_help( sys.stderr )
         sys.exit( 1 )
   else:
      output_dir_path = os.path.dirname( ut_exe )
      logging.warning( "Output directory is not provided. Script will be written to executable location." )
      logging.warning( "  Output directory: %s", output_dir_path )

   # check if nm tool is available
   if __is_tool( cmd_nm ):
      logging.info( cmd_nm + " is available." )
   else:
      logging.fatal( cmd_nm + " is not available." )
      sys.exit( 1 )

   ## nm
   if True:
      cmd_nm_str = cmd_nm + " -C " + ut_exe
      logging.info( "Calling command: %s", str( cmd_nm_str ) )

      # get all UTs within this executable
      output = subprocess.check_output( cmd_nm_str, shell=True ).decode('utf-8')

      # splitting the output so that 
      # we can parse them line by line 
      output = output.split( "\n" )

      logging.debug( "Checking line now" )
      # check output line
      for line in output:
         subString = "::SetUp()"

         if subString not in line:
            continue
         if not line.rstrip( ).endswith( subString ):
            continue
         
         logging.debug( "match: %s", line )

         lineSplitted = line.split( " " )

         # check length of splittet string
         if len( lineSplitted ) >= 3:
            logging.debug( "Complete line (splitted) we will use 2nd element later: {}".format( ' '.join( map( str, lineSplitted ) ) ) )
            # we can ignore lines starting with 'testing'
            startsWithGtestSubClasses = lineSplitted[2].startswith( 'testing' )

            if not startsWithGtestSubClasses:
               # Split line on "::"
               classLineSplit = lineSplitted[2].split( "::" )
               # check we splitted at least 2 parts
               if len( classLineSplit ) > 1:
                  # get index of class name
                  index = len( classLineSplit ) - 2
                  logging.debug( "Create script for line: %s", classLineSplit[index] )
                  createScript( ut_exe, output_dir_path, classLineSplit[index] )
               else:
                  logging.info( "Ignored: %s", classLineSplit )
            else:
               logging.info( "Ignored: %s", lineSplitted )
         else:
            logging.fatal( line + " is not well formed." )
   else:
      ## executable
      # add parameter to list all included UTs
      ut_cmd = ut_exe + " --gtest_list_tests "

      logging.info( "Calling command: %s", str( ut_cmd ) )

      # get all UTs within this executable
      output = subprocess.check_output( ut_cmd, shell=True ).decode( 'utf-8' )

      logging.debug( "------------------------" )

      # splitting the output so that 
      # we can parse them line by line 
      output = output.split( "\n" )

      # check output line
      for line in output:
         startsWithDigit = line[:1].isdigit( )
         startsWithBuildTime = line.startswith( '' )

         if startsWithDigit:
            logging.debug( "REMOVED: %s", line )
         elif ":" in line:
            logging.debug( "REMOVED: %s", line )
         else:
            if "." in line:
               logging.debug( "Create script for line: %s", line )
               createScript( ut_exe, output_dir_path, line )
            else:
               # can be ignored
               logging.debug( "SUBTEST: %s", line )
      logging.debug( "------------------------" )

#######################################################################################################################

if __name__ == "__main__":
   logging.basicConfig( level=logging.DEBUG )
   main( )

#######################################################################################################################