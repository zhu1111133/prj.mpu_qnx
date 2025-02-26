# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import pytest

import os
import logging
from pathlib import Path
import shutil
import subprocess
import paramiko
import scp as SCP

# from gtestparse import GTestParse as gt

def test_runner_for_units(basic_config, start_qemu_fs1, get_ssh, get_ut):
    """Test Executor for Unit Tests"""

    ssh: paramiko.SSHClient = get_ssh
    scp = SCP.SCPClient(ssh.get_transport())
    logger = logging.getLogger()
    # testassess = gt()
    
    # Execute test in batches with shell script
    path = "/opt/vrte/share/test"

    if get_ut is None:
        # Run all tests on image
        _, pipe_out, pipe_err = ssh.exec_command(
            f"cd {path}; ./run_all_ut_batches.sh")
        for out in pipe_out:
            logger.info(out[:-1])
            if "ERROR" in out:
                is_success = False
        for err in pipe_err:
            is_success = False
            logger.info(err[:-1])

        #retrieve the csv file
        # csvfolder = os.getcwd()
        # xpectedtofail = testassess.CSVRead(csvfolder + '/_ut/XFailList.csv')

        # Fetch results, execution report and coverage information
        _, results, _ = ssh.exec_command(f"ls {path}/ut | grep -E '.xml|.txt'")
        for result in results:
            result = result[:-1]
            logger.info("Fetching result: %s", result)
            scp.get(f"{path}/ut/{result}",
                    str(basic_config.ut_reports_dir) + f"/{result}")

            # testassess.XMLParse(str(basic_config.ut_reports_dir) + f"/{result}", xpectedtofail, logger)


    else:
        # Upload and run single tests
        scp.put(
            f"_bin/VRTE_UT/{get_ut}_UT/{get_ut}_UT", "/tmp/")
        ssh.exec_command("rm -rf /tmp/*.txt")
        ssh.exec_command("rm -rf /tmp/*.xml")
        ssh.exec_command("rm -rf /tmp/*_UT")
        _, pipe_out, pipe_err = ssh.exec_command(
            f"cd /tmp; LD_LIBRARY_PATH=/opt/vrte/lib ./{get_ut}_UT --gtest_output='xml:./{get_ut}_UT_report.xml'")
        for out in pipe_out:
            logger.info(out[:-1])
        for err in pipe_err:
            logger.info(err[:-1])

        # Fetch result of single test
        try:
            scp.get(f"/tmp/{get_ut}_UT_report.xml",
                    str(basic_config.ut_reports_dir) + f"/{get_ut}_UT_report.xml")

            # testassess.XMLParse(str(basic_config.ut_reports_dir) + f"/{result}", logger)


        
        except Exception:
            logger.warning("Google test report was NOT generated.")
        try:
            scp.get("/tmp/MON.txt", str(basic_config.ut_reports_dir) + "/MON.txt")
        except Exception:
            logger.info("CTC code coverage was NOT generated.")

    # Generate code coverage
    ctc_sym_file = Path.cwd().joinpath(
        "_bin", "VRTE_UT", "coverage", "ALL.sym")
    ctc_mon_txt_file = Path.cwd().joinpath(
        "_test_reports", "_ut_reports", "MON.txt")
    ctc_mon_dat_file = Path.cwd().joinpath(
        "_test_reports", "_ut_reports", "MON.dat")
    ctc_exclude_files = "*/tests/*"
    ctc_html_output = Path.cwd().joinpath("CTCHTML")

    # For details refer to CTC user guide
    # -ff       Function coverage
    # -fd       Decision coverage
    # -fc       Condition covearge
    # -fmcdc    MC/DC coverage
    ctc_coverage_setting = "-fd"
    # Coverage threshold
    ctc_coverage_threshold = "80"

    commands_gen_coverage = [
        ". ./activate.sh",
        f"ctc2dat -i {str(ctc_mon_txt_file)} -o {str(ctc_mon_dat_file)}",
        f"ctcpost {ctc_coverage_setting} {str(ctc_sym_file)} {str(ctc_mon_dat_file)} -nf '{ctc_exclude_files}' -p - | ctc2html -t {ctc_coverage_threshold} -nsb; "
        f"ctcpost -fd {str(ctc_sym_file)} {str(ctc_mon_dat_file)} -nf '{ctc_exclude_files}' -x {ctc_html_output}/CTC_Index.xml"
    ]

    logger.info("Generate code coverage ...")
    for command in commands_gen_coverage:
        logger.info(command)

    try:
        command_gen_coverage = "; ".join(commands_gen_coverage)
        subprocess.run(command_gen_coverage, shell=True, check=True)
        if ctc_html_output.exists():
            shutil.copytree(ctc_html_output,
                            basic_config.ut_coverage_dir, dirs_exist_ok=True)
            shutil.rmtree(ctc_html_output)
            logger.info("Code coverage generated into folder %s",
                        basic_config.ut_coverage_dir)
    except Exception:
        logger.info("Code coverage could NOT be generated (ctc)")



    # testassess.CheckXpeckToFail(xpectedtofail, logger)

    # for entry in testassess.all_test:
    #     all_test.append(entry)

    # logger.info(all_test)
    return