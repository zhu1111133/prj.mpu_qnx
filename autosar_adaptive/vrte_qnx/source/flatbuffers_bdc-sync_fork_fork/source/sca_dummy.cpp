/*
* Used because SCA cannot run on a header only library.
* The conan package flatbuffers-lib will compile this file so that a suitable
* compile_commands.json file is generated.
*/

#include <flatbuffers/base.h>
#include <flatbuffers/flatbuffers.h>
#include <flatbuffers/stl_emulation.h>
#include <flatbuffers/vrte.h>

int main()
{
    return 0;
}
