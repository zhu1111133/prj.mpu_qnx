/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         test/test_FileSystem.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks
#include "filesystem.hpp"
#include <iostream>
#include <unistd.h>

void test_filesystem() {
    using namespace bosch::bsw;

    String test_dir = "test_dir";
    String test_file = "test_dir/test_file.txt";
    String file_content = "Hello, FileSystem!";
    String current_dir;

    // Test current_path()
    if (FileSystem::current_path(current_dir)) {
        std::cout << "Current directory: " << current_dir << "\n";
    } else {
        std::cerr << "Failed to get current directory.\n";
    }

    // Test create_directory()
    if (FileSystem::create_directory(test_dir)) {
        std::cout << "Directory created: " << test_dir << "\n";
    } else {
        std::cerr << "Failed to create directory: " << test_dir << "\n";
    }

    // Test exists() and is_directory()
    if (FileSystem::exists(test_dir) && FileSystem::is_directory(test_dir)) {
        std::cout << test_dir << " exists and is a directory.\n";
    } else {
        std::cerr << test_dir << " does not exist or is not a directory.\n";
    }

    // Test write_file()
    if (FileSystem::write_file(test_file, file_content)) {
        std::cout << "File written: " << test_file << "\n";
    } else {
        std::cerr << "Failed to write file: " << test_file << "\n";
    }

    // Test exists() and is_file()
    if (FileSystem::exists(test_file) && FileSystem::is_file(test_file)) {
        std::cout << test_file << " exists and is a file.\n";
    } else {
        std::cerr << test_file << " does not exist or is not a file.\n";
    }

    // Test read_file()
    String read_content;
    if (FileSystem::read_file(test_file, read_content)) {
        std::cout << "Read from file: " << read_content << "\n";
    } else {
        std::cerr << "Failed to read file: " << test_file << "\n";
    }

    // Test list_directory()
    Vector<String> contents = FileSystem::list_directory(test_dir);
    std::cout << "Contents of " << test_dir << ":\n";
    if (contents.empty()) {
        std::cout << "  No contents found.\n";
    } else {
        for (const auto& item : contents) {
            std::cout << "  " << item << "\n";
        }
    }

    // Test remove_file()
    if (FileSystem::remove_file(test_file)) {
        std::cout << "File removed: " << test_file << "\n";
    } else {
        std::cerr << "Failed to remove file: " << test_file << "\n";
    }

    // Clean up: Remove directory
    if (rmdir(test_dir.c_str()) == 0) {
        std::cout << "Directory removed: " << test_dir << "\n";
    } else {
        std::cerr << "Failed to remove directory: " << test_dir << "\n";
    }
}

int main() {
    test_filesystem();
    return 0;
}

