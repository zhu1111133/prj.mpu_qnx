//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "include/common.h"

using namespace ::testing;

#define MAX_GETOPT_OPTIONS 100
//extension of option struct in getopt
typedef struct OptionExt {
    const char *name;
    int has_arg;
    int *flag;
    int val;
    const char *def_val;
    const char *help;
} OptionExt;

char G_DEFAULT_OUTPUT_PREFIX[] = "/cicdtest/multimedia_test/out/";

/* video input/output path */
char G_DEFAULT_VIDEO_INPUT_PREFIX[] = "/cicdtest/multimedia_test/res/video/";
char G_DEFAULT_VIDEO_OUTPUT_SUFFIX[] = "output_";
char G_DEFAULT_VIDEO_INPUT_SUFFIX[] = "input_";

/* jpeg input/output path */
char G_DEFAULT_JPEG_INPUT_PREFIX[] = "/cicdtest/multimedia_test/res/jpeg/";
char G_DEFAULT_JPEG_OUTPUT_SUFFIX[] = "output_";
char G_DEFAULT_JPEG_INPUT_SUFFIX[] = "input_";

/* audio input/output path */
char G_DEFAULT_AUDIO_INPUT_PREFIX[] = "/cicdtest/multimedia_test/res/audio/";
char G_DEFAULT_AUDIO_OUTPUT_SUFFIX[] = "output_";
char G_DEFAULT_AUDIO_INPUT_SUFFIX[] = "input_";

/* recorder input/output path */
char G_DEFAULT_RECORDER_OUTPUT_SUFFIX[] = "output_";
char G_DEFAULT_RECORDER_INPUT_SUFFIX[] = "input_";

/* configuration input/output path */
char G_DEFAULT_CONFIG_INPUT_PREFIX[] = "/cicdtest/multimedia_test/res/cfg/";

/* md5 files input path */
char G_DEFAULT_MD5_INPUT_PREFIX[] = "/app/testcase/S07_Codec/testsuite/res/md5/";

char G_CFG_FILE[MAX_FILE_PATH];

char G_OUTPUT_PREFIX[MAX_FILE_PATH];
char G_VIDEO_INPUT_PREFIX[MAX_FILE_PATH];
char G_VIDEO_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
char G_VIDEO_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

char G_JPEG_INPUT_PREFIX[MAX_FILE_PATH];
char G_JPEG_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
char G_JPEG_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

char G_AUDIO_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
char G_AUDIO_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
char G_AUDIO_INPUT_PREFIX[MAX_FILE_PATH];

char G_CONFIG_INPUT_PREFIX[MAX_FILE_PATH];

char G_MD5_INPUT_PREFIX[MAX_FILE_PATH];
char G_MD5_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

int32_t mGlobalUserWidth = 640;
int32_t mGlobalUserHeight = 480;

int32_t mGlobalTestTime = 5; //second

int32_t mGlobalTestInitTime = 20; //ms

int32_t mGlobalDelay = 0; // 0: off; 1: on

int32_t mGlobalDelayTime = 100; //ms

int32_t mGlobalCameraOn = 0;

int32_t mGlobalRotate = 0; //0, 90, 180, 270

// 0: h265; 1: h264; 2: flac; 3: aac; 4: adpcm; 5: g726; 6: alaw 7: mulaw
// 8: mjpeg 9: jpeg
char mGlobalCodecName[MAX_CODEC_NUM][MAX_FILE_PATH] = {"h265", "h264", "flac",
        "aac", "adpcm", "g726", "alaw", "mulaw", "mjpeg", "jpeg", };
int32_t mGlobalCodecId = TEST_CODEC_ID_H265;

int32_t mGlobalLog = 0; // 0: off; 1: on

int32_t mGlobalThreadNum = 4; // thread number

int32_t mGlobalMd5 = 1;

char mGlobalPixFmtName[][MAX_FILE_PATH] = {"yuv420p", "nv12", "nv21",
        "yuv422p", "nv16", "nv61", "yuyv422", "yvyu422", "uyvy422", "vyuy422",
        "yuv444", "yuv444p", "nv24", "nv42", "yuv440p", "yuv400", };
char mGlobal10MSBPixFmtName[][MAX_FILE_PATH] = {"yuv420p_10msb", "nv12_10msb", "nv21_10msb",
        "yuv422p_10msb", "nv16_10msb", "nv61_10msb", "yuyv422_10msb", "yvyu422_10msb", "uyvy422_10msb", "vyuy422_10msb",
        "yuv444_10msb", "yuv444p_10msb", "nv24_10msb", "nv42_10msb", "yuv440p_10msb", "yuv400_10msb", };
char mGlobal10LSBPixFmtName[][MAX_FILE_PATH] = {"yuv420p_10lsb", "nv12_10lsb", "nv21_10lsb",
        "yuv422p_10lsb", "nv16_10lsb", "nv61_10lsb", "yuyv422_10lsb", "yvyu422_10lsb", "uyvy422_10lsb", "vyuy422_10lsb",
        "yuv444_10lsb", "yuv444p_10lsb", "nv24_10lsb", "nv42_10lsb", "yuv440p_10lsb", "yuv400_10lsb", };
char mGlobal12BPixFmtName[][MAX_FILE_PATH] = {"yuv420p_12b", "nv12_12b",
        "nv21_12b", "yuv422p_12b", "nv16_12b", "nv61_12b", "yuyv422_12b",
        "yvyu422_12b", "uyvy422_12b", "vyuy422_12b",
        "yuv444_12b", "yuv444p_12b", "nv24_12b", "nv42_12b", "yuv440p_12b",
        "yuv400_12b", };

int32_t mGlobalUserPixFmt = 0;

float mGlobalBitrate = 5000.0; //kbps

int32_t mGlobal12Bit = 0;

int32_t mGlobalPF = 0;

int32_t mGlobalWorkMode = THREAD_WORK_MODE_POLL;

int32_t mGlobalFeedMode = 1;

int32_t mGlobalBufMode = THREAD_BUF_MODE_INTERNAL;

int32_t mGlobalRCMode = 0;

int32_t mGlobalFrameRate = 0; //fps

int32_t mGlobalReadOnce = 0;

int32_t mGlobalLoopCount = 0;

int32_t mGlobalCompressionLevel = 5;

int32_t mGlobalGopPresetIdx = 2;

static bool check_slash_end(const char *path) {
    int32_t len = strlen(path);
    if (path[len - 1] == '/') {
        return TRUE;
    } else {
        return FALSE;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    char lineStr[MAX_FILE_PATH] = { 0, };
    char *input_res_path = NULL, *output_path = NULL;
    int optindex = 1, length = 0;
    const char *optString;
    if (argc < 1) {
        std::cerr << "USAGE: " << std::string(argv[0]) << std::endl;
        return 1;
    }

    OptionExt options_help[MAX_GETOPT_OPTIONS] = {
        {"--output_dir",   1, NULL, 0, NULL, "An output prefix path.\n"},
        {"--input_dir",    1, NULL, 0, NULL, "An input prefix path.\n"},
        {"--pic_width",   1, NULL, 0, NULL, "Input picture width, [256, 8192]\n"},
        {"--pic_height",    1, NULL, 0, NULL, "Input picture height, [128, 8192].\n"},
        {"--test_time",    1, NULL, 0, NULL, "Specify the test time duration, (0, ).\n"},
        {"--test_initdelay",    1, NULL, 0, NULL, "Specify the expected initialization time (0, ) ms.\n"},
        {"--test_camera",    1, NULL, 0, NULL, "Specify the real camera sensor for smoke test, 0:off, 1:on.\n"},
        {"--test_rotate",    1, NULL, 0, NULL, "Specify the encoding rotate of real camera sensor for smoke test, [0, 90, 180, 270].\n"},
        {"--test_codec",    1, NULL, 0, NULL, "Specify the encoding codec id, 0:h265, 1:h264, 8:mjpeg, 9:jpeg.\n"},
        {"--test_log",    1, NULL, 0, NULL, "Specify the log output, 0:off, 1:on\n"},
        {"--test_thread",    1, NULL, 0, NULL, "Specify the test thread number for stability test, (0, 32].\n"},
        {"--test_md5",	 1, NULL, 0, NULL, "Specify the md5 test, 0:off, 1:on, 2:store md5.\n"},
        {"--test_pixfmt",	 1, NULL, 0, NULL, "Specify the yuv pixel fmt, 0:yuv420p, 1:nv12, 2:nv21\n"},
        {"--test_bitrate",	 1, NULL, 0, NULL, "Specify the bitrate(kbps), such as 5000.0\n"},
        {"--test_12bit",	 1, NULL, 0, NULL, "Specify the 12 bit, 0:8bit, 1:12bit.\n"},
        {"--test_pf",	 1, NULL, 0, NULL, "Specify the performance, 0:off, 1:on.\n"},
        {"--test_workmode",    1, NULL, 0, NULL, "Specify the work mode, 0:poll, 1:async, 2:sync.\n"},
        {"--test_feedmode",    1, NULL, 0, NULL, "Specify the feed mode, 0:stream, 1:frame.\n"},
        {"--test_bufmode",    1, NULL, 0, NULL, "Specify the buf mode, 0:internal buffer, 1:external buffer.\n"},
        {"--test_rcmode",    1, NULL, 0, NULL, "Specify the rate control mode, reference mc_video_rate_control_mode_t.\n"},
        {"--test_delay",    1, NULL, 0, NULL, "Specify the codec delay test, 0:off, 1:on.\n"},
        {"--test_delaytime",    1, NULL, 0, NULL, "Specify the delay time of encoding or decoding a frame, (0, ).\n"},
        {"--test_framerate",     1, NULL, 0, NULL, "Specify the frame rate, (0, 240].\n"},
        {"--test_readonce",     1, NULL, 0, NULL, "Specify the times for reading inputfile, 0: every times, 1: once.\n"},
        {"--test_clevel", 1, NULL, 0, NULL, "Specify the compression level test, [0, 12].\n"},
        {"--test_gopidx", 1, NULL, 0, NULL, "Specify the gop preset index, [0, 9].\n"},
        {"--test_loop", 1, NULL, 0, NULL, "Specify start-stop or init-deinit loop count.\n"},
        {"--cfg_file",   1, NULL, 0, NULL, "cfg file.\n"},
        {NULL,          0, NULL, 0, NULL, 0},
    };

    input_res_path = getenv("MM_TEST_RES_PATH");
    output_path = getenv("MM_TEST_OUT_PATH");
    if (input_res_path == NULL) {
        // SetMaxLogLevel(0);
        snprintf(G_VIDEO_INPUT_PREFIX, MAX_FILE_PATH, "%s",
            G_DEFAULT_VIDEO_INPUT_PREFIX);
        snprintf(G_JPEG_INPUT_PREFIX, MAX_FILE_PATH, "%s",
            G_DEFAULT_JPEG_INPUT_PREFIX);

        /*
        * audio input/output path
        */
        snprintf(G_AUDIO_INPUT_PREFIX, MAX_FILE_PATH, "%s",
            G_DEFAULT_AUDIO_INPUT_PREFIX);

        /*
        * configuration input/output path
        */
        snprintf(G_CONFIG_INPUT_PREFIX, MAX_FILE_PATH, "%s",
            G_DEFAULT_CONFIG_INPUT_PREFIX);
    } else {
        if (check_slash_end(input_res_path)) {
            snprintf(G_VIDEO_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "video/");
            snprintf(G_JPEG_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "jpeg/");
            snprintf(G_AUDIO_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "audio/");
            snprintf(G_CONFIG_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "cfg/");
        } else {
            snprintf(G_VIDEO_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "/video/");
            snprintf(G_JPEG_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "/jpeg/");
            snprintf(G_AUDIO_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "/audio/");
            snprintf(G_CONFIG_INPUT_PREFIX, MAX_FILE_PATH, "%s%s",
                input_res_path, "/cfg/");
        }
    }
    snprintf(G_MD5_INPUT_PREFIX, MAX_FILE_PATH, "%s",
            G_DEFAULT_MD5_INPUT_PREFIX);

    if (output_path == NULL) {
        snprintf(G_OUTPUT_PREFIX, MAX_FILE_PATH, "%s",
            G_DEFAULT_OUTPUT_PREFIX);
    } else {
        if (check_slash_end(output_path)) {
            snprintf(G_OUTPUT_PREFIX, MAX_FILE_PATH, "%s",
                output_path);
        } else {
            snprintf(G_OUTPUT_PREFIX, MAX_FILE_PATH, "%s/",
                output_path);
        }
    }

    while (optindex < argc) {
        optString = argv[optindex++];

        if (strstr(optString, "--output_dir=")) {
            length = strlen("--output_dir=");
            if (length < (int)strlen(optString)) {
                if (check_slash_end(&optString[length])) {
                    snprintf(G_OUTPUT_PREFIX, MAX_FILE_PATH, "%s",
                        &optString[length]);
                } else {
                    snprintf(G_OUTPUT_PREFIX, MAX_FILE_PATH, "%s/",
                        &optString[length]);
                }
            }
        } else if (strstr(optString, "--input_dir=")) {
            length = strlen("--input_dir=");
            if (length < (int)strlen(optString)) {
                if (check_slash_end(&optString[length])) {
                    snprintf(G_VIDEO_INPUT_PREFIX, MAX_FILE_PATH, "%s",
                        &optString[length]);

                    snprintf(G_JPEG_INPUT_PREFIX, MAX_FILE_PATH, "%s",
                        &optString[length]);

                    snprintf(G_AUDIO_INPUT_PREFIX, MAX_FILE_PATH, "%s",
                        &optString[length]);
                    snprintf(G_CONFIG_INPUT_PREFIX, MAX_FILE_PATH, "%s",
                        &optString[length]);
                } else {
                    snprintf(G_VIDEO_INPUT_PREFIX, MAX_FILE_PATH, "%s/",
                        &optString[length]);

                    snprintf(G_JPEG_INPUT_PREFIX, MAX_FILE_PATH, "%s/",
                        &optString[length]);

                    snprintf(G_AUDIO_INPUT_PREFIX, MAX_FILE_PATH, "%s/",
                        &optString[length]);
                    snprintf(G_CONFIG_INPUT_PREFIX, MAX_FILE_PATH, "%s/",
                        &optString[length]); 
                }
            }
        } else if (strstr(optString, "--cfg_file=")) {
            length = strlen("--cfg_file=");
            if (length < (int)strlen(optString)) {
                snprintf(G_CFG_FILE, MAX_FILE_PATH, "%s%s",
                    G_DEFAULT_CONFIG_INPUT_PREFIX, &optString[length]);
            }
        } else if (strstr(optString, "--pic_width=")) {
            length = strlen("--pic_width=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalUserWidth = atoi(lineStr);
            }
        } else if (strstr(optString, "--pic_height=")) {
            length = strlen("--pic_height=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalUserHeight = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_time=")) {
            length = strlen("--test_time=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalTestTime = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_initdelay=")) {
            length = strlen("--test_initdelay=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalTestInitTime = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_camera=")) {
            length = strlen("--test_camera=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalCameraOn = atoi(lineStr) ? 1 : 0;
            }
        } else if (strstr(optString, "--test_rotate=")) {
            length = strlen("--test_rotate=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalRotate = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_codec=")) {
            length = strlen("--test_codec=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalCodecId = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_log=")) {
            length = strlen("--test_log=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalLog = atoi(lineStr) ? 1 : 0;
            }
        } else if (strstr(optString, "--test_thread=")) {
            length = strlen("--test_thread=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalThreadNum = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_md5=")) {
            length = strlen("--test_md5=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalMd5 = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_pixfmt=")) {
            length = strlen("--test_pixfmt=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalUserPixFmt = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_bitrate=")) {
            length = strlen("--test_bitrate=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalBitrate = atof(lineStr);
            }
        } else if (strstr(optString, "--test_12bit=")) {
            length = strlen("--test_12bit=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobal12Bit = atoi(lineStr) ? 1 : 0;
            }
        } else if (strstr(optString, "--test_pf=")) {
            length = strlen("--test_pf=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalPF = atoi(lineStr) ? 1 : 0;
            }
        } else if (strstr(optString, "--test_workmode=")) {
            length = strlen("--test_workmode=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalWorkMode = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_feedmode=")) {
            length = strlen("--test_feedmode=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalFeedMode = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_bufmode=")) {
            length = strlen("--test_bufmode=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalBufMode = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_rcmode=")) {
            length = strlen("--test_rcmode=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalRCMode = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_delaytime=")) {
            length = strlen("--test_delaytime=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalDelayTime = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_delay=")) {
            length = strlen("--test_delay=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalDelay = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_framerate=")) {
            length = strlen("--test_framerate=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalFrameRate = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_readonce=")) {
            length = strlen("--test_readonce=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalReadOnce = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_loop=")) {
            length = strlen("--test_loop=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalLoopCount = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_clevel=")) {
            length = strlen("--test_clevel=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalCompressionLevel = atoi(lineStr);
            }
        } else if (strstr(optString, "--test_gopidx=")) {
            length = strlen("--test_gopidx=");
            if (length < (int)strlen(optString)) {
                snprintf(lineStr, MAX_FILE_PATH, "%s",
                    &optString[length]);
                mGlobalGopPresetIdx = atoi(lineStr);
            }
        } else {
            if (strstr(optString, "--help")) {
                printf("\n[Multimedia Test] Please use the following test parameters.\n");
                char def_val[MAX_FILE_PATH] = { '\0', };
                for (uint32_t i = 0; i < sizeof(options_help)/sizeof(options_help[0])
                    && options_help[i].name; i++) {
                    if (strstr(options_help[i].name, "--output_dir")) {
                        snprintf(def_val, MAX_FILE_PATH, "%s",
                            G_DEFAULT_OUTPUT_PREFIX);
                    } else if (strstr(options_help[i].name, "--input_dir")) {
                        snprintf(def_val, MAX_FILE_PATH, "%s",
                            G_DEFAULT_VIDEO_INPUT_PREFIX);
                    } else if (strstr(options_help[i].name, "--pic_width")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalUserWidth);
                    } else if (strstr(options_help[i].name, "--pic_height")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalUserHeight);
                    } else if (strstr(options_help[i].name, "--test_time")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalTestTime);
                    } else if (strstr(options_help[i].name, "--test_camera")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalCameraOn);
                    } else if (strstr(options_help[i].name, "--test_rotate")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalRotate);
                    } else if (strstr(options_help[i].name, "--test_codec")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalCodecId);
                    } else if (strstr(options_help[i].name, "--test_log")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalLog);
                    } else if (strstr(options_help[i].name, "--test_thread")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalThreadNum);
                    } else if (strstr(options_help[i].name, "--test_md5")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalMd5);
                    } else if (strstr(options_help[i].name, "--test_pixfmt")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalUserPixFmt);
                    } else if (strstr(options_help[i].name, "--test_bitrate")) {
                        snprintf(def_val, MAX_FILE_PATH, "%f",
                            mGlobalBitrate);
                    } else if (strstr(options_help[i].name, "--test_12bit")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobal12Bit);
                    } else if (strstr(options_help[i].name, "--test_pf")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalPF);
                    } else if (strstr(options_help[i].name, "--test_workmode")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalWorkMode);
                    } else if (strstr(options_help[i].name, "--test_feedmode")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalFeedMode);
                    } else if (strstr(options_help[i].name, "--test_bufmode")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalBufMode);
                    } else if (strstr(options_help[i].name, "--test_rcmode")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalRCMode);
                    } else if (strstr(options_help[i].name, "--test_delaytime")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalDelayTime);
                    } else if (strstr(options_help[i].name, "--test_delay")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalDelay);
                    } else if (strstr(options_help[i].name, "--test_framerate")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalFrameRate);
                    } else if (strstr(options_help[i].name, "--test_readonce")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalReadOnce);
                    } else if (strstr(options_help[i].name, "--test_loop")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalLoopCount);
                    } else if (strstr(options_help[i].name, "--test_clevel")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalCompressionLevel);
                    } else if (strstr(options_help[i].name, "--test_gopidx")) {
                        snprintf(def_val, MAX_FILE_PATH, "%d",
                            mGlobalGopPresetIdx);
                    }
                    printf("%s=%-20s  %s", options_help[i].name,
                        def_val, options_help[i].help);
                }
                return 1;
            }
        }
    }
    snprintf(G_VIDEO_OUTPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s%dx%d_",
        G_OUTPUT_PREFIX, G_DEFAULT_VIDEO_OUTPUT_SUFFIX,
        mGlobalUserWidth, mGlobalUserHeight);
    snprintf(G_VIDEO_INPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s%dx%d_",
        G_VIDEO_INPUT_PREFIX, G_DEFAULT_VIDEO_INPUT_SUFFIX,
        mGlobalUserWidth, mGlobalUserHeight);

    snprintf(G_JPEG_OUTPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s%dx%d_",
        G_OUTPUT_PREFIX, G_DEFAULT_JPEG_OUTPUT_SUFFIX,
        mGlobalUserWidth, mGlobalUserHeight);
    snprintf(G_JPEG_INPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s%dx%d_",
        G_JPEG_INPUT_PREFIX, G_DEFAULT_JPEG_INPUT_SUFFIX,
        mGlobalUserWidth, mGlobalUserHeight);
    /*
    * audio
    */
    snprintf(G_AUDIO_OUTPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s",
        G_OUTPUT_PREFIX, G_DEFAULT_AUDIO_OUTPUT_SUFFIX);
    snprintf(G_AUDIO_INPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s",
        G_AUDIO_INPUT_PREFIX, G_DEFAULT_AUDIO_INPUT_SUFFIX);

    snprintf(G_MD5_INPUT_SPEC_PREFIX, MAX_FILE_PATH_X2, "%s%s%dx%d_",
        G_MD5_INPUT_PREFIX, G_DEFAULT_VIDEO_INPUT_SUFFIX,
        mGlobalUserWidth, mGlobalUserHeight);

    return RUN_ALL_TESTS();
}
