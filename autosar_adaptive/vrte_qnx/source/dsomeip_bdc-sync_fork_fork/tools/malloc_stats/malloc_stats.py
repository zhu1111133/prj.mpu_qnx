import os
import sys
from pathlib import Path
from typing import Optional, List, Dict
import pandas
import pandas as pd
import logging

MALLOC_STATS_FILE = 'malloc_stats*.log'


class LineMarkers:
    TEST_START = '*** Malloc stats for '
    TEST_END = '***'
    PROCESS_START = 'someip_domain_gateway'
    FUNCTION_START = '*MALLOC_STATS* '


def get_data_frame(directory: str):
    logger = logging.getLogger()
    logger.info('Reading malloc_stats.log files from %s', directory)
    pdir = Path(directory)
    if not pdir.is_dir():
        message = f'Directory {pdir} does not exist!'
        sys.exit(message)
    files = pdir.rglob(MALLOC_STATS_FILE)
    records: List[Dict] = []
    for current_file in files:
        with open(current_file, 'r') as f:
            current_test: Optional[str] = None
            current_process: Optional[str] = None
            for line in f:
                if line.startswith(LineMarkers.TEST_START):
                    current_test = line[len(
                        LineMarkers.TEST_START):-len(LineMarkers.TEST_END) - 1]
                    continue
                if line.startswith(LineMarkers.PROCESS_START):
                    current_process = line[:-1]
                    continue
                if line.startswith(LineMarkers.FUNCTION_START):
                    current_function_data = line[len(
                        LineMarkers.FUNCTION_START):]
                    fn_values = current_function_data.split(' ')
                    current_function = {'function': fn_values[0], 'count': int(fn_values[1]),
                                        'min_size': int(fn_values[2]),
                                        'max_size': int(fn_values[3]),
                                        'total_size': int(fn_values[4])}
                    records.append(
                        {'test': current_test, 'process': current_process, **current_function, 'file': current_file})
    df = pd.DataFrame.from_records(records)
    return df


def get_outliers():
    script_directory = Path(os.path.dirname(os.path.abspath(sys.argv[0])))
    outliers_path = script_directory / 'outliers.txt'
    if not outliers_path.is_file():
        message = f'{outliers_path} does not exist!'
        sys.exit(message)
    with open(outliers_path, 'r') as outliers_file:
        # filter empty lines and comments
        lines = [line.strip() for line in outliers_file.readlines()]
        lines = [line for line in lines if line and not line.startswith('#')]
        return '|'.join(lines)


def overview(df: pandas.DataFrame):
    # Remove outliers
    outliers = get_outliers()
    calloc_malloc = df.loc[df['function'].isin(['malloc', 'calloc']) &
                           (~df['test'].str.contains(outliers))]
    print('Found', len(calloc_malloc), "processes (excluding outliers)")
    call_count_per_process = calloc_malloc.groupby(
        ['test', 'process'])['count'].sum().to_frame()
    total_size_per_process = calloc_malloc.groupby(
        ['test', 'process'])['total_size'].sum().to_frame()
    pd.set_option('display.float_format', lambda x: '%.5f' % x)
    print("Mean calloc+malloc call count:", call_count_per_process.mean())
    print("Mean calloc+malloc total size:", total_size_per_process.mean())
    print("\nAll records:")
    print(df.to_string())


def main(directory: str):
    df = get_data_frame(directory)
    overview(df)


if __name__ == '__main__':
    malloc_stats_directory = sys.argv[1] if len(sys.argv) > 1 else os.getcwd()
    main(malloc_stats_directory)
