/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#pragma once

#include <memory>
#include <filesystem>
#include <fstream>
#include <vector>

namespace gpus
{

namespace gpuc
{

class FileSystem
{
public:
	using path = std::filesystem::path;
	using FileSystemPtr = std::shared_ptr<FileSystem>;

	static void init(std::string exe_path);

	static FileSystemPtr get();

	FileSystem(std::string exe_path);

	std::error_code saveFile(const path &path, size_t count, const uint8_t *data);

	std::error_code readFile(const path &path, size_t offset, size_t count, uint8_t *data);

	std::error_code readNV12Image(const path &path, size_t y_plane_size, uint8_t *addr0, uint8_t *addr1);

	~FileSystem() = default;

	path m_res_dir;
	path m_bin_dir;
};

}
}
