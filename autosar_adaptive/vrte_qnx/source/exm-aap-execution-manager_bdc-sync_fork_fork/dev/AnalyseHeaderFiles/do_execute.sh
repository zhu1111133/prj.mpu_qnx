#!/usr/bin/bash

# Simple helper script to launch the header file analysis script.

# Uncomment the task you want to perform.

doexecute_thisdir=`dirname $0`

# Create an empty directory in the home directory (to clone the repos).
# If it is not empty, the script will complain and expect you to delete the contents manually.
mkdir -p ~/empty

# Re-generate the example.json file by doing a full scan of the EXM code and cloning all the other function cluster repos and scanning them as well. This can take about 10 minutes.
# *** A build must have been performed before doing this step. ***
# python3 $doexecute_thisdir/AnalyseHeaderFiles.py -rd $doexecute_thisdir/../.. --eXcludeDirectory 1810 1911 2011 exm_config --jsonOutput $doexecute_thisdir/example.json --pictureOutput ~/headers_picture_all_files --localPath --scanRepos $doexecute_thisdir/vrte-repositories.json ~/empty

# Read in the existing example.json file and draw a picture of all the files
# python3 $doexecute_thisdir/AnalyseHeaderFiles.py --jsonOutput $doexecute_thisdir/example.json --readJson --pictureOutput ~/headers_picture_all_files

# Read in the existing example.json file and draw a picture of a specific file
# python3 $doexecute_thisdir/AnalyseHeaderFiles.py --jsonOutput $doexecute_thisdir/example.json --readJson --pictureOutput ~/headers_picture_one_file --showFile IAppInstanceWorkerNotificator.hpp

