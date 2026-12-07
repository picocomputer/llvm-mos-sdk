#include <rp6502.h>
#include <string.h>
#include <sys/statvfs.h>

int statvfs(const char *path, struct statvfs *buf) {
  memset(buf, 0, sizeof(*buf));
  if (f_getfree(path, &buf->f_bfree, &buf->f_blocks) < 0)
    return -1;
  buf->f_bsize = 512;
  buf->f_frsize = 512;
  buf->f_bavail = buf->f_bfree;
  buf->f_flag = ST_NOSUID;
  buf->f_namemax = 255;
  return 0;
}
