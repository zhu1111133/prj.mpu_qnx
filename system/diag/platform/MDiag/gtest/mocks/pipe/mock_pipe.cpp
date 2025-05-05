#include "mock_pipe.hpp"

extern "C" {
FILE* popen(const char* command, const char* mode)
{
    return MockPipe::GetDelegatee().popen(command, mode);
}
int pclose(FILE* stream)
{
    return MockPipe::GetDelegatee().pclose(stream);
}
char* fgets(char* str, int n, FILE* stream)
{
    return MockPipe::GetDelegatee().fgets(str, n, stream);
}
size_t fread(void* ptr, size_t size, size_t n, FILE* stream)
{
    return MockPipe::GetDelegatee().fread(ptr, size, n, stream);
}
int kill(pid_t pid, int sig)
{
    return MockPipe::GetDelegatee().kill(pid, sig);
}
int system(const char* command)
{
    return MockPipe::GetDelegatee().system(command);
}
}