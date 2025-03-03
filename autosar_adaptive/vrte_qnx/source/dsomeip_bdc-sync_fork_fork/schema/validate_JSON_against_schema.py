from os import listdir

from json import (
    load,
    dumps
)

from jsonschema import validate

from typing import Optional

from logging import (
    basicConfig,
    getLogger,
    INFO
)


basicConfig(level=INFO)
log = getLogger('validate_JSON_against_schema')

result = dict()


def getJSON(filePath: str) -> Optional[dict]:
    global log
    try:
        with open(filePath, 'r') as fp:
            return load(fp)
    except Exception as e:
        log.error(f'A problem occured while reading from file {filePath}: {e}')


def get_test_files_Contents() -> list:
    return [
        getJSON(file) for file in get_generated_test_files()
    ]


def get_generated_test_files() -> list:
    return [
        f'_build/tests/BTs_DSOMEIP/{folder}/_gen/{file}'
        for folder in listdir('_build/tests/BTs_DSOMEIP')
        if folder.startswith('BT_') and "BT_API_Custom" not in folder
        for file in listdir(f'_build/tests/BTs_DSOMEIP/{folder}/_gen')
        if file.startswith('Machine') and file.endswith('.json')
    ]


def validate_JSON_against_schema(schema: dict,
                                 json_content: dict,
                                 file_name: str) -> None:
    global result, log
    try:
        validate(instance=json_content, schema=schema)
        log.info(
            f"""NO exceptions. File {file_name} is VALID against the provided schema\n""")
        result['files']['valid_files'] += 1
    except Exception as e:
        if str(e).__contains__('GATEWAY'):
            log.error('On gateway side: ')
        else:
            log.error('On SD side: ')
        message = str(e).split(':')[0]
        log.error(
            f'Exception at validating json file {file_name} against schema: {message}\n')
        result['invalid_files_exceptions'][file_name] = message


def MAIN() -> None:
    global result

    result['files'] = dict()
    result['files']['valid_files'] = 0
    result['invalid_files_exceptions'] = dict()

    schema = getJSON('schema/schema.json')

    files, fileContents = get_generated_test_files(),  get_test_files_Contents()
    for i in range(len(files)):
        validate_JSON_against_schema(
            schema=schema, json_content=fileContents[i], file_name=files[i])

    result['files']['invalid_files'] = len(
        files) - result['files']['valid_files']

    print(dumps(result, indent=5))

    if result['files']['invalid_files'] > 0:
        # exit with the status containing the number of the invalid JSON files
        exit(result['files']['invalid_files'])
    else:
        exit(0)  # no errors addresed


if __name__ == '__main__':
    MAIN()