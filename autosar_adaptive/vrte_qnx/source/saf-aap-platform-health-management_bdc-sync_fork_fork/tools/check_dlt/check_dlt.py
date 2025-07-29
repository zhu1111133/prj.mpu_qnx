#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# Copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

"""Check content of DLT messages.

Wrapper for pytatoo dlt functions to avoid code duplication across test cases.
"""
import logging
import time
from enum import Enum
from typing import List, Tuple

import pytatoo
from pytatoo.dlt.filter import DltFilterPayloadTextAnd

# Filters dlt messages for "PHM" application id
# To be used with `dlt.get_list_filtered` and other filter-supporting APIs of pytatoo.dlt.DltReader
phm_filter=pytatoo.dlt.filter.DltFilterAppId(filters_app_id='PHM')


def wait_for_messages(dlt : pytatoo.dlt.DltReader, substrings: List[str], count : int =1,
                      timeout_seconds : float =15, step_seconds : float =0.1) -> List[pytatoo.dlt.DltMessage]:
    """Waits until at least a certain number of messages have been received that match all required substrings.

    Precondition:
        dlt is currently tracing so that new log messages are continuously received.
        Call dlt.stop_trace() only afterwards.

    :param dlt: The dlt reader.
    :param substrings: List of substrings. Each matched message must contain all those substrings.
    :param count: The minimum number of expected matches.
    :param timeout_seconds: The total timeout in seconds.
    :param step_seconds: The number of seconds between fetching of dlt messages.
    :return: Returns the list of messages that match all substrings, also if less messages were found than expected.
    """
    filter_instance = DltFilterPayloadTextAnd(filters_text=substrings)
    timeout_expire: float = time.time() + timeout_seconds
    dlt_messages = []

    while len(dlt_messages) < count and time.time() < timeout_expire:
        dlt_messages = dlt.wait_for_messages_simple_filter(filters=[filter_instance], timeout=(timeout_seconds/count))
        time.sleep(step_seconds)
    for message in dlt_messages:
        logging.info('MATCH %.6f: %s', message.header.timestamp, message.payload.get_payload_as_string())
    return dlt_messages

class CountBehavior(Enum):
    """Controls the behavior for expected number of matches.

    EXACT:    Expect the exact number of matches and fails if there are more matches.
    AT_LEAST: Expect at least the given number of matches but tolerate if there are even more matches.
    """
    EXACT=1
    AT_LEAST=2

def wait_for_matches(dlt : pytatoo.dlt.DltReader, substrings: List[str], count : int = 1,
                     count_behavior : CountBehavior =CountBehavior.AT_LEAST, timeout_seconds : float =15, step_seconds : float =0.1) -> bool:
    """Waits until a certain number of messages have been received that match all required substrings.

    Precondition:
        dlt is currently tracing so that new log messages are continuously received.
        Call dlt.stop_trace() only afterwards.

    :param dlt: The dlt reader.
    :param substrings: List of substrings. Each matched message must contain all those substrings.
    :param count: The number of expected matches.
    :param count_behavior: Specifies whether `count` is a minimum or an exact number (default: minimum).
    :param timeout_seconds: The total timeout in seconds.
    :param step_seconds: The number of seconds between fetching of dlt messages.
    :return: True if the expected number of matches were found until the timeout, else False.
    """
    matching_messages = wait_for_messages(dlt, substrings, count, timeout_seconds, step_seconds)
    if len(matching_messages) > count:
        return (count_behavior == CountBehavior.AT_LEAST)
    if len(matching_messages) < count:
        return False
    return True

def wait_for_matches_timestamps(dlt : pytatoo.dlt.DltReader, substrings: List[str], count : int = 1,
                                count_behavior : CountBehavior =CountBehavior.AT_LEAST, timeout_seconds : float =15, step_seconds : float =0.1) -> Tuple[bool, List[float]]:
    """Waits until matching messages are received and returns their timestamps.

    Precondition:
        dlt is currently tracing so that new log messages are continuously received.
        Call dlt.stop_trace() only afterwards.

    :param dlt: The dlt reader.
    :param substrings: List of substrings. Each matched message must contain all those substrings.
    :param count: The number of expected matches.
    :param count_behavior: Specifies whether `count` is a minimum or an exact number (default: minimum).
    :param timeout_seconds: The total timeout in seconds.
    :param step_seconds: The number of seconds between fetching of dlt messages.
    :return: (True, list of timestamps) if the expected number of matches were found until the timeout, else (False, list of timestamp matches)
    """

    matching_messages = wait_for_messages(dlt, substrings, count, timeout_seconds, step_seconds)
    timestamps = []
    for msg in matching_messages:
        timestamps.append(msg.header.timestamp)

    if len(matching_messages) > count:
        return (count_behavior == CountBehavior.AT_LEAST), timestamps
    if len(matching_messages) < count:
        return False, timestamps

    return True, timestamps

def check_dlt_messages(messages: List[pytatoo.dlt.DltMessage], substrings: List[str]) -> bool:
    """Checks whether messages match a list of substrings.

    :param messages:  The list of messages to check.
    :param substrings: List of substrings. Each matched message must contain all those substrings.
    :return: True if any message matches all substrings, else False.
    """
    filter_instance = DltFilterPayloadTextAnd(filters_text=substrings)
    matches = filter_instance.do_filter(messages)
    for message in matches:
        logging.info('MATCH %.6f: \"%s\"', message.header.timestamp, message.payload.get_payload_as_string())
    return len(matches) > 0

def check_dlt_messages_timestamps(messages: List[pytatoo.dlt.DltMessage], substrings: List[str]) -> Tuple[bool, List[float]]:
    """Checks whether messages match a list of substrings and returns their timestamps.

    :param messages: The list of messages to check.
    :param substrings: List of substrings. Each matched message must contain all those substrings.
    :return: (True, list of timestamps) if any message matches all substrings, else (False, [])
    """
    filter_instance = DltFilterPayloadTextAnd(filters_text=substrings)
    matches = filter_instance.do_filter(messages)
    timestamps=[]
    for message in matches:
        logging.info('MATCH %.6f: %s', message.header.timestamp, message.payload.get_payload_as_string())
        timestamps.append(message.header.timestamp)
    return len(matches) > 0, timestamps
