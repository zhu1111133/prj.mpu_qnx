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

/// @file         examples/test_ZipArchive.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks
#include <iostream>
#include <fstream>
#include "filesystem.hpp"  // 包含 FileSystem 的头文件
#include "ziparchive.hpp" // 包含 ZipArchive 的头文件
#include "typesdefine.hpp"

using namespace bosch::bsw;

void create_test_environment(const String& base_dir) {
    // 创建测试文件夹结构
    if (!FileSystem::create_directory(base_dir)) {
        std::cerr << "Failed to create base directory\n";
        return;
    }

    // 创建子目录
    String sub_dir = base_dir + "/subdir";
    FileSystem::create_directory(sub_dir);

    // 创建测试文件
    FileSystem::write_file(base_dir + "/file1.txt", "This is file1.");
    FileSystem::write_file(sub_dir + "/file2.txt", "This is file2.");
}

int main() {
    String test_dir = "test_folder";
    String zip_file = "test_archive.zip";

    // Step 1: 创建测试环境
    create_test_environment(test_dir);

    // Step 2: 初始化 ZipArchive
    Archive::Ptr archive = std::make_unique<ZipArchive>();
    if (!archive->open(zip_file, 'w')) {
        std::cerr << "Failed to open archive\n";
        return 1;
    }

    // // Step 3: 添加文件夹到归档
    // if (archive->add_folder_to_archive(test_dir)) {
    //     std::cout << "Successfully added folder to archive.\n";
    // } else {
    //     std::cerr << "Failed to add folder to archive.\n";
    // }
    archive->add_folder_to_archive("/log/ASW");
    archive->add_folder_to_archive("/log/BSW");
    archive->add_folder_to_archive("/cache/update/carota/dalogs");

    // Step 4: 关闭归档
    archive->close();

    // Step 5: 清理测试环境
//    FileSystem::remove_file(zip_file);
    FileSystem::remove_file(test_dir + "/file1.txt");
    FileSystem::remove_file(test_dir + "/subdir/file2.txt");
    FileSystem::remove_file(test_dir + "/subdir");
    FileSystem::remove_file(test_dir);

    return 0;
}
