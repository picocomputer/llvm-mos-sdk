#include "dir-impl.h"
#include <rp6502.h>
#include <stdlib.h>

int closedir(DIR *dirp) {
  int des = dirp->des;
  free(dirp);
  return f_closedir(des);
}
