# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH and ETAS GmbH, 2023. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
from pathlib import Path
from conftest import *
import shutil
import subprocess
from pytatoo.target.machine_client import MachineClient, ConnectionDetails
from pytatoo.fs.fs_remote_scp import FsRemoteScp


def test_runner_for_units(
    basic_config: BasicConfig,
    machine_client_fs1: MachineClient,
    connection_details_fs1: ConnectionDetails,
    get_ut,
):
    """Test Executor for Unit Tests"""

    logger = logging.getLogger()
    is_success: bool = True

    # Execute test in batches with shell script
    path: str = "/opt/vrte/tests/VRTE_UT"
    if get_ut is None:
        # Run all tests on image
        pipe_out, pipe_err, _ = machine_client_fs1.execute(
            f"cd {path}; ./run_all_ut_batches.sh"
        )
        for out in pipe_out:
            logger.info(out)
            if "ERROR" in out:
                is_success = False
        for err in pipe_err:
            is_success = False
            logger.info(err)

        assert is_success is True
    else:
        # clean up potential leftovers from previous runs
        machine_client_fs1.execute("rm -rf /tmp/*.txt")
        machine_client_fs1.execute("rm -rf /tmp/*.xml")
        machine_client_fs1.execute("rm -rf /tmp/*_UT")
        machine_client_fs1.execute(
            f"rm -rf /opt/vrte/tests/{basic_config.root_test_location}/results/*"
        )

        # Upload and run single tests
        with FsRemoteScp(connection_details_fs1) as scp:
            scp.upload(
                Path(f"_bin/tests/{basic_config.root_test_location}/{get_ut}_UT/{get_ut}_UT"),
                Path("/tmp"),
            )
        pipe_out, pipe_err, _ = machine_client_fs1.execute(
            f"cd /tmp; LD_LIBRARY_PATH=/opt/vrte/lib ./{get_ut}_UT --gtest_output='xml:/opt/vrte/tests/{basic_config.root_test_location}/results/{get_ut}_UT_report.xml'"
        )
        for out in pipe_out:
            logger.info(out)
        for err in pipe_err:
            logger.info(err)

        try:
            machine_client_fs1.execute(
                f"mv /tmp/MON.txt /opt/vrte/tests/{basic_config.root_test_location}/results/MON.txt"
            )
        except Exception:
            logger.info(
                "No MON.txt file found - Code coverage cannot be created for single Test execution."
            )

    # Generate code coverage
    ctc_sym_file: Path = Path.cwd().joinpath("_bin", "tests", "VRTE_UT", "coverage", "ALL.sym")
    ctc_mon_txt_file: Path = Path.cwd().joinpath("_test_reports", "_ut_reports", "MON.txt")
    ctc_mon_dat_file: Path = Path.cwd().joinpath("_test_reports", "_ut_reports", "MON.dat")
    ctc_exclude_file_pattern: str = "*/tests/*"
    ctc_html_output: Path = Path.cwd().joinpath("CTCHTML")

    # Get MON.txt file for code coverage generation up front
    with FsRemoteScp(connection_details_fs1) as scp:
        try:
            scp.download(
                Path(
                    f"/opt/vrte/tests/{basic_config.root_test_location}/results/MON.txt"
                ),
                basic_config.reports_dir,
            )
        except Exception:
            logger.info("No MON.txt file found - CTC code coverage was NOT generated.")

    # Get function-cluster-unittest_reports.txt
    with FsRemoteScp(connection_details_fs1) as scp:
        try:
            scp.download(
                Path(
                    f"/opt/vrte/tests/{basic_config.root_test_location}/ut/function-cluster-unittest_reports.txt"
                ),
                basic_config.reports_dir,
            )
        except Exception:
            logger.info("No function-cluster-unittest_reports.txt file found.")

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
        f"ctcpost {ctc_coverage_setting} {str(ctc_sym_file)} {str(ctc_mon_dat_file)} -nf '{ctc_exclude_file_pattern}' -p - | ctc2html -t {ctc_coverage_threshold} -nsb; "
        f"ctcpost -fd {str(ctc_sym_file)} {str(ctc_mon_dat_file)} -nf '{ctc_exclude_file_pattern}' -x {ctc_html_output}/CTC_Index.xml",
    ]

    logger.info("Generate code coverage ...")
    for command in commands_gen_coverage:
        logger.info(command)

    try:
        command_gen_coverage = "; ".join(commands_gen_coverage)
        subprocess.run(command_gen_coverage, shell=True, check=True)
        if ctc_html_output.exists():
            shutil.copytree(
                ctc_html_output, basic_config.coverage_dir, dirs_exist_ok=True
            )
            shutil.rmtree(ctc_html_output)
            logger.info(
                "Code coverage generated into folder %s", basic_config.coverage_dir
            )
    except Exception:
        logger.info("Code coverage could NOT be generated (ctc)")
