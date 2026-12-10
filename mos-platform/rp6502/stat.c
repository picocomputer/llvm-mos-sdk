#include "rp6502.h"
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

int __ria_call_time(unsigned char op, time_t *t);

/* The bits of fattrib in f_stat_t. */
#define FATTRIB_RDO 0x01
#define FATTRIB_DIR 0x10

// A FAT date and time, which are local time, to seconds since the epoch.
// A date of 0 is no date and leaves 0.
static int fat_time(unsigned fdate, unsigned ftime, time_t *t) {
  struct tm tm;
  unsigned i;
  if (!fdate)
    return 0;
  tm.tm_sec = (ftime & 31) * 2;
  tm.tm_min = (ftime >> 5) & 63;
  tm.tm_hour = ftime >> 11;
  tm.tm_mday = fdate & 31;
  tm.tm_mon = ((fdate >> 5) & 15) - 1;
  tm.tm_year = (fdate >> 9) + 80;
  tm.tm_wday = 0;
  tm.tm_yday = 0;
  tm.tm_isdst = -1;
  for (i = sizeof(tm); i;)
    RIA.xstack = ((char *)&tm)[--i];
  return __ria_call_time(RIA_OP_MKTIME, t);
}

// STAT returns an f_stat_t on the XSTACK. The fields up to fattrib are kept.
int stat(const char *path, struct stat *buf) {
  unsigned long fsize;
  unsigned fdate, ftime;
  unsigned char i, fattrib;
  size_t pathlen = strlen(path);
  memset(buf, 0, sizeof(*buf));
  if (pathlen > 255) {
    errno = EINVAL;
    return -1;
  }
  while (pathlen)
    RIA.xstack = path[--pathlen];
  RIA.op = RIA_OP_STAT;
  if (ria_spin() < 0)
    return -1;
  for (i = 0; i < sizeof(fsize); i++)
    ((char *)&fsize)[i] = RIA.xstack;
  for (i = 0; i < sizeof(fdate); i++)
    ((char *)&fdate)[i] = RIA.xstack;
  for (i = 0; i < sizeof(ftime); i++)
    ((char *)&ftime)[i] = RIA.xstack;
  for (i = 0; i < 4; i++) // crdate, crtime
    (void)RIA.xstack;
  fattrib = RIA.xstack;
  ria_drop();

  if (fsize > LONG_MAX) {
    errno = ERANGE; // POSIX wants EOVERFLOW, which llvm-mos lacks
    return -1;
  }
  buf->st_ino = 1; // FAT has no inode numbers
  buf->st_nlink = 1;
  buf->st_size = fsize;
  if (fattrib & FATTRIB_DIR)
    buf->st_mode = S_IFDIR | S_IRWXU | S_IRWXG | S_IRWXO;
  else
    buf->st_mode = S_IFREG | S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH |
                   S_IWOTH;
  if (fattrib & FATTRIB_RDO)
    buf->st_mode &= ~(S_IWUSR | S_IWGRP | S_IWOTH);

  // FAT keeps no time of last access or of last status change.
  if (fat_time(fdate, ftime, &buf->st_mtim.tv_sec) < 0)
    return -1;
  buf->st_atim = buf->st_mtim;
  buf->st_ctim = buf->st_mtim;
  return 0;
}
