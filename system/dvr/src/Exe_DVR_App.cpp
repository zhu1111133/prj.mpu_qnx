// *************************************************************************
// *                                                                       *
// *                      ROBERT BOSCH GMBH                                *
// *                          STUTTGART                                    *
// *                                                                       *
// *          Alle Rechte vorbehalten - All rights reserved                *
// *                                                                       *
// *************************************************************************

#include "dvr_manager.h"
#include <iostream>
#include <csignal>
#include <atomic>
#include <thread>
#include <chrono>

using namespace bosch::dvr;

// Signal handling
static std::atomic<bool> g_running{true};

void signalHandler(int signal) {
    std::cout << "[DVR] Received signal: " << signal << std::endl;
    g_running = false;
}

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "    DVR Application Starting..." << std::endl;
    std::cout << "========================================" << std::endl;

    // Setup signal handlers
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    // Create DVR Manager instance
    DVRManager dvrManager;

    // Initialize DVR
    if (!dvrManager.initialize()) {
        std::cerr << "[DVR] Failed to initialize DVR Manager" << std::endl;
        return 1;
    }

    // Start recording (optional - can be controlled by external commands)
    // dvrManager.startRecording();

    std::cout << "[DVR] Application running. Press Ctrl+C to exit..." << std::endl;

    // Main loop
    while (g_running) {
        // TODO: Add main application logic here
        // For now, just sleep
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "[DVR] Shutting down..." << std::endl;

    // Cleanup
    if (dvrManager.isRecording()) {
        dvrManager.stopRecording();
    }

    std::cout << "========================================" << std::endl;
    std::cout << "    DVR Application Terminated" << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
