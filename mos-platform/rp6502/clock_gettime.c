#include "rp6502.h"
#include <errno.h>
#include <time.h>

int __ria_call_time(unsigned char op, time_t *t);

int clock_gettime(clockid_t clock_id, struct timespec *tp) {
  time_t t;
  if (clock_id != CLOCK_REALTIME) {
    errno = EINVAL;
    return -1;
  }
  if (__ria_call_time(RIA_OP_TIME_GET, &t) < 0)
    return -1;
  tp->tv_sec = t;
  tp->tv_nsec = 0;
  return 0;
}
