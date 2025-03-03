#!/usr/bin/python3 -u

####################################################################################################
#                                    cov-runner.py
#
# A python script to run a Coverity analysis for a given build command.
# It is a wrapper script which runs several Coverity commands before and after the
# build command.
#
# Example: cov-runner.py --mode analysis ./ci
#
#   Runs "cov-build ./ci", followed by cov-anaylze and cov-commit-defects.
#
# Example: cov-runner.py --mode desktop ./ci
#
#    Runs "cov-build ./ci", followed by cov-run-desktop.
#
# Options:
#
# --mode "analysis|desktop"
# --branch <name> (mandatory)
# --domain "autosar|multi" (mandatory)
# --filelist <file>
# --variant <name> (mandatory)
# --misra-config <file>
# --dry-run
#
# Used environment variables:
#
# BUILD_ID (optional): used to populate the snapshot description
# COVERITY_USER (optional)
# COVERITY_PASSWORD (optional)
#
# The analysis result is uploaded as a snapshot only if COVERITY_USER and
# COVERITY_PASSWORD are given.
#
# Copyright Robert Bosch Car Multimedia GmbH 2020. All rights reserved.
####################################################################################################

import argparse
import os
import requests
import subprocess
import sys

from shutil import copyfile
from urllib.parse import urlparse

def is_windows():
    return sys.platform.startswith('win32')

def get_env(key, default_ = ""):
    if key in os.environ:
        return os.environ[key]
    else:
        return default_

parser = argparse.ArgumentParser()
parser.add_argument("--mode", choices=["analysis", "desktop"], default="analysis")
requiredNamed = parser.add_argument_group('required named arguments')
requiredNamed.add_argument("--branch")
requiredNamed.add_argument("--domain", choices=["autosar", "multi"])
requiredNamed.add_argument("--variant")
parser.add_argument('command', nargs=argparse.REMAINDER)
parser.add_argument("--dry-run", action='store_true')
parser.add_argument("--misra-config")
parser.add_argument("--filelist")
args = parser.parse_args()

assert args.branch
assert args.command
assert args.domain
assert args.variant

branch = args.branch
domain = args.domain
variant = args.variant
BUILD_COMMAND = ' '.join(args.command)
DRY_RUN = args.dry_run
mode = args.mode
filelist = args.filelist

if mode == "desktop":
    assert(filelist)

COVERITY_DIR = get_env("COVERITY_DIR", "/opt/cov-analysis-linux64-2021.03")
if is_windows():
    COVERITY_DIR = get_env("COVERITY_DIR", "C:\\Programs\\Coverity_2021.03\\Coverity Static Analysis")
COVERITY_BIN = os.path.join(COVERITY_DIR, "bin")
COVERITY_HOST = get_env("COVERITY_HOST", "rb-cmsca1p.de.bosch.com")
COVERITY_PORT = get_env("COVERITY_PORT", "8443")
COVERITY_STREAM = "gac-idc-" + branch + "-" + domain + "_" + variant.lower()
##COVERITY_STREAM = branch
COVERITY_OUTPUT_DIR = os.path.join(os.getcwd(), "coverity")
COVERITY_CONFIG_FILE = os.path.join(COVERITY_OUTPUT_DIR, "coverity_config_" + domain + ".xml")
COVERITY_AK_FILE = os.path.join(COVERITY_OUTPUT_DIR, "coverity_authkey.txt")
COVERITY_USER = get_env('COVERITY_USER', None) + "@bosch.com"
COVERITY_PASSWORD = get_env('COVERITY_PASSWORD', None)
COVERITY_COMMIT_DESCRIPTION = "BUILD_ID='{}'".format(get_env("BUILD_ID"))
COVERITY_COMMIT_VERSION = get_env("BUILD_ID")
COVERITY_ENABLE_MISRA_CHECKER = domain == "autosar"
COVERITY_ENABLE_CERT_CHECKER = domain == "autosar"
COVERITY_LICENSE_FILE = os.path.join(COVERITY_BIN, "license.dat")
COVERITY_PROJECT = COVERITY_STREAM
##COVERITY_TRIAGE_STORE = "GM_VCU"
COVERITY_TRIAGE_STORE = "GAC-IDC"
# TODO: pass log filename from outside
COVERITY_DESKTOP_LOG_FILE = "coverity_desktop_" + domain + "_" + variant + ".log"

# requires COVERIY_DIR to be set
misra_config_file = "\"" + os.path.join(COVERITY_DIR, "config", "MISRA", "MISRA_c2012_7.config") + "\""
if args.misra_config is not None:
    misra_config_file = args.misra_config

contact_coverity_server = COVERITY_USER and COVERITY_PASSWORD

def configure_coverity():
    if not DRY_RUN and not os.path.exists(COVERITY_LICENSE_FILE):
        exit("Abort -- Missing license file: {}".format(COVERITY_LICENSE_FILE))

    if not DRY_RUN and not os.path.isdir(COVERITY_OUTPUT_DIR):
        os.mkdir(COVERITY_OUTPUT_DIR)

    if domain == "autosar":
        call(coverityConfigureCommand("--template --compiler ccv850.exe --comptype green_hills"))
        call(coverityConfigureCommand("--template --compiler cxv850.exe --comptype green_hills"))
    else:
        call(coverityConfigureCommand("--gcc"))
        call(coverityConfigureCommand("--compiler qcc --comptype qnxcc --template"))
        call(coverityConfigureCommand("--clang"))
        call(coverityConfigureCommand("--compiler ccache --comptype prefix"))
        # compiler for Java
        call(coverityConfigureCommand("--java"))
        # compiler for QNX
        call(coverityConfigureCommand("--template  --compiler aarch64-unknown-nto-qnx7.0.0-g++"))

def coverityConfigureCommand(params):
    s = cov_binary("cov-configure") + " --config " + COVERITY_CONFIG_FILE + " " + params
    return s

def coverityBuildCommand():
    s = cov_binary("cov-build") + " --dir " + COVERITY_OUTPUT_DIR + \
        " --config " + COVERITY_CONFIG_FILE + " --append-log"
    if COVERITY_ENABLE_MISRA_CHECKER or COVERITY_ENABLE_CERT_CHECKER:
        # Enables emitting of complementary information for compliance checkers such as MISRA checkers.
        # Selecting this option results in a slower build capture but a faster analysis, and it should be
        # applied when using compliance checkers. The default value is --no-emit-complementary-info.
        # see https://rb-cmsca1q.de.bosch.com:8443/doc/en/cov_command_ref.html#option_complementary-info
        s = s + " --emit-complementary-info"
    s = s + " " + BUILD_COMMAND
    return s

def analysisOptions():
    # see https://inside-docupedia.bosch.com/confluence/x/8W5GRg
    s =  ["--enable-virtual", "--enable-fnptr", "--security", "--concurrency",
        "--enable-callgraph-metrics", "--rule", "--disable-parse-warnings", "--enable-exceptions",
        "--handle-badalloc", "--disable-fb"]
    if COVERITY_ENABLE_MISRA_CHECKER:
        s = s + [" --coding-standard-config", misra_config_file]
    if COVERITY_ENABLE_CERT_CHECKER:
        s = s + ["--coding-standard-config", "\"" + os.path.join(COVERITY_DIR, "config", "coding-standards", "cert-c", "cert-c-all.config") + "\""]
    return s

def coverityAnalyzeCommand():
    # Configuration according to https://inside-docupedia.bosch.com/confluence/x/8W5GRg
    return cov_binary("cov-analyze") + " --config " + COVERITY_CONFIG_FILE + " --dir " + COVERITY_OUTPUT_DIR + \
        " --strip-path " + os.getcwd() + " --jobs auto " + ' '.join(analysisOptions())

def coverityAuthKeyCommand():
    return cov_binary("cov-manage-im") + " --user " + COVERITY_USER + " --password " + COVERITY_PASSWORD + \
        " --host " + COVERITY_HOST + " --port " + COVERITY_PORT + " --ssl --mode auth-key --create " + \
        " --output-file " + COVERITY_AK_FILE

def covertiyCheckProjectPresenceCommand():
    return cov_binary("cov-manage-im") + " --user " + COVERITY_USER + " --password " + COVERITY_PASSWORD + \
        " --host " + COVERITY_HOST + " --port " + COVERITY_PORT + " --ssl " + \
        " --mode projects --show --name " + COVERITY_PROJECT

def coverityCreateProjectCommand():
    return cov_binary("cov-manage-im") + " --user " + COVERITY_USER + " --password " + COVERITY_PASSWORD + \
        " --host " + COVERITY_HOST + " --port " + COVERITY_PORT + " --ssl " + \
        " --mode projects --add --set name:" + COVERITY_PROJECT

def covertiyCheckStreamPresenceCommand():
    return cov_binary("cov-manage-im") + " --user " + COVERITY_USER + " --password " + COVERITY_PASSWORD + \
        " --host " + COVERITY_HOST + " --port " + COVERITY_PORT + " --ssl " + \
        " --mode streams --show --name " + COVERITY_STREAM

def coverityCreateStreamCommand():
    return cov_binary("cov-manage-im") + " --user " + COVERITY_USER + " --password " + COVERITY_PASSWORD + \
        " --host " + COVERITY_HOST + " --port " + COVERITY_PORT + " --ssl " + \
        " --mode streams --add --set name:" + COVERITY_STREAM + " --set triage:" + COVERITY_TRIAGE_STORE

# see https://community.synopsys.com/s/question/0D53400003sYSRuCAO/is-it-possible-to-create-a-new-stream-under-a-project-using-command-line-optionsi-can-create-a-project-using-covmanageim-mode-projects-host-update-name-proja
def coverityLinkStreamToProject():
    return cov_binary("cov-manage-im") + " --user " + COVERITY_USER + " --password " + COVERITY_PASSWORD + \
        " --host " + COVERITY_HOST + " --port " + COVERITY_PORT + " --ssl " + \
        "--mode projects --update --name " + COVERITY_PROJECT + " --insert stream:" + COVERITY_STREAM

# see cov-manage-im --host localhost --port 8080 --user <user name> --password <password>  --mode projects --update --name project_name --insert stream:stream_name
def coverityCommitCommand():
    return cov_binary("cov-commit-defects") + " --dir " + COVERITY_OUTPUT_DIR + " --host " + COVERITY_HOST + \
        " --port " + COVERITY_PORT + " --ssl --stream " + COVERITY_STREAM + " --auth-key-file " + COVERITY_AK_FILE + \
        " --description \"" + COVERITY_COMMIT_DESCRIPTION + "\" --version \"" + COVERITY_COMMIT_VERSION + "\""

def readFileList():
    with open(filelist, 'r') as f:
        return f.read().splitlines()

def coverityDesktopCommand(outputFile):
    return [cov_binary("cov-run-desktop"),
        "--config", COVERITY_CONFIG_FILE,
        "--dir", COVERITY_OUTPUT_DIR,
        "--host", COVERITY_HOST,
        "--port", COVERITY_PORT,
        "--ssl",
        "--auth-key-file", COVERITY_AK_FILE,
        "--stream", COVERITY_STREAM,
        # exit with error when new defects are found
        # see https://rb-cmsca1q.de.bosch.com:8443/doc/en/cov_command_ref.html#exit1-if-defects
        "--exit1-if-defects", "true",
        # present-in-reference option suppresses issues present in stream on server, see
        # see https://rb-cmsca1q.de.bosch.com:8443/doc/en/cov_command_ref.html#present-in-reference
        "--present-in-reference", "false",
        # Don't set the defect owner for new defects
        # see https://rb-cmsca1q.de.bosch.com:8443/doc/en/cov_command_ref.html#set-new-defect-owner
        "--set-new-defect-owner", "false",
        "--strip-path", os.getcwd(),
        # We may pass file from the patch set which are not captured (files which we do not build)
        "--ignore-uncapturable-inputs", "true",
        "--text-output", outputFile] + analysisOptions()

def runCoverityDesktop():
    has_coverity_findings = False
    # log file with all the the results,
    logfile_name = COVERITY_DESKTOP_LOG_FILE
    # log file for a single cov-run-desktop invocation
    part_logfile_name = logfile_name + ".part"

    # 1. create a list of commands (we may reach the max command length if we have many files in the
    # list and would therefore reach the max command line length)
    commands = []
    command = ' '.join(coverityDesktopCommand(part_logfile_name))
    for s in readFileList():
        # check if we reach max line length
        if (len(command) + 1 + len(s)) > 8191:
            commands = commands + [command]
            command = ' '.join(coverityDesktopCommand(part_logfile_name))

        command = command + " " + s

    commands = commands + [command]

    # 2. create the log file to collect the logs from cov-desktop calls
    dest = open(logfile_name, "w")

    # 3. call the commands
    for c in commands:
        try:
            call(c)
        except:
            has_coverity_findings = True

        # Append Coverity logs to the concatenated log file
        if os.path.isfile(part_logfile_name):
            src = open(part_logfile_name, "r")
            dest.write(src.read())
            src.close()
            os.remove (part_logfile_name)

    dest.close()

    # 4. remove log file if empty
    if not has_coverity_findings:
        os.remove(logfile_name)

    # 5. return findings status
    return has_coverity_findings

def cov_binary(b):
    assert COVERITY_BIN

    postfix = ""
    if is_windows():
        postfix = ".exe"
    s = os.path.join(COVERITY_BIN, b + postfix)
    if ' ' in COVERITY_BIN:
        return '"' + s + '"'
    else:
        return s

def mask_secret(s,secret):
    if secret is not None:
        return s.replace(secret, "********")
    else:
        return s

def mask_secrets(s):
    return mask_secret(mask_secret(s, COVERITY_USER), COVERITY_PASSWORD)

def call(exec_name):
    print(mask_secrets(exec_name))
    if not DRY_RUN:
        subprocess.check_call(exec_name, shell=True)

def download(url, dest):
    r = requests.get(url, auth=(COVERITY_USER,COVERITY_PASSWORD))
    r.raise_for_status()
    with open(dest, 'wb') as out:
        for bits in r.iter_content():
            out.write(bits)

def stream_is_present():
    try:
        call(covertiyCheckStreamPresenceCommand())
        return True
    except:
        return False

def project_is_present():
    try:
        call(covertiyCheckProjectPresenceCommand())
        return True
    except:
        return False

def is_valid_filelist(f):
    return (os.path.isfile(f) and os.path.getsize(f) > 0)

#
# main
#

if __name__ == "__main__":
    if mode == "analysis":
        configure_coverity()

        #if contact_coverity_server:
        #    if not project_is_present():
        #        call(coverityCreateProjectCommand())
        #    if not stream_is_present():
        #        call(coverityCreateStreamCommand())
        #        call(coverityLinkStreamToProject())
        #else:
        #    print("Skip project and stream creation as COVERITY_USER or COVERITY_PASSWORD is not set")

        call(coverityBuildCommand())
        call(coverityAnalyzeCommand())

        if contact_coverity_server:
            call(coverityAuthKeyCommand())
            call(coverityCommitCommand())
        else:
            print("Skip committing defects as COVERITY_USER or COVERITY_PASSWORD is not set")
    else:
        if mode == "desktop":
            # Remove a log file from a previous run
            if (os.path.isfile(COVERITY_DESKTOP_LOG_FILE)):
                print("Removing " + COVERITY_DESKTOP_LOG_FILE)
                os.remove(COVERITY_DESKTOP_LOG_FILE)
            # changed files can't be calculated on manifest only changes.
            # skip the Coverity analysis in such a case and run a regular build.
            # cov-run-desktop requires a list of files to be analysed.
            if is_valid_filelist(filelist):
                configure_coverity()
                if contact_coverity_server:
                    call(coverityAuthKeyCommand())
                call(coverityBuildCommand())
                runCoverityDesktop()
            else:
                print ("No file list available in this review, probably a manifest only change, skipping Coverity analysis, just building.")
                call(BUILD_COMMAND)
        else:
            exit("Abort -- Invalid mode: {}".format(mode))
