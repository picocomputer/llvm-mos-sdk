#include "rp6502.h"
#include <unistd.h>

ssize_t read(int fildes, void *buf, size_t count) {
  /* A count above 0x7FFF moves 0x7FFF bytes, so the total fits in an int. */
  if (count > 0x7FFF)
    count = 0x7FFF;
  int total = 0;
  while (count) {
    unsigned blockcount = (count > 512) ? 512 : count;
    int bytes_read = read_xstack(&((char *)buf)[total], blockcount, fildes);
    if (bytes_read < 0)
      return total ? total : bytes_read;
    total += bytes_read;
    count -= bytes_read;
    if (bytes_read < blockcount)
      break;
  }
  return total;
}
