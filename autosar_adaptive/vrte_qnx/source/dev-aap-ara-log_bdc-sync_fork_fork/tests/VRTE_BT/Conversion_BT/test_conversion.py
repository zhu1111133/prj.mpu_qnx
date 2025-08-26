#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import re
import heap_tracer
import testkit

DEBUG = True

def do_test_conversion(stdout):

    assert re.search(r"\[BinFormat\( 34 \): 0b0010 0010\]", stdout)
    assert re.search(r"\[BinFormat\( 44563 \): 0b1010 1110 0001 0011\]", stdout)
    assert re.search(
        r"\[BinFormat\( 147483647 \): 0b0000 1000 1100 1010 0b0110 1011 1111 1111\]",
        stdout,
    )
    assert re.search(
        r"\[BinFormat\( 23372036854775807 \): 0b0000 0000 0101 0011 0b0000 1000 1011 1110 0b0110 0010 0110 0111 0b1111 1111 1111 1111\]",
        stdout,
    )

    assert re.search(r"\[BinFormat\( -25 \): 0b1110 0111\]", stdout)
    assert re.search(r"\[BinFormat\( -24563 \): 0b1010 0000 0000 1101\]", stdout)
    assert re.search(
        r"\[BinFormat\( -147483647 \): 0b1111 0111 0011 0101 0b1001 0100 0000 0001\]",
        stdout,
    )
    assert re.search(
        r"\[BinFormat\( -23372036854775807 \): 0b1111 1111 1010 1100 0b1111 0111 0100 0001 0b1001 1101 1001 1000 0b0000 0000 0000 0001\]",
        stdout,
    )

    assert re.search(r"\[HexFormat\( 34 \): 0x22\]", stdout)
    assert re.search(r"\[HexFormat\( 44563 \): 0xae13\]", stdout)
    assert re.search(r"\[HexFormat\( 147483647 \): 0x08ca6bff\]", stdout)
    assert re.search(
        r"\[HexFormat\( 23372036854775807 \): 0x005308be6267ffff\]", stdout
    )

    assert re.search(r"\[HexFormat\( -25 \): 0xe7\]", stdout)
    assert re.search(r"\[HexFormat\( -24563 \): 0xa00d\]", stdout)
    assert re.search(r"\[HexFormat\( -147483647 \): 0xf7359401\]", stdout)
    assert re.search(
        r"\[HexFormat\( -23372036854775807 \): 0xffacf7419d980001\]", stdout
    )


def do_test_conversion_edge_case(stdout):

    assert re.search(r"\[BinFormat\( 255 \): 0b1111 1111\]", stdout)
    assert re.search(r"\[BinFormat\( 65535 \): 0b1111 1111 1111 1111\]", stdout)
    assert re.search(
        r"\[BinFormat\( 4294967295 \): 0b1111 1111 1111 1111 0b1111 1111 1111 1111\]",
        stdout,
    )
    assert re.search(
        r"\[BinFormat\( 18446744073709551615 \): 0b1111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111\]",
        stdout,
    )

    assert re.search(r"\[BinFormat\( 127 \): 0b0111 1111\]", stdout)
    assert re.search(r"\[BinFormat\( 32767 \): 0b0111 1111 1111 1111\]", stdout)
    assert re.search(
        r"\[BinFormat\( 2147483647 \): 0b0111 1111 1111 1111 0b1111 1111 1111 1111\]",
        stdout,
    )
    assert re.search(
        r"\[BinFormat\( 9223372036854775807 \): 0b0111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111\]",
        stdout,
    )

    assert re.search(r"\[BinFormat\( -128 \): 0b1000 0000\]", stdout)
    assert re.search(r"\[BinFormat\( -32768 \): 0b1000 0000 0000 0000\]", stdout)
    assert re.search(
        r"\[BinFormat\( -2147483648 \): 0b1000 0000 0000 0000 0b0000 0000 0000 0000\]",
        stdout,
    )
    assert re.search(
        r"\[BinFormat\( -9223372036854775808 \): 0b1000 0000 0000 0000 0b0000 0000 0000 0000 0b0000 0000 0000 0000 0b0000 0000 0000 0000\]",
        stdout,
    )

    assert re.search(r"\[HexFormat\( 255 \): 0xff\]", stdout)
    assert re.search(r"\[HexFormat\( 65535 \): 0xffff\]", stdout)
    assert re.search(r"\[HexFormat\( 4294967295 \): 0xffffffff\]", stdout)
    assert re.search(
        r"\[HexFormat\( 18446744073709551615 \): 0xffffffffffffffff\]", stdout
    )

    assert re.search(r"\[HexFormat\( 127 \): 0x7f\]", stdout)
    assert re.search(r"\[HexFormat\( 32767 \): 0x7fff\]", stdout)
    assert re.search(r"\[HexFormat\( 2147483647 \): 0x7fffffff\]", stdout)
    assert re.search(
        r"\[HexFormat\( 9223372036854775807 \): 0x7fffffffffffffff\]", stdout
    )

    assert re.search(r"\[HexFormat\( -128 \): 0x80\]", stdout)
    assert re.search(r"\[HexFormat\( -32768 \): 0x8000\]", stdout)
    assert re.search(r"\[HexFormat\( -2147483648 \): 0x80000000\]", stdout)
    assert re.search(
        r"\[HexFormat\( -9223372036854775808 \): 0x8000000000000000\]", stdout
    )

def test_conversion():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "Conversion_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))    

    exit_status, stdout, stderr = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    # conversion of decimals to binary and hexadecimal
    do_test_conversion(stdout)

    # conversion of maximum/minimum values
    do_test_conversion_edge_case(stdout)

    env.update(heap_tracer.finish(ht_state))  
