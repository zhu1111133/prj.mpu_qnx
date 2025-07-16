"""
Check content of DLT messages
"""
import logging
import typing 
import pytatoo
import time

# Filters dlt messages for "PHM" application id
# To be used with `dlt.get_list_filtered` and other filter-supporting APIs of pytatoo.dlt.DltReader
phm_filter=pytatoo.dlt.filter.DltFilterAppId(filters_app_id='PHM')

def wait_for_matches(dlt : pytatoo.dlt.DltReader, find_matches: typing.List[str], amount = 1, timeoutInSeconds=15, stepInSeconds=0.5, log=False) -> bool:
    """
    Continuously checks DLT messages for given matches until either the match is found or a timeout occurs
    Precondition:
        dlt is currently tracing so that new log messages are continuously received.
        Call dlt.stop_trace() only afterwards.
    """
    start = time.time()
    elapsed = 0
    while elapsed < timeoutInSeconds:
        messages = dlt.get_list()
        # Single match required
        if amount == 1:
            if check_dlt_messages(messages,find_matches,log):
                return True
        # Multiple matches required
        else:
            found, times = check_dlt_messages_timestamps(messages,find_matches,log)
            if found and len(times) == amount:
                return True

        time.sleep(stepInSeconds)
        elapsed = time.time() - start

    # Timeout exceeded and no match found
    return False

def wait_for_matches_timestamps(dlt : pytatoo.dlt.DltReader, find_matches: typing.List[str], timeoutInSeconds=15, stepInSeconds=0.5, log=False) -> typing.Tuple[bool, typing.List[float]]:
    """
    Continuously checks DLT messages for given matches until either the match is found or a timeout occurs.
    The timestamp of the matches are returned.
    Precondition:
        dlt is currently tracing so that new log messages are continuously received.
        Call dlt.stop_trace() only afterwards.
    """
    start = time.time()
    elapsed = 0
    while elapsed < timeoutInSeconds:
        messages = dlt.get_list()
        # Match was found -> exit
        found, timestamp = check_dlt_messages_timestamps(messages,find_matches,log)
        if found:
            return True, timestamp
        time.sleep(stepInSeconds)
        elapsed = time.time() - start

    # Timeout exceeded and no match found
    return False, None

def check_dlt_messages(messages: typing.List[pytatoo.dlt.DltMessage], find_matches: typing.List[str], log=False) -> bool:
    """
    Check content of DLT messages. This function returns boolean state for matched strings.
    """
    logger = logging.getLogger()
    match_found = False

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    for message in messages:
        payload = message.payload.get_payload_as_string()
        if all(x in payload for x in find_matches):
            logger.info("Matching message found for : '%s'", "', '".join(find_matches))
            logger.info(payload)
            match_found = True

    if match_found is False:
        logger.info("NO matching message found for : '%s'", "', '".join(find_matches))

    return match_found


def check_dlt_messages_timestamps(messages: typing.List[pytatoo.dlt.DltMessage], find_matches: typing.List[str], \
    log=False) -> typing.Tuple[bool, typing.List[float]]:
    """
    Check content of DLT messages. This function returns boolean state and timestamp list for matched strings.
    """
    logger = logging.getLogger()
    match_found = False

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    timestamp = []

    for message in messages:
        payload = message.payload.get_payload_as_string()
        if all(x in payload for x in find_matches):
            logger.info("Matching message found for : '%s'", "', '".join(find_matches))
            timestamp.append(message.header.timestamp)
            logger.info("Timestamp = {:.6f}: ".format(message.header.timestamp))
            logger.info(payload)
            match_found = True

    if match_found is False:
        logger.info("NO matching message found for : '%s'", "', '".join(find_matches))

    return match_found, timestamp

def check_dlt_messages_count(messages: typing.List[pytatoo.DltLogMessage], find_matches: typing.List[str], \
    log=False) -> int:
    """
    Check content of DLT messages. This function returns boolean state and timestamp list for matched strings.
    """
    logger = logging.getLogger()

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    timestamp = []

    for message in messages:
        payload = message.payload.get_payload_as_string()
        if all(x in payload for x in find_matches):
            logger.info("Matching message found for : '%s'", "', '".join(find_matches))
            timestamp.append(message.header.timestamp)
            logger.info("Timestamp = {:.6f}: ".format(message.header.timestamp))
            logger.info(payload)

    return len(timestamp)
