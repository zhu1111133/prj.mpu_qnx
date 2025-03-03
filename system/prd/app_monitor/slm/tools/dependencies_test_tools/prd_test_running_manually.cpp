#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <iostream>
using std::cout;
using std::cerr;
using std::endl;
int main(int argc, char** argv)
{
    while(1) {
        std::this_thread::sleep_for(std::chrono::seconds(1000));
    }
    return 0;
}
