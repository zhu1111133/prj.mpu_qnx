#!/usr/bin/env python3
#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

import analysis
import testkit

def test_Fragmentation():
    connection_details = testkit.create_connection_details()
    env, test_path, _ = testkit.initialize_test_environment()
    name = "Fragmentation_CT"
    args = []

    output_file = "_test_reports/ct_reports/" + name + "_report.txt"

    exit_status, stdout, _ = testkit.run_tests_app(name, test_path, args, env, connection_details)


    with open(output_file, 'w') as f:
        f.write(stdout)

    try:
        to_plot = stdout.split('\n\n')[3:5]

        docs_dir = '_test_reports/ct_reports/'
        dfile = '/tmp/data.txt'

        with open(dfile, 'w') as f:
            f.write(to_plot[0])
        analysis.plot_cons(dfile, docs_dir + "consecutive_allocations.png")
        analysis.plot_max(dfile, docs_dir + "max_possible_alloc.png")

        with open(dfile, 'w') as f:
            f.write(to_plot[1])
        analysis.plot_overhead(dfile, docs_dir+"actual_vs_requested.png")

    except Exception as e:
        print('Plot failed: ' + str(e)) # The desired results are only produced on QNX

    assert exit_status == 0
