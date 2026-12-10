#include "dir-impl.h"
#include <rp6502.h>

void seekdir(DIR *dirp, long loc) { f_seekdir(loc, dirp->des); }
