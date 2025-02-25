#include "fileUtility.hpp"
#include <iostream>

using namespace std;
using namespace bosch::bsw::swupdate::utl;

int main()
{
    std::cout << fileGetDir("/cache/update/bsw/list_of_files.json") << std::endl;
    return 0;
}