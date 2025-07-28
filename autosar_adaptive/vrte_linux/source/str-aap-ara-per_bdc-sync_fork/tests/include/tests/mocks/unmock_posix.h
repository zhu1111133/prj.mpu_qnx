/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UNMOCK_POSIX
#define UNMOCK_POSIX

#undef open
#undef creat
#undef close
#undef unlink
#undef read
#undef write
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
#undef lseek
#undef lseek64
#undef fsync

#endif  // UNMOCK_POSIX
