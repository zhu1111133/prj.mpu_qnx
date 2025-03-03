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
    const char ENV_CRASHED[] = "PRD_CRASHED";
    char *value = getenv(ENV_CRASHED);
    if (value == nullptr) {
        cerr << "first time launch, abort()" << endl;
        abort();
    } else {
        cout << "env value: " << value << endl;
    }
    
    while(1) {
        std::this_thread::sleep_for(std::chrono::seconds(1000));
    }
    return 0;
}

