/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UNMOCK_POSIX
#define UNMOCK_POSIX

#undef stat
#undef fstat
#undef opendir
#undef readdir_r
#undef closedir
#undef rmdir
#undef mkdir
#undef realpath
#undef rename
#undef sync
#undef getenv
#undef setenv
#undef glob
#undef globfree

#endif
