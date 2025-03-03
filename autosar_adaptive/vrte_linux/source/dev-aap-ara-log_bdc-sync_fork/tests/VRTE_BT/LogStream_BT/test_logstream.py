#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import re

from funtatoo import utils


def do_test_logstream_type_representation(out):

    assert re.search(
        r"\[data: 127 -127 32767 -32767 2147483647 -2147483647 9223372036854775807 -9223372036854775807\]",
        out,
    )
    assert re.search(r"\[some std::uint8_t number in hex: 0x7f\]", out)
    assert re.search(r"\[some negative std::int8_t number in hex: 0x81\]", out)
    assert re.search(r"\[some std::uint16_t number in hex: 0x7fff\]", out)
    assert re.search(r"\[some negative std::int16_t number in hex: 0x8001\]", out)
    assert re.search(r"\[some std::uint32_t number in hex: 0x7fffffff\]", out)
    assert re.search(r"\[some negative std::int32_t number in hex: 0x80000001\]", out)
    assert re.search(r"\[some std::uint64_t number in hex: 0x7fffffffffffffff\]", out)
    assert re.search(
        r"\[some negative std::int64_t number in hex: 0x8000000000000001\]", out
    )
    assert re.search(r"\[some std::uint8_t number in bin: 0b0111 1111\]", out)
    assert re.search(r"\[some negative std::int8_t number in bin: 0b1000 0001\]", out)
    assert re.search(
        r"\[some std::uint16_t number in bin: 0b0111 1111 1111 1111\]", out
    )
    assert re.search(
        r"\[some negative std::int16_t number in bin: 0b1000 0000 0000 0001\]", out
    )
    assert re.search(
        r"\[some std::uint32_t number in bin: 0b0111 1111 1111 1111 0b1111 1111 1111 1111\]",
        out,
    )
    assert re.search(
        r"\[some negative std::int32_t number in bin: 0b1000 0000 0000 0000 0b0000 0000 0000 0001\]",
        out,
    )
    assert re.search(
        r"\[some std::uint64_t number in bin: 0b0111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111\]",
        out,
    )
    assert re.search(
        r"\[some negative std::int64_t number in bin: 0b1000 0000 0000 0000 0b0000 0000 0000 0000 0b0000 0000 0000 0000 0b0000 0000 0000 0001\]",
        out,
    )


def do_test_logstream_custom_types(out):

    assert re.search(
        r"\[1 2 bla 1.23 Hello world 0 1 MyCustomStruct{ someInt: 1234 someText: myData someFloat: 3.333 }\]",
        out,
    )
    assert re.search(
        r"\[myData2:  MyCustomStruct{ someInt: 255 someText: myData2 someDouble: 685.589 }\]",
        out,
    )
    assert re.search(r"\[message builder... 123 one more part.\]", out)
    assert re.search(r"\[this is a new message using last stream object\]", out)


def do_test_logstream_errorcode_type(out):

    assert re.search(
        r"\[ErrorCode Type: ErrorDomain: Core, ErrorCode: 137, ErrorMessage: Invalid meta model shortname\]",
        out,
    )


def do_test_logstream_loglevel(out):
    assert re.search(r"\[log level value: Fatal\]", out)


def test_logstream(connect_to_target):

    client, env, path, _ = connect_to_target
    exit_status, stdout, _ = utils.run_test(
        client, env=env, path=path, name="LogStream_BT"
    )

    assert exit_status == 0
    assert len(stdout) != 0

    # testTypeRepresentation
    do_test_logstream_type_representation(stdout)

    # testsCustomTypes
    do_test_logstream_custom_types(stdout)

    # testErrorCodeType
    do_test_logstream_errorcode_type(stdout)

    # testLogLevel
    do_test_logstream_loglevel(stdout)
