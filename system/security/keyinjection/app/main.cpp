#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>
#include <chrono>
#include <thread>
#include <atomic>
// stub values for testing 
/******************************************/
uint8_t g_rootPubKey[181] = {0x02,0x00, 0xB2, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x50, 0x55, 0x42, 
                                0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A, 0x4D, 0x46, 0x6B, 0x77, 0x45, 
                                0x77, 0x59, 0x48, 0x4B, 0x6F, 0x5A, 0x49, 0x7A, 0x6A, 0x30, 0x43, 0x41, 0x51, 0x59, 0x49, 0x4B, 0x6F, 0x5A, 0x49,
                                0x7A, 0x6A, 0x30, 0x44, 0x41, 0x51, 0x63, 0x44, 0x51, 0x67, 0x41, 0x45, 0x50, 0x67, 0x73, 0x31, 0x39, 0x5A, 0x71,
                                0x6E, 0x2F, 0x35, 0x33, 0x66, 0x2B, 0x45, 0x78, 0x53, 0x37, 0x65, 0x64, 0x53, 0x31, 0x4E, 0x5A, 0x4B, 0x71, 0x67,
                                0x59, 0x58, 0x0A, 0x7A, 0x4C, 0x74, 0x4E, 0x37, 0x59, 0x63, 0x2F, 0x6D, 0x2B, 0x6A, 0x4B, 0x73, 0x58, 0x6F, 0x35,
                                0x77, 0x71, 0x57, 0x52, 0x72, 0x66, 0x4D, 0x42, 0x48, 0x32, 0x4B, 0x6F, 0x6A, 0x44, 0x45, 0x4D, 0x7A, 0x45, 0x57, 
                                0x55, 0x68, 0x74, 0x64, 0x67, 0x58, 0x2F, 0x34, 0x47, 0x2F, 0x66, 0x66, 0x4E, 0x56, 0x6D, 0x30, 0x38, 0x76, 0x6C, 
                                0x2F, 0x54, 0x63, 0x77, 0x3D, 0x3D, 0x0A, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x50, 0x55, 0x42, 
                                0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A};

uint8_t aes_key[19] = {0x01, 0x00, 0x10, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

int retVal = 0;
int trigger = 1;
int subfunction = 1;
/******************************************/
namespace Executable
{
        // Atomic flag to signal main loop termination
        static volatile std::atomic<bool> stopMain{false};

        // Main application class for key injection
        class KeyInjectionApp
        {
        public:
                KeyInjectionApp()
                {
                        std::cout << "[INFO] KeyInjectionApp constructor called" << std::endl;
                }

                // Initialization logic for the application
                void Init() const
                {
                        std::cout << "[INFO] Initializing KeyInjection application" << std::endl;
                }

                // Main logic for running key injection operations
                void Run()
                {
                        // KeyInjectHandle_o is a local variable to minimize persistent memory usage
                        security_app::KeyInjectHandle KeyInjectHandle_o;
                        std::cout << "[INFO] Running KeyInjection application" << std::endl;
                        if (trigger == 1 && subfunction == 1)
                        {
                                std::cout << "Entering subfunction 1" << std::endl;
                                // Perform key injection of the root public key
                                retVal = KeyInjectHandle_o.security_app_subfunc01(g_rootPubKey);
                                std::cout << "Key injection result: " << retVal << std::endl;
                                // Move to subfunction 3 to get key injection status
                                subfunction = 3;
                        }
                        else if (trigger == 1 && subfunction == 3)
                        {
                                std::cout << "Entering subfunction 3" << std::endl;
                                // Get key injection status
                                retVal = KeyInjectHandle_o.security_app_subfunc03();
                                std::cout << "Get key injection status result: " << retVal << std::endl;
                                // End of operations
                                subfunction = 0;
                        }
                        else
                        {
                                std::cout << "Invalid subfunction" << std::endl;
                        }
                }
        };
} // namespace Executable

int main(int argc, char *argv[])
{
        // Suppress unused parameter warnings
        std::ignore = argc;
        std::ignore = argv;
        // Create and initialize the KeyInjectionApp instance
        Executable::KeyInjectionApp KeyInjectionApp_o;
        KeyInjectionApp_o.Init();

        // Main loop: runs until stopMain is set to true
        while (!Executable::stopMain)
        {
                KeyInjectionApp_o.Run();
                // Sleep for 5 seconds between iterations
                std::this_thread::sleep_for(std::chrono::seconds(5));
        }

        return EXIT_SUCCESS;
}
