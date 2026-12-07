#include "dir-impl.h"
#include <rp6502.h>
#include <stddef.h>

// READDIR returns an f_stat_t on the XSTACK. Only the name is kept.
struct dirent *readdir(DIR *dirp) {
  unsigned char i;
  char *name = dirp->ent.d_name;
  RIA.a = dirp->des;
  RIA.op = RIA_OP_READDIR;
  if (ria_spin() < 0)
    return NULL; // errno set by OS
  for (i = offsetof(f_stat_t, fname); i; --i)
    (void)RIA.xstack;
  while ((*name++ = RIA.xstack))
    ;
  ria_drop();
  if (!dirp->ent.d_name[0])
    return NULL; // End of the directory, errno unchanged
  return &dirp->ent;
}
