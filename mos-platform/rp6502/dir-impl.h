#ifndef _DIR_IMPL_H
#define _DIR_IMPL_H

#include <dirent.h>

// The DIR behind opendir(): the OS directory descriptor and the entry that
// readdir() returns.
struct __DIR {
  int des;
  struct dirent ent;
};

#endif // not _DIR_IMPL_H
