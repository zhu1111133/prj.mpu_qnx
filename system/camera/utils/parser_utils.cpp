#include <iostream>
#include <stdio.h>
#include <stdexcept>
#if defined(__QNX__)
#include <process.h>
#else
#include <syscall.h>
#endif
#include <regex>
#include "parser_utils.hpp"
#include "file_utils.hpp"
#include "logger.hpp"

option_parser::option_parser()
    : m_sampleBinpath(BIN_PATH_STR_MAX_LENGTH, '\0')
    , m_totalFrames(0)
    , m_benchmark_thread_run(false)
    , m_count(0)
    , m_exit_num(EXIT_SUCCESS)
{
    int32_t length_back = 0;
    int32_t path_end_index = 0;

#if defined(__QNX__)
    main_thread_id = gettid();
#else
    main_thread_id = syscall(SYS_gettid);
#endif

#if defined(__QNX__)
    std::ifstream file("/proc/self/exefile");
    std::getline(file, m_sampleBinpath);
#else
    length_back = readlink("/proc/self/exe", const_cast<char *>(m_sampleBinpath.c_str()), BIN_PATH_STR_LENGTH);
#endif
    if (length_back >= BIN_PATH_STR_LENGTH) {
        std::cout << "length_back: " << length_back << " BIN_PATH_STR_LENGTH: " << BIN_PATH_STR_LENGTH << std::endl;
        throw std::invalid_argument("Parse sample bin path error");
    }
    std::cout << "m_sampleBinpath 1: " << m_sampleBinpath << std::endl;

    path_end_index = m_sampleBinpath.find_last_of(sample_path_sufix);
    if (path_end_index == std::string::npos) {
        std::cout << m_sampleBinpath << ", can't find " << sample_path_sufix << std::endl;
        throw std::invalid_argument("Parse sample bin path error");
    }
    m_sampleBinpath = m_sampleBinpath.substr(0, path_end_index + BIN_PATH_SUFIX_LENGTH);
    std::cout << "m_sampleBinpath 2: " << m_sampleBinpath << std::endl;

}

option_parser::option_parser(int32_t argc, char** argv)
    : m_sampleBinpath(BIN_PATH_STR_MAX_LENGTH, '\0')
    , m_totalFrames(0)
    , m_app_cmd(argv[0])
    , m_benchmark_thread_run(false)
    , m_count(0)
    , m_exit_num(EXIT_SUCCESS)
{
    int32_t length_back = 0;
    int32_t path_end_index = 0;

#if defined(__QNX__)
    main_thread_id = gettid();
#else
    main_thread_id = syscall(SYS_gettid);
#endif

#if defined(__QNX__)
    std::ifstream file("/proc/self/exefile");
    std::getline(file, m_sampleBinpath);
#else
    length_back = readlink("/proc/self/exe", const_cast<char *>(m_sampleBinpath.c_str()), BIN_PATH_STR_LENGTH);
    if (length_back >= BIN_PATH_STR_LENGTH) {
        std::cout << "length_back: " << length_back << " BIN_PATH_STR_LENGTH: " << BIN_PATH_STR_LENGTH << std::endl;
        throw std::invalid_argument("Parse sample bin path error");
    }
#endif
    std::cout << "m_sampleBinpath 1: " << m_sampleBinpath << std::endl;

    path_end_index = m_sampleBinpath.find_last_of(sample_path_sufix);
    if (path_end_index == std::string::npos) {
        std::cout << m_sampleBinpath << ", can't find " << sample_path_sufix << std::endl;
        throw std::invalid_argument("Parse sample bin path error");
    }
    m_sampleBinpath = m_sampleBinpath.substr(0, path_end_index + BIN_PATH_SUFIX_LENGTH);
    std::cout << "m_sampleBinpath 2: " << m_sampleBinpath << std::endl;

    for (int32_t i = BIN_PATH_INDEX + 1; i < argc; ++i) {
        for (int32_t j = 0; j < MAX_OPTIONS_NUM; ++j) {
            get_option(j, std::string(argv[i]));
        }
    }

    check_option();
}

option_parser::~option_parser()
{
    m_benchmark_thread_run = false;

    if (m_benchmark_thread.joinable()) {
        m_benchmark_thread.join();
    }

    if (m_options[BENCHMARK].val > 0 && m_options[MAX_FPS].val > 0) {
        if (m_benchmark_fps_thread.joinable()) {
            m_benchmark_fps_thread.join();
        }

        pthread_cond_destroy(&m_cond);
        pthread_mutex_destroy(&m_mutex);
    }

    if (m_exit_num != EXIT_SUCCESS) {
        exit(m_exit_num);
    }
}

void option_parser::get_option(int32_t option_index, std::string arg)
{
    int32_t pos = -1;
    const int32_t space_str_length = 1;

    if ((pos = arg.find(m_options[option_index].option)) != -1) {
        if (m_options[option_index].has_arg) {
            try {
                if(m_options[option_index].val_type == optionValueType::DOUBLE) {
                    m_options[option_index].val = std::stod(arg.substr(pos +
                                                m_options[option_index].option.length()
                                                + space_str_length));
                    std::cout << "option index: " << option_index << " val: " << m_options[option_index].val << std::endl;
                } else if(m_options[option_index].val_type == optionValueType::STRING) {
                    std::string str_val = arg.substr(pos +
                                                m_options[option_index].option.length()
                                                + space_str_length);
                    {
                        std::cout << "option index: " << option_index << " val: " << str_val << std::endl;
                        std::smatch result;
                        std::regex pattern("\\d+");
                        while (regex_search(str_val, result, pattern)) {
                            for (const auto& x : result) {
                                int number = std::stoi(x);
                                if (number >= 0 && number <= 10) {
                                    m_options[option_index].val_list.push_back(number);
                                    LogW << number;
                                }
                            }
                            str_val = result.suffix();
                        }
                    }
                }
            } catch(std::invalid_argument&) {
                print_usage();
                throw std::invalid_argument("Parse arguments error");
            }
        } else if (arg == m_options[HELP].option) {
            print_usage();
            exit(0);
        }
    }
}
void option_parser::print_usage()
{
    for (auto option : m_options) {
        std::cout << option.option
              << ": "
              << option.description
              << std::endl;
    }
}

void option_parser::check_option()
{
    if (m_options[BENCHMARK].val < 0) {
        throw std::invalid_argument("benchmark value should be a positive number or 0");
    }
    if (m_options[DUMP_IMAGE].val != 0 && m_options[WINSYS_TYPE].val < 3 && m_options[BENCHMARK].val != 0) {
        throw std::invalid_argument("You can't dump image and benchmark at the same time, when winsys type is not no_winsys!");
    }
    if (m_options[DUMP_IMAGE].val != 0 && m_options[WINSYS_TYPE].val == (int32_t)winSysType::WAYLAND) {
        throw std::invalid_argument("Dump image is only supported in gles: gbm, vulkan: no_winsys");
    }

    // when check_option success and the test mode is benchmark, create an thread to monitor process info
    if (m_options[BENCHMARK].val > 0) {
        prepare_benchmark();
    }
}

void option_parser::prepare_benchmark()
{
    int32_t ret;
    pthread_condattr_t attr;

    m_benchmark_thread_run = true;

    if (m_options[MAX_FPS].val > 0) {
        ret = pthread_condattr_init(&attr);
        if (ret != 0) {
            #if defined (__QNX__)
                throw std::system_error(errno, std::system_category());
            #else
                throw std::system_error();
            #endif
        }

        ret = pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
        if (ret != 0) {
            #if defined (__QNX__)
                throw std::system_error(errno, std::system_category());
            #else
                throw std::system_error();
            #endif
        }

        ret = pthread_cond_init(&m_cond, &attr);
        if (ret != 0) {
            ret = pthread_condattr_destroy(&attr);
        }

        ret = pthread_condattr_destroy(&attr);
        if (ret != 0) {
            #if defined (__QNX__)
                throw std::system_error(errno, std::system_category());
            #else
                throw std::system_error();
            #endif
        }

        ret = pthread_mutex_init(&m_mutex, nullptr);
        if (ret != 0) {
            #if defined (__QNX__)
                throw std::system_error(errno, std::system_category());
            #else
                throw std::system_error();
            #endif
        }

        m_benchmark_fps_thread = std::thread(&option_parser::benchmark_fps_limit_thread, this);
    }

    m_benchmark_thread = std::thread(&option_parser::benchmark_thread, this);
}

void option_parser::benchmark_fps_limit_thread()
{
    int32_t one_thousand_milliseconds = 1000;

    while (m_benchmark_thread_run) {

        std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int32_t>(one_thousand_milliseconds / m_options[MAX_FPS].val)));

        pthread_mutex_lock(&m_mutex);

        ++m_count;

        pthread_cond_signal(&m_cond);

        pthread_mutex_unlock(&m_mutex);
    }
}

void option_parser::benchmark_thread()
{
    struct Benchmark_info {
        enum Benchmark_info_index {
            CPU,
            FPS,
            TOTAL_FRAMES,
            TOTAL_INFO
        };
        std::string description;
        double val;
    } benchmark_info[Benchmark_info::TOTAL_INFO] = {
        {
            "CPU(\%)",
            0.0,
        },
        {
            "FPS",
            0.0,
        },
        {
            "Total frames",
            0.0
        }
    };
    size_t max_sys_command_str_len = 300;
    std::string sys_command = "top -c -b -n 1 | grep " + std::to_string(main_thread_id) + " | awk '{print $9}'";
    std::string sys_command_ret(max_sys_command_str_len, '\0');
    int32_t loop_times = 0;
    const int32_t thread_sleep_time_for_top = 2; // 2 seceonds
    std::ios_base::fmtflags oldfmtflags;

    while (m_benchmark_thread_run) {
        // get cpu info
        ++loop_times;
        do_sys_command(sys_command.c_str(), const_cast<char *>(sys_command_ret.c_str()), max_sys_command_str_len);
        std::this_thread::sleep_for(std::chrono::seconds(thread_sleep_time_for_top));

        try {
            benchmark_info[Benchmark_info::CPU].val += std::stof(sys_command_ret);
        } catch (const std::exception &bex){
            std::cout << "Caught exeption:"
                  << bex.what()
                  << __FILE__
                  << __LINE__
                  << __func__
                  << std::endl;
        }
    }

    benchmark_info[Benchmark_info::CPU].val /= loop_times;
    benchmark_info[Benchmark_info::FPS].val = (double)m_totalFrames / m_options[BENCHMARK].val;
    benchmark_info[Benchmark_info::TOTAL_FRAMES].val = (double)m_totalFrames;

    oldfmtflags = std::cout.setf(std::ios_base::fixed | std::ios_base::left, std::ios_base::floatfield);
    std::cout << "Process info:" + m_app_cmd << std::endl;
    for (auto info : benchmark_info) {
        std::cout.width(info_str_width);
        std::cout << std::left << info.description << ":";
        std::cout.setf(std::ios_base::fixed | std::ios_base::right, std::ios_base::floatfield);
        std::cout.width(info_str_width);
        std::cout.precision(6);
        std::cout << std::right << info.val << std::endl;
        std::cout.setf(std::ios_base::fixed | std::ios_base::left, std::ios_base::floatfield);
    }

    std::cout.setf(std::ios_base::adjustfield, oldfmtflags);
    std::cout << std::endl;

    if (m_options[DESIRED_FPS].val > benchmark_info[Benchmark_info::FPS].val) {
        std::cout << std::to_string(benchmark_info[Benchmark_info::FPS].val)
              << "(actual fps) "
              << " < "
              << std::to_string(m_options[DESIRED_FPS].val)
              << "(desired fps) "
              << std::endl;
        m_exit_num = EXIT_FAILURE;
    }

    if (m_options[DESIRED_CPU_COST].val < benchmark_info[Benchmark_info::CPU].val) {
        std::cout << std::to_string(benchmark_info[Benchmark_info::CPU].val)
              << "(actual cpu cost) "
              << " > "
              << std::to_string(m_options[DESIRED_CPU_COST].val)
              << "(desired cpu cost) "
              << std::endl;
        m_exit_num = EXIT_FAILURE;
    }
}

void option_parser::wait()
{
    if (m_options[BENCHMARK].val > 0 && m_options[MAX_FPS].val > 0) {
        pthread_mutex_lock(&m_mutex);

        if (m_count <= 0) {
            pthread_cond_wait(&m_cond, &m_mutex);
        }
        --m_count;
        pthread_mutex_unlock(&m_mutex);
    }
}
