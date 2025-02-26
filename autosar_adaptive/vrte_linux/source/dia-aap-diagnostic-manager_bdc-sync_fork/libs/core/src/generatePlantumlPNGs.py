# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
#
import sys
import os
import pathlib
import subprocess

from argparse import ArgumentParser

## Parse the command line
#  -i -I --input  -- Directory used as Input for Plantuml file search (searching for *.plantuml)
#  -t -T --type   -- Output type of generated Plantuml file. Supported: pdf, png
#  -q --quiet     -- dont print any information (not yet completed)
#  -V -v          -- print Version of the Generator Tool
#
# @return pared command line object
def __parse_arguments( ):
  parser = ArgumentParser()
  parser.add_argument("-i", "-I", "--input", dest="INPUT_DIR", help="Directory used as Input for Plantuml file search (searching for *.plantuml)", metavar="Input")
  parser.add_argument("-t", "-T", "--type", dest="OUTPUT_TYPE", help="Output type of generated Plantuml file. Supported: pdf, png", metavar="Output_Type",
                      default="png")
  parser.add_argument("-q", "--quiet", action="store_false", dest="verbose", default=False,
                      help="Don't print status messages to stdout")
  parser.add_argument("-V", "-v", "--version", help="Show program version", action="store_true")

  return parser

# documentation generator tool
cmd_plantuml_generation="plantuml"

def is_tool( f_name ):
  """Check whether `f_name` is on PATH."""

  from distutils.spawn import find_executable

  return find_executable( f_name ) is not None

def main( ):
  # check arguments
  parser = __parse_arguments( )
  args = parser.parse_args( )

  # check if generation tool is available
  if is_tool( cmd_plantuml_generation ):
    print( cmd_plantuml_generation + " is available." )
  else:
    print( cmd_plantuml_generation + " is not available." )
    sys.exit( 1 )

  inputDir="."
  args_string=""
  # check input directory
  if not args.INPUT_DIR is None:
    if os.path.isdir( args.INPUT_DIR ):
      print( "Input-Directory:  " + args.INPUT_DIR + " exists." )
      inputDir=args.INPUT_DIR
    else:
      print( "Input-Directory:  " + args.INPUT_DIR + " does not exists. Exit now!" )
      parser.print_help( sys.stderr )
      sys.exit( 1 )

  #
  # check the requested output format
  #  - png, pdf are supported
  if args.OUTPUT_TYPE.casefold() == "pdf":
    print("Output-format: PDF")
    args_string=" -pdf "
    print("Currently not supported. Needs to be clarified")
    sys.exit(1)
  elif args.OUTPUT_TYPE.casefold() == "png":
    print("Output-format: png")
    args_string=" "
  else:
    print( "Unkown filetype." )
    sys.exit( 1 )

  for txt_file in pathlib.Path( inputDir ).rglob( '*.plantuml' ):
    print("Converting: " + str( txt_file ))
    subprocess.run( [cmd_plantuml_generation, args_string, str( txt_file ) ] )

if __name__ == "__main__":
  main()
