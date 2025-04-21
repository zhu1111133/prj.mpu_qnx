#ifndef MVC_PARSER_UTILS_HPP
#define MVC_PARSER_UTILS_HPP
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <string>
#include <string_view>
#include <thread>

#define ASSERT_TRUE_WITH_RETURN_VAL(x, val)                                                                            \
    do                                                                                                             \
    {                                                                                                              \
        if (!(x))                                                                                              \
        {                                                                                                      \
            printf("[ERROR] %s:%d (%s) not satisfied\n", __FILE__, __LINE__, #x);                          \
            return val;                                               \
        }                                                                                                      \
    } while (0)

enum class winSysType {
    HEADLESS,    // vulkan
    NO_WINSYS,   // vulkan
    GBM,         // gles
    DRM,         // gles, vulkan
    WAYLAND      // gles, vulkan
};

enum class CameraType {
    HORIZON,
    JTOUR,
    ZEEKR,
    DONGFENG,
};

enum class BoardMode {
    J6X_TX01,
    J6X_TX0,
    J6X_TX1,
};

enum class BoardType {
    J6X_BOARD_HORIZON,
    J6X_BOARD_JTOUR,
    J6X_BOARD_ZEEKR,
    J6X_BOARD_DONGFENG,
};

class option_parser {
public:
    enum SamplePathinfo {
        BIN_PATH_INDEX,
        BIN_PATH_SUFIX_LENGTH = 1,
        BIN_PATH_STR_LENGTH = 300,
        BIN_PATH_STR_MAX_LENGTH = BIN_PATH_SUFIX_LENGTH + BIN_PATH_STR_LENGTH,
    };
    enum OptionIndex {
        HELP,
        WINSYS_TYPE,
        WIN_WIDTH,
        WIN_HEIGHT,
        DUMP_IMAGE,
        TEST_TIME,
        BENCHMARK,
        MAX_FPS,
        DEBUG_CTX,
        DESIRED_FPS,
        DESIRED_CPU_COST,
        CAMERA_LIST,
        CAMERA_TYPE,
        BOARD_TYPE,
        BOARD_MODE,
        MAX_OPTIONS_NUM,
    };

    enum class optionValueType {
        DOUBLE,
        STRING,
    };

    option_parser();
    option_parser(int32_t argc, char** argv);
    ~option_parser();

    struct {
        std::string option;
        bool has_arg;
        optionValueType val_type;
        double val;
        std::string description;
        std::vector<uint32_t> val_list;
    } m_options[MAX_OPTIONS_NUM] = {
        {
            "--help",
            false,
            optionValueType::DOUBLE,
            0,
            "--help, print help info"},
        {
            "--winsys_type",
            true,
            optionValueType::DOUBLE,
            (int32_t)winSysType::GBM,
            "--winsys_type=[1,2,3], you can set window sys type by this option, "
            "1 for no_winsys(vulkan), 2 for gbm, 3 for drm, the defaut window sys is 2"},
        {
            "--win_width",
            true,
            optionValueType::DOUBLE,
            1920,
            "--win_width=<n>, you can set window width by this option, the default value is 1920"},
        {
            "--win_height",
            true,
            optionValueType::DOUBLE,
            1080,
            "--win_height=n, you can set window height by this option, the default value is 1080"},
        {
            "--dump_image",
            true,
            optionValueType::DOUBLE,
            0,
            "--dump_image=[0,1], if you want to dump one image, set dump_image=1"},
        {
            "--test_time",
            true,
            optionValueType::DOUBLE,
            0,
            "--test_time=xx(s)"},
        {
            "--benchmark",
            true,
            optionValueType::DOUBLE,
            0,
            "--benchmark=<n>, if you want to khow the fps and cpu information, "
            "set --benchmark=10 for example, then this test will run for 10s, "
            "information will be printed out after about 10s"
        },
        {
            "--max_fps",
            true,
            optionValueType::DOUBLE,
            60,
            "--max_fps=<n>, max_fps is used with benchmark, you can set --max_fps=10 for example, "
            "and the max fps will be limited to about 10, -1 means no limit. the default value is 60"
        },
        {
            "--debug_context",
            true,
            optionValueType::DOUBLE,
            0,
            "--debug_context=[0,1], if you chose 1, debug context will be enabled "
            "when running gles app, or will enable validation layer when running vulkan app"
        },
        {
            "--desired_fps",
            true,
            optionValueType::DOUBLE,
            -1,
            "--desired_fps=<n>, you can set a desired fps value, 30 for example, "
            "and if the actual fps result is less than 30, "
            "this grogress exit with EXIT_FAILURE, so you can capture the error code at the terminal"
        },
        {
            "--desired_cpu_cost",
            true,
            optionValueType::DOUBLE,
            10000.,
            "--desired_cpu_cost=<n>, you can set a desired cpu cost value(%), 3 for example, "
            "and if the actual cpu cost is mire than 3, "
            "this grogress exit with EXIT_FAILURE, so you can capture the error code at the terminal"
        },
        {
            "--camera_list",
            true,
            optionValueType::STRING,
            0,
            "Please enter the camera list you want to test in application",
            {}
        },
        {
            "--camera_type",
            true,
            optionValueType::DOUBLE,
            (int32_t)CameraType::JTOUR,
            "--camera_type=<n>, you can choose the camera type you connected",
            {}
        },
        {
            "--board_type",
            true,
            optionValueType::DOUBLE,
            (int32_t)BoardType::J6X_BOARD_JTOUR,
            "--board_type=<n>, you can choose the board type you used",
            {}
        },
        {
            "--board_mode",
            true,
            optionValueType::DOUBLE,
            (int32_t)BoardMode::J6X_TX01,
            "--board_mode=<n>, you can choose the board mode you used",
            {}
        }
    };

    void wait(void);

    std::string m_sampleBinpath;
    std::string m_sampleBoardCfgpath;
    std::string m_sampleCameraCfgpath;
    uint32_t m_totalFrames;

    const int32_t info_str_width = 30;

private:
    void get_option(int32_t option_index, std::string arg);
    void print_usage(void);
    void check_option(void);
    void prepare_benchmark(void);
    void benchmark_thread(void);
    void benchmark_fps_limit_thread(void);

    std::string sample_path_sufix = "/";
    pid_t main_thread_id;
    std::string m_app_cmd;
    bool m_benchmark_thread_run;
    std::thread m_benchmark_thread;
    std::thread m_benchmark_fps_thread;
    pthread_mutex_t m_mutex;
    pthread_cond_t m_cond;
    int32_t m_count;
    int32_t m_exit_num;
};

#endif
