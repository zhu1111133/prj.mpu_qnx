/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "custom_option_parser.hpp"
#include "gpu_sample_log.hpp"

namespace gpus
{

namespace gpuc
{

CustomOptionParser::CustomOptionParser()
{}

CustomOptionParser::CustomOptionParser(const CustomOptionParser &parser)
{
	for (auto parser_data : parser.option_data_) {
		option_data_.insert(parser_data);
	}
}

CustomOptionParser::CustomOptionParser(int32_t argc, const char ** argv)
	: m_argc(argc)
	, m_argv(argv)
{}

void CustomOptionParser::insertOption(shared_data data)
{
	if (option_data_.find(data->option) != option_data_.end()) {
		SAMPLE_LOG_ERROR("There is already an identical option, %s : %s!\n",
				 data->option.c_str(),
				 option_data_[data->option]->description.c_str());
		exit(EXIT_FAILURE);
	}

	option_data_.insert(std::make_pair(data->option, data));
}

std::optional<std::variant<int32_t, std::string>> CustomOptionParser::getOptionValue(std::string option)
{
	return option_data_[option]->value;
}

void CustomOptionParser::setOptionValue(std::string option, std::optional<std::variant<int32_t, std::string>> value)
{
	if (option_data_.find(option) == option_data_.end()) {
		SAMPLE_LOG_ERROR("There is no option: %s!", option.c_str());
		return;
	}

	if ((std::holds_alternative<std::int32_t>(option_data_[option]->value.value()) &&
	     std::holds_alternative<std::int32_t>(value.value())) ||
	    (std::holds_alternative<std::string>(option_data_[option]->value.value()) &&
	     std::holds_alternative<std::string>(value.value()))) {
		option_data_[option]->value = value;
	}
}

void CustomOptionParser::parseOption(int32_t argc, const char ** argv)
{
	const int32_t equal_sign_str_length = 1;

	if (argc == 0 || argv == nullptr) {
		argc = m_argc;
		argv = m_argv;
	}

        for (uint32_t arg_index = 1; arg_index < argc; ++arg_index) {
		std::string input_arg(argv[arg_index]);
                std::optional<std::string> input_str = findOptionStr(input_arg);

		if (!input_str.has_value()) {
			SAMPLE_LOG_ERROR("Got an unkown argument!\n");
			printUsage();
			exit(EXIT_FAILURE);
		}

		switch (option_data_[input_str.value()]->val_type) {
		case DATA_TYPE_NONE:
			option_data_[input_str.value()]->value = 1;
			break;
		case DATA_TYPE_STR:
			option_data_[input_str.value()]->value =
				input_arg.substr(option_data_[input_str.value()]->option.length() + equal_sign_str_length);
			break;
		case DATA_TYPE_INT:
			option_data_[input_str.value()]->value =
				std::stoi(input_arg.substr(option_data_[input_str.value()]->option.length() + equal_sign_str_length));
			break;
		default:
			SAMPLE_LOG_ERROR("Got an invalid value type!\n");
			printUsage();
			exit(EXIT_FAILURE);
		}
        }
}

void CustomOptionParser::setExitOption(std::string option)
{
	m_exit_option_ = option;
}

std::optional<std::string> CustomOptionParser::findOptionStr(std::string arg)
{
	if (m_exit_option_ == arg) {
		printUsage();
		exit(EXIT_SUCCESS);
	}

        for (const auto& option_pair : option_data_) {
                if (arg.length() >= option_pair.first.length() &&
                    arg.substr(0, option_pair.first.length()) == option_pair.first) {
			if (arg.length() > option_pair.first.length() &&
			    arg.substr(option_pair.first.length(), 1) != "=") {
				continue;
			}
                        return option_pair.first;
                }
        }

	SAMPLE_LOG_WARNING("Got an invalid value: %s!", arg.c_str());
	return std::nullopt;
}

void CustomOptionParser::printUsage()
{
	for (auto& option_pair : option_data_) {
		std::cerr << option_pair.second->description
			  << std::endl;
	}
}

void CustomOptionParser::printValue()
{
	int32_t tmp = 0;
	for (auto& option_pair : option_data_) {
		std::cerr << option_pair.first;
		if (option_pair.second->val_type == DATA_TYPE_NONE) {
			std::cerr << std::endl;
			continue;
		}
		std::cerr << "=";
		if (std::holds_alternative<std::int32_t>(option_pair.second->value.value())) {
			std::cerr << std::get<std::int32_t>(option_pair.second->value.value()) << std::endl;
		} else if (std::holds_alternative<std::string>(option_pair.second->value.value())) {
			std::cerr << std::get<std::string>(option_pair.second->value.value()) << std::endl;
		} else {
			std::cerr << "NA" << std::endl;
		}
	}
}

}
}
