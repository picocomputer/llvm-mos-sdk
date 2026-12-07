#include "rp6502.h"
#include <errno.h>
#include <time.h>

// The clock counts whole seconds, so tv_nsec is truncated.
// The OS refuses with EACCES; POSIX wants EPERM, which llvm-mos lacks.
int clock_settime(clockid_t clock_id, const struct timespec *tp) {
  if (clock_id != CLOCK_REALTIME || tp->tv_nsec < 0 ||
      tp->tv_nsec >= 1000000000L) {
    errno = EINVAL;
    return -1;
  }
  return time_set(tp->tv_sec);
}
