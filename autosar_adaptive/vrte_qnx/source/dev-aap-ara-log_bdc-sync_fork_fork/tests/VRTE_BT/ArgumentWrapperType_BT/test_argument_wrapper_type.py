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

def test_argument_wrapper_type():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "ArgumentWrapperType_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(r"\[boolean:0\]", stdout)
    assert re.search(r"\[1\]", stdout)
    assert re.search(r"\[stringview:StringView\]", stdout)
    assert re.search(r"\[StringView\]", stdout)
    assert re.search(r"\[const char\*:This data is used for testing\]", stdout)
    assert re.search(r"\[span<byte>:2a'2b'2c'2d\]", stdout)
    assert re.search(r"\[2a'2b'2c'2d\]", stdout)
    assert re.search(r"\[ui8:127:units\]", stdout)
    assert re.search(r"\[ui16:32767:units\]", stdout)
    assert re.search(r"\[ui32:2147483647:units\]", stdout)
    assert re.search(r"\[ui64:9223372036854775807:units\]", stdout)
    assert re.search(r"\[i8:-127:units\]", stdout)
    assert re.search(r"\[i16:-32767:units\]", stdout)
    assert re.search(r"\[i32:-2147483647:units\]", stdout)
    assert re.search(r"\[i64:-9223372036854775807:units\]", stdout)
    assert re.search(r"\[float:12.7124:units\]", stdout)
    assert re.search(r"\[double:1.27891e\+07:units\]", stdout)
    assert re.search(r"\[ui8:127\]", stdout)
    assert re.search(r"\[127\]", stdout)
    assert re.search(r"\[i8:-127\]", stdout)
    assert re.search(r"\[-127\]", stdout)
    assert re.search(r"\[float:12.7124\]", stdout)
    assert re.search(r"\[12.7124\]", stdout)
    assert re.search(r"\[double:1.27891e\+07\]", stdout)
    assert re.search(r"\[double:1.27891e\+07\]", stdout)
    assert re.search(r"\[Area:17:m\/s\]", stdout)
    assert re.search(r"\[Amount:17091\]", stdout)
    assert re.search(r"\[19\]", stdout)
    assert re.search(r"\[Area:17:m/s\]", stdout)

    env.update(heap_tracer.finish(ht_state))
