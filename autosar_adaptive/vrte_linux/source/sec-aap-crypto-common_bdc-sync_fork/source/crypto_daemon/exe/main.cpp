#include "ServiceEntrypoint.hpp"
#include "SyscallerImpl.hpp"

int main(int argc, char** argv)
{
    ara::crypto::daemon::SyscallerImpl sys;
    ara::crypto::daemon::ServiceEntrypoint s{sys};
    return s.Run(argc, argv);
}
