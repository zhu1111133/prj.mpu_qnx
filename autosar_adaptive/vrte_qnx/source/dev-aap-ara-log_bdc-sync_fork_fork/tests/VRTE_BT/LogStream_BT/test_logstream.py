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
    assert re.search(r"\[log level value: Error\]", out)
    assert re.search(r"\[log level value: Warn\]", out)
    assert re.search(r"\[log level value: Info\]", out)
    assert re.search(r"\[log level value: Debug\]", out)
    assert re.search(r"\[log level value: Verbose\]", out)

def do_test_logstream_stringview(out):
    assert re.search(r"\[a-a LogStringView\]", out)


def do_test_createlogger_specified_loglevel(outlog):
    # Specified "LogLevel::kFatal
    assert re.search(r"Fatal Message. Specified LogLevel:  Fatal", outlog)
    assert not re.search(r"Error Message. Specified LogLevel:  Fatal", outlog)
    assert not re.search(r"Warn Message. Specified LogLevel:  Fatal", outlog)
    assert not re.search(r"Info Message. Specified LogLevel:  Fatal", outlog)
    assert not re.search(r"Debug Message. Specified LogLevel:  Fatal", outlog)
    assert not re.search(r"Verbose Message. Specified LogLevel:  Fatal", outlog)

    # Specified "LogLevel::kError
    assert re.search(r"Fatal Message. Specified LogLevel:  Error", outlog)
    assert re.search(r"Error Message. Specified LogLevel:  Error", outlog)
    assert not re.search(r"Warn Message. Specified LogLevel:  Error", outlog)
    assert not re.search(r"Info Message. Specified LogLevel:  Error", outlog)
    assert not re.search(r"Debug Message. Specified LogLevel:  Error", outlog)
    assert not re.search(r"Verbose Message. Specified LogLevel:  Error", outlog)

    # Specified "LogLevel::kWarn
    assert re.search(r"Fatal Message. Specified LogLevel:  Warn", outlog)
    assert re.search(r"Error Message. Specified LogLevel:  Warn", outlog)
    assert re.search(r"Warn Message. Specified LogLevel:  Warn", outlog)
    assert not re.search(r"Info Message. Specified LogLevel:  Warn", outlog)
    assert not re.search(r"Debug Message. Specified LogLevel:  Warn", outlog)
    assert not re.search(r"Verbose Message. Specified LogLevel:  Warn", outlog)

    # Specified "LogLevel::kInfo
    assert re.search(r"Fatal Message. Specified LogLevel:  Info", outlog)
    assert re.search(r"Error Message. Specified LogLevel:  Info", outlog)
    assert re.search(r"Warn Message. Specified LogLevel:  Info", outlog)
    assert re.search(r"Info Message. Specified LogLevel:  Info", outlog)
    assert not re.search(r"Debug Message. Specified LogLevel:  Info", outlog)
    assert not re.search(r"Verbose Message. Specified LogLevel:  Info", outlog)

    # Specified "LogLevel::kDebug
    assert re.search(r"Fatal Message. Specified LogLevel:  Debug", outlog)
    assert re.search(r"Error Message. Specified LogLevel:  Debug", outlog)
    assert re.search(r"Warn Message. Specified LogLevel:  Debug", outlog)
    assert re.search(r"Info Message. Specified LogLevel:  Debug", outlog)
    assert re.search(r"Debug Message. Specified LogLevel:  Debug", outlog)
    assert not re.search(r"Verbose Message. Specified LogLevel:  Debug", outlog)

    # Specified "LogLevel::kVerbose
    assert re.search(r"Fatal Message. Specified LogLevel:  Verbose", outlog)
    assert re.search(r"Error Message. Specified LogLevel:  Verbose", outlog)
    assert re.search(r"Warn Message. Specified LogLevel:  Verbose", outlog)
    assert re.search(r"Info Message. Specified LogLevel:  Verbose", outlog)
    assert re.search(r"Debug Message. Specified LogLevel:  Verbose", outlog)
    assert re.search(r"Verbose Message. Specified LogLevel:  Verbose", outlog)

def do_test_LogStream_into_Variable(outlog):
    assert re.search(r"Fatal Message using LogStream in Variable stream_fatal.", outlog)
    assert re.search(r"Error Message using LogStream in Variable stream_error.", outlog)
    assert re.search(r"Warn Message using LogStream in Variable stream_warn.", outlog)
    assert re.search(r"Info Message using LogStream in Variable stream_info.", outlog)
    assert re.search(r"Debug Message using LogStream in Variable stream_debug.", outlog)
    assert re.search(r"Verbose Message using LogStream in Variable stream_verbose.", outlog)


def test_logstream():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name="LogStream_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))    

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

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

    # testLogStringView
    do_test_logstream_stringview(stdout)

    # test_CreateLogger_specified_loglevel
    do_test_createlogger_specified_loglevel(stdout)

    # testLogStreamIntoVariable
    do_test_LogStream_into_Variable(stdout)

    env.update(heap_tracer.finish(ht_state))  

