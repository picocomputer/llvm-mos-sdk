#include <time.h>

time_t time(time_t *timep) {
  struct timespec ts;
  time_t t = clock_gettime(CLOCK_REALTIME, &ts) ? (time_t)-1 : ts.tv_sec;
  if (timep)
    *timep = t;
  return t;
}
