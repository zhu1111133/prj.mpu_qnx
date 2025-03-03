/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2024. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include <ara/core/initialization.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/log/logger.h>
#include <string>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

static const char* char_arr = "All the strings";
static const char* const const_char_const_arr{char_arr};
static const std::string std_string{char_arr};
static const ara::core::String core_string{char_arr};
static const ara::core::StringView core_stringview{char_arr};

static void log(ara::log::Logger *main_ctx) {
    main_ctx->LogInfo() << char_arr;
    main_ctx->LogInfo() << const_char_const_arr;
    main_ctx->LogInfo() << std_string;
    main_ctx->LogInfo() << core_string;
    main_ctx->LogInfo() << core_stringview;
}

static void writes_char_array() {
    const char* test = "CHAR";
    auto main_ctx = &ara::log::CreateLogger(test, test);
    log(main_ctx);
}

static void writes_const_char_const_arr() {
    const char* const test = "CCCA";
    auto main_ctx = &ara::log::CreateLogger(test, test);
    log(main_ctx);
}

static void writes_std_string() {
    std::string test = "STDS";
    auto main_ctx = &ara::log::CreateLogger(test, test);
    log(main_ctx);
}

static void writes_core_string() {
    ara::core::String test = "CORS";
    auto main_ctx = &ara::log::CreateLogger(test, test);
    log(main_ctx);
}

static void writes_core_stringview() {
    ara::core::StringView test = "COSV";
    auto main_ctx = &ara::log::CreateLogger(test, test);
    log(main_ctx);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    ara::core::Initialize();

    bosch::vrte::log::heap::Tracer::Enable();

    writes_char_array();
    writes_const_char_const_arr();
    writes_std_string();
    writes_core_string();
    writes_core_stringview();

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return EXIT_SUCCESS;
}
