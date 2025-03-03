#include <iostream>
#include <regex>

#include "log/Log.hpp"
#include "AppSlayHelper.hpp"

int main(int argc, char const* argv[])
{
    PRD_Log(prd::Severity::INFO, "Start slay all test..");
    prd::AppSlayHelper slay_helper;
    try {
        slay_helper.SlayAll();
    } catch (const std::regex_error& e) {
        PRD_Log(prd::Severity::ERROR, "Invalid regular expression: %s", e.what());
        return -1;
    }

    PRD_Log(prd::Severity::INFO, "SlayTest DONE..");

    return 0;
}
