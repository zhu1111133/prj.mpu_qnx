// Pseudo-Compilation Test
//
// Check that the main headers for a pipc-sa user can be included without any problem.
// This at least ensures that the namespace transformation for pipc-sa is consistent throughout the provided APIs.

#include "pipc/pimp/Socket.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/shmem/MappedPtr.hpp"
