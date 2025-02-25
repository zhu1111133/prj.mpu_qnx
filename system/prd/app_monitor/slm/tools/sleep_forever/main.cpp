#include <iostream>
#include <string>

#include <unistd.h>

using namespace std;

int main (int argc, char** argv)
{
    std::string args{argc >= 2 ? argv[1] : "no_args"};
    std::cout << "prd_test args:" << args << std::endl;
    while (1) {
        sleep(1000);
    }
    return -3;
}