#!/usr/bin/env bash
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	qac.sh
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
verbose=false
general_args='-d'

function print_usage {
  commands=("a" "c" "g" "p" "q" "t" "v")
  descriptions=(\
    "(a)pp_folder       Overrides the expected app_folder" \
    "(c)ommand_options  An option in the range [1, 11]" \
    "(g)eneral_args     The general arguments to given as an input to sca_tools" \
    "(p)custom_args     The custom arguments to given as an input to the specific subcommand" \
    "(q)ac_bin_path     The path to the common/bin of the qac version to be used. This will override the script set qac path. If not provided will either pick one of the default path locations or from the QAC_BIN_PATH" \
    "(v)verbose         Enables script verbose mode")

  printf "sca_tools.sh [OPTIONS] where OPTIONS are one of:"
  printf " [-%s]" "${commands[@]}"
  printf "\n"
  echo ""
  echo "  The following command parameters are available:"
  echo ""
  printf "\t%s\n" "${descriptions[@]}"
}

while getopts a:c:g:q:p:t:v: option
do
  case "${option}"
    in
    a) app_folder=${OPTARG};;
    c) command_option=${OPTARG};;
    g) general_args=${OPTARG};;
    h) print_usage;;
    p) custom_args=${OPTARG};;
    q) qac_bin_path=${OPTARG};;
    t) target=${OPTARG};;
    v) verbose="true"
      shift;;
    *) print_usage && exit 1;;
  esac
done

parsed_args=(
  "app_folder=${app_folder}"
  "command_option=${command_option}"
  "custom_args=${custom_args}"
  "general_args=${general_args}"
  "qac_bin_path=${qac_bin_path}"
  "target=${target}")

for x in ${parsed_args[@]}; do
  echo $x
done

if [[ "$verbose" -ne "" ]]; then
  set -ex
fi
#Script constants
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
cd $SCRIPT_DIR/../../ 
REPO_DIR="$(git rev-parse --show-toplevel)"
cd - #SCRIPT_DIR/../../
AVAILABLE_TARGETS=(
  "Helix20.1_Cr1.6_Standalone_Monitor_Linux"
  "Helix20.1_Cr1.6_Platform_Monitor_Linux"
  "Helix20.1_Cr1.6_Json_Linux")

  function qac_bin_default_path {
    retval="/opt/Perforce/${1}/common/bin"
    echo $retval
  }

AVAILABLE_QAC_BIN_PATHS=( \
  "$(qac_bin_default_path Helix-QAC-2020.1)")

QAC_CONFIG_JSON="${SCRIPT_DIR}/qac.json"
FIND_INCLUDES_CONFIG_JSON="${SCRIPT_DIR}/find_includes.json"

if [[ -z $FIND_CPP_OUTPUT ]]; then
  FILES_TO_FIND_INCLUDES_TXT="${SCRIPT_DIR}/PR_changes_list.txt"
else 
  FILES_TO_FIND_INCLUDES_TXT=$FIND_CPP_INPUT_LIST
fi

if [[ -z $FIND_CPP_OUTPUT ]]; then
  FILES_TO_ANALYZE_TXT="${SCRIPT_DIR}/pr_files_to_analyze.txt"

else 
  FILES_TO_ANALYZE_TXT=$FIND_CPP_OUTPUT
fi

# Script variables
if [[ -z $target ]]; then
  SELECTED_TARGET=${AVAILABLE_TARGETS[0]}
else
  SELECTED_TARGET=$target
fi

# Check for local qac_bin_path first
if [[ -z $qac_bin_path ]]; then
  # Check for environmental variable too
  if [[ $"QAC_BIN_PATH" -ne "" ]]; then
    SELECTED_QAC_BIN_PATH=${QAC_BIN_PATH}
  else
    SELECTED_QAC_BIN_PATH=${AVAILABLE_QAC_BIN_PATHS[0]}
  fi
else
  SELECTED_QAC_BIN_PATH=$qac_bin_path
fi

# Check for local app_folder first
if [[ -z $app_folder ]]; then
  # Check for environmental variable too
  if [[ $"APP_FOLDER" -ne "" ]]; then
    SELECTED_APP_FOLDER=${APP_FOLDER}
  # If nothing is set, use the default app folder in the repo
  else
    SCRIPT=$(readlink -f "$0")
    SCRIPTPATH=$(dirname "$SCRIPT")
    SELECTED_APP_FOLDER=$SCRIPTPATH/../sca_tools
  fi
else
  SELECTED_APP_FOLDER=$app_folder
fi

#Override qac_bin_path to fixed path
#SELECTED_QAC_BIN_PATH="/opt/Perforce/Helix-QAC-2020.1/common/bin"


pushd $SCRIPT_DIR

function run_find_includes 
#($datastore_filepath, $datastore_target,  $command_extra="") 
{
  datastore_filepath=$1
  datastore_target=$2
  subcommand_extra=${3:}
  python3 ${SELECTED_APP_FOLDER}/sca_tools.py ${general_args} find_includes -dp ${datastore_filepath} -dt ${datastore_target} -pr ${REPO_DIR} ${command_extra}
}


function run_sca_tools 
#($datastore_filepath, $datastore_target, $subcommand, $subcommand_extra="") 
{
  datastore_filepath=$1
  datastore_target=$2
  subcommand=$3
  subcommand_extra=${4}

  python3 ${SELECTED_APP_FOLDER}/sca_tools.py ${general_args} qac ${subcommand} -dp ${datastore_filepath} -qac ${SELECTED_QAC_BIN_PATH} -pr ${REPO_DIR} -dt ${datastore_target} ${subcommand_extra}
}

if [[ $verbose -ne "" ]]; then
  set +ex
fi


function to_lower {
  inputs=$1
  retval=$(echo ${inputs} | tr '[:upper:]' '[:lower:]')
  echo "$retval"
}

function read_from_input {
  #Read the input and convert to case insensitive
  read input
  input=$(to_lower ${input})

  retval=${input}
  echo "$retval"
}

function select_var_menu
{
  declare -a available_values=("$@")
  current_selection=${available_values[-1]}
  unset 'available_values[${#available_values[@]}-1]'
  quit_loop=""
  selection=$current_selection
  i=1
  while [[ -z "$quit_loop" ]]
  do
    for values in "${available_values[@]}"
    do
      echo "${i}: Press '${i}' for $values"
      let "i +=1"
    done
    echo "Q: Press 'Q' to go back to the previous menu."

    echo -n "Please make a selection. "
    input=$(read_from_input)
    if [[ "$input" -ne 'q' ]]; then
      echo "Input - $input"
      selection=${available_values[$input - 1]}
      break
    else
      quit_loop="true" 
    fi
  done

  retval=$selection
  echo "$retval"
}

function select_qac_menu
{
  select_var_menu ${AVAILABLE_QAC_BIN_PATHS[@]} $SELECTED_QAC_BIN_PATH
  SELECTED_QAC_BIN_PATH=$retval
}

function select_target_menu
{
  select_var_menu ${AVAILABLE_TARGETS[@]} $SELECTED_TARGET
  SELECTED_TARGET=$retval
}

function run_command
{
  command_val=$1
  is_exit_command=0
  echo "You chose option #${command_val}"
  case "$command_val" in
    1)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "create" $custom_args
      ;;

    2)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "analyze" $custom_args
      ;;

    3)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "qaview" $custom_args
      ;;

    4)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "state" $custom_args
      ;;
    5)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "qavupload" $custom_args
      ;;
    6)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "gui" $custom_args
      ;;
    7)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "analyze" "-hcb $custom_args" 
      ;;
    8)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "create" "-hsb $custom_args" 
      ;;
    9)
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "analyze" "-af $custom_args" 
      ;;
    10)
      run_find_includes $FIND_INCLUDES_CONFIG_JSON $SELECTED_TARGET "--output_file $($FILES_TO_ANALYZE_TXT) --from_list $($FILES_TO_FIND_INCLUDES_TXT) $custom_args"
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "analyze" "-al $FILES_TO_ANALYZE_TXT $custom_args" 
      ;;
    11)
      run_find_includes $FIND_INCLUDES_CONFIG_JSON $SELECTED_TARGET "$custom_args"
      run_sca_tools $QAC_CONFIG_JSON $SELECTED_TARGET "analyze" "-al $FILES_TO_ANALYZE_TXT $custom_args" 
      ;;
    t)
      select_target_menu
      ;;
    v)
      select_qac_menu
      ;;
    q)  is_exit_command=1
      ;;
    *)
      echo "Invalid option detected. ${command_val}"
  esac

  return $is_exit_command
}

function print_parameters
{
  echo "Your current target is ${SELECTED_TARGET}" 
  echo "Your current qac is ${SELECTED_QAC_BIN_PATH}" 
}


function show_menu
{
  title='SCA Tools Bash Script for OpenCV Demo'
  echo "================ $title ================"

  echo "1: Press '1' for creating a project."
  echo "2: Press '2' for running the standalone analysis."
  echo "3: Press '3' for exporting the analysis and it's reports."
  echo "4: Press '4' for exporting the state and it's reports."
  echo "5: Press '5' for uploading to qav."
  echo "6: Press '6' for opening the qac gui."
  echo "7: Press '7' for creating a baseline (new project)."
  echo "8: Press '8' for setting a baseline (new analysis)."
  echo "9: Press '9' the VS Code plugin integration."
  echo "10: Press '10' to perform an analysis only on the repo differences directly."
  echo "11: Press '11' to perform an analysis based on the git differences."
  echo "T: Press 'T' for changing the target."
  echo "V: Press 'V' for changing the qac version."
  echo "Q: Press 'Q' to quit." 

  print_parameters
}

if [[ "$command_option" -ne "" ]]; then
  print_parameters
  run_command $command_option
else 
  is_exit_command=0
  # Main loop
  while [[ ${is_exit_command} == 0 ]]
  do
    show_menu
    echo -n "Please make a selection. "
    input=$(read_from_input)
    run_command ${input}
    is_exit_command=$?
    #is_exit_command=$()
  done
fi

popd #$SCRIPT_DIR
