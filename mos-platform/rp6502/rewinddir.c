#include "dir-impl.h"
#include <rp6502.h>

void rewinddir(DIR *dirp) { f_rewinddir(dirp->des); }
