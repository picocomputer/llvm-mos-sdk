#include <errno.h>
#include <time.h>

// The clock counts whole seconds.
int clock_getres(clockid_t clock_id, struct timespec *res) {
  if (clock_id != CLOCK_REALTIME) {
    errno = EINVAL;
    return -1;
  }
  if (res) {
    res->tv_sec = 1;
    res->tv_nsec = 0;
  }
  return 0;
}
