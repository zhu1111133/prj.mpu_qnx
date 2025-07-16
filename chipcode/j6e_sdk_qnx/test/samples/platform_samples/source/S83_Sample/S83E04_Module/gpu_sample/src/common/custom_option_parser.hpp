/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#pragma once

#include <iostream>
#include <string>
#include <cstdint>
#include <memory>
#include <optional>
#include <type_traits>
#include <unordered_map>
#include <variant>

namespace gpus
{

namespace gpuc
{

class CustomOptionParser
{
public:
	CustomOptionParser();
	CustomOptionParser(int32_t argc, const char ** argv);
	CustomOptionParser(const CustomOptionParser &paser);

	enum DataType {
		DATA_TYPE_NONE,
		DATA_TYPE_STR,
		DATA_TYPE_INT,
		DATA_TYPE_INVALID,
	};

	struct Data
	{
		Data(std::string option,
		     std::string description = "",
		     DataType val_type = DATA_TYPE_INVALID,
		     std::optional<std::variant<int32_t, std::string>> value = std::nullopt)
			: option(option)
			, description(description)
			, val_type(val_type)
			, value(value)
		{}
		std::string option;
		std::string description;
		DataType val_type;
		std::optional<std::variant<int32_t, std::string>> value;
	};

	using shared_data = std::shared_ptr<Data>;

	void insertOption(std::shared_ptr<Data> data);

	std::optional<std::variant<int32_t, std::string>> getOptionValue(std::string option);

	void setOptionValue(std::string option, std::optional<std::variant<int32_t, std::string>> value);

	void parseOption(int32_t argc = 0, const char** argv = nullptr);

	void setExitOption(std::string option);

	void printUsage(void);

	void printValue(void);

protected:

	int32_t m_argc;

	const char **m_argv;

	std::string m_exit_option_;

	std::optional<std::string> findOptionStr(std::string arg);

	std::unordered_map<std::string, shared_data> option_data_;
};
}
}