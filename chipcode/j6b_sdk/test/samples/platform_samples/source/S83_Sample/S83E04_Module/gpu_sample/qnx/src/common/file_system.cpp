/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <unistd.h>

#include "file_system.hpp"
#include "gpu_sample_log.hpp"

namespace gpus
{

namespace gpuc
{

static FileSystem::FileSystemPtr fs = nullptr;

FileSystem::FileSystemPtr FileSystem::get()
{
	if (fs == nullptr) {
		SAMPLE_LOG_ERROR("File system not initialized");
	}

	return fs;
}

void FileSystem::init(std::string exe_path)
{
	fs = std::make_shared<FileSystem>(exe_path);
}

FileSystem::FileSystem(std::string exe_path)
{
	int32_t path_end_index;

	path_end_index = exe_path.find_last_of("/");
	if (path_end_index == std::string::npos) {
		throw std::invalid_argument("Parse sample bin path error");
	}

	exe_path = std::filesystem::canonical(exe_path.substr(0, path_end_index + 1));

	m_bin_dir = std::filesystem::canonical(std::filesystem::current_path() / exe_path);

	m_res_dir = std::filesystem::canonical(std::filesystem::current_path() / (exe_path + "/../../res/"));
}

std::error_code FileSystem::saveFile(const path &path, size_t count, const uint8_t *data)
{
	std::filesystem::path absolute_path = path;

	if (path.is_relative()) {
		absolute_path = std::filesystem::current_path() / path;
	}

	std::ofstream file{absolute_path, std::ios::binary | std::ios::trunc};

	if (!file.is_open()) {
		SAMPLE_LOG_ERROR("Save file failed, path: %s", absolute_path.string().c_str());
		return std::make_error_code(std::errc::no_such_file_or_directory);
	}

	file.write(reinterpret_cast<const char *>(data), count);

	SAMPLE_LOG_INFO("File has been saved, path: %s", absolute_path.string().c_str());

	return std::error_code{};
}

std::error_code FileSystem::readFile(const path &path, size_t offset, size_t count, uint8_t *data)
{
	std::error_code ec;
	std::filesystem::path absolute_path = path;

	if (path.is_relative()) {
		absolute_path = m_res_dir / path;
	}

	std::ifstream file{absolute_path, std::ios::binary | std::ios::ate};

	if (!file.is_open()) {
		SAMPLE_LOG_ERROR("Open %s failed", path.string().c_str());
		return std::make_error_code(std::errc::no_such_file_or_directory);
	}

	file.seekg(offset, std::ios::beg);
	file.read(reinterpret_cast<char *>(data), count);

	return std::error_code{};
}

std::error_code FileSystem::readNV12Image(const path &path, size_t y_plane_size, uint8_t *addr0, uint8_t *addr1)
{
	readFile(path, 0, y_plane_size, addr0);

	readFile(path, y_plane_size, y_plane_size / 2, addr1);

	return std::error_code{};
}

}
}