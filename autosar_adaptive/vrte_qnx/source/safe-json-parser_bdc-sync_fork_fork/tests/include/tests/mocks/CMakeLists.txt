# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# include header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${test_target_name}-include PRIVATE
    mock_json_factory.h
    mock_json_input.h
    mock_json_parser.h
    mock_json_parser_base.h
    mock_json_storer.h
)
