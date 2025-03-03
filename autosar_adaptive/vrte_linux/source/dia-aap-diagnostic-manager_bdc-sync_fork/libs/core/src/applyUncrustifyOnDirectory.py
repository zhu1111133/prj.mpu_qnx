# \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
#
import sys
import os
import subprocess
import pathlib

from argparse import ArgumentParser

## Parse the command line
#  -b -B --backup -- Should we create a backup of the changed file
#  -c -C --config -- Config file used by uncrustify
#  -i -I --input  -- Directory used as Input
#  -t -T --tool   -- Path to uncrustify e.g. if it is not in system path
#
# @return parsed command line object
def __parse_arguments( ):
  parser = ArgumentParser()
  parser.add_argument( "-b", "-B", "--backup", dest="UNCRUSTIFY_BACKUP", help="Create Backup of beautified file.", metavar="False",
                      default=False )
  parser.add_argument( "-c", "-C", "--config", dest="UNCRUSTIFY_CONFIG", help="Config file for uncrustify.", metavar="uncrustify.cfg",
                      default="uncrustify.cfg" )
  parser.add_argument( "-i", "-I", "--input", dest="INPUT_DIR", help="Input directory of uncrustify.", metavar="Input",
                      required=True )
  parser.add_argument( "-t", "-T", "--tool", dest="UNCRUSTIFY_TOOL", help="Path to uncrustify", metavar="uncrustify.exe" )
  parser.add_argument( "-q", "--quiet", action="store_false", dest="verbose", default=False,
                      help="Don't print status messages to stdout" )
  parser.add_argument( "-V", "-v", "--version", help="Show program version", action="store_true" )

  return parser


## Check if a Tool exists
#
# @param[in] f_Name -- Name of the executable (with path if it is not in system path)
#
# @return True if executable is found, otherwise False 
def is_tool( f_Name ):
  """Check whether `f_Name` is on PATH."""

  from distutils.spawn import find_executable

  return find_executable( f_Name ) is not None



## Main function
def main( ):
  cmd_uncrustify="uncrustify"

  # check arguments
  parser = __parse_arguments( )
  args = parser.parse_args( )

  # do we have a user defined path to uncrustify
  if args.UNCRUSTIFY_TOOL is not None:
    cmd_uncrustify = args.UNCRUSTIFY_TOOL

  # check if generation tool is available
  if is_tool( cmd_uncrustify ):
    print( cmd_uncrustify + " is available." )
  else:
    print( cmd_uncrustify + " is not available." )
    sys.exit( 1 )

  input_dir_path = os.path.normpath( args.INPUT_DIR )

  # check input directory
  if os.path.isdir( input_dir_path ):
    print( "Input-Directory:  " + input_dir_path + " exists." )
  else:
    print( "Input-Directory:  " + input_dir_path + " does not exist. Exit now!" )
    parser.print_help( sys.stderr )
    sys.exit( 1 )

  # check if config file for uncrustify exists
  if os.path.isfile( args.UNCRUSTIFY_CONFIG ):
    print( "Config file:  " + args.UNCRUSTIFY_CONFIG + " exists." )
  else:
    print( "Config file does not exist." )
    parser.print_help( sys.stderr )
    sys.exit( 1 )

  # define the path
  currentDirectory = pathlib.Path( input_dir_path )
  # define the pattern
  # Pattern for all User Documentation related files
  currentPattern_H   = "*.h"
  currentPattern_CPP = "*.cpp"

  cmd_uncrustifyParameter = " --replace -c " + args.UNCRUSTIFY_CONFIG + " "

  # check if want to create backups
  if not args.UNCRUSTIFY_BACKUP:
     cmd_uncrustifyParameter = cmd_uncrustifyParameter + " --no-backup "

  # get all header files
  files = list( currentDirectory.rglob( currentPattern_H ) )
  # get all source files
  files.extend( currentDirectory.rglob( currentPattern_CPP ) )

  # Walk through all files
  for currentFile in sorted( files ):
    currentFile_Path = pathlib.Path( currentFile ).resolve( )
    print( "CurrentFile: " + str( currentFile_Path ) )
    print( "Win        : " + str( pathlib.PureWindowsPath( currentFile_Path ) ).replace(" ", "\\ ")  )
    cmdline_uncrustify = "\"" + cmd_uncrustify + "\" " + cmd_uncrustifyParameter + " \"" + str( currentFile_Path ) + "\" "
    print("Calling: " + cmdline_uncrustify)

    subprocess.call( cmdline_uncrustify, shell=True )


if __name__ == "__main__":
  main( )