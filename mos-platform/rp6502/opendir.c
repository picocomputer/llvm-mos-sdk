#include "dir-impl.h"
#include <errno.h>
#include <rp6502.h>
#include <stdlib.h>

DIR *opendir(const char *name) {
  DIR *dirp;
  int des = f_opendir(name);
  if (des < 0)
    return NULL;
  dirp = malloc(sizeof(*dirp));
  if (!dirp) {
    f_closedir(des);
    errno = ENOMEM;
    return NULL;
  }
  dirp->des = des;
  dirp->ent.d_ino = 1; // FAT has no inode numbers
  return dirp;
}
