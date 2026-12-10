#include "dir-impl.h"
#include <rp6502.h>

long telldir(DIR *dirp) { return f_telldir(dirp->des); }
