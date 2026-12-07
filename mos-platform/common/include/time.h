// Stub implementation of time.h.

#ifndef _TIME_H_
#define _TIME_H_

#include <__clock_t.h>
#include <__clockid_t.h>
#include <__time_t.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

struct tm {
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
};

struct timespec {
  time_t tv_sec;
  long tv_nsec;
};

#define CLOCK_REALTIME 0

clock_t clock(void);
time_t time(time_t *timep);
time_t mktime(struct tm *timep);
struct tm *gmtime(const time_t *timep);
struct tm *localtime(const time_t *timep);
size_t strftime(char *s, size_t maxsize, const char *format,
                const struct tm *timep);
char *asctime(const struct tm *timep);
char *ctime(const time_t *timep);
int clock_getres(clockid_t clock_id, struct timespec *res);
int clock_gettime(clockid_t clock_id, struct timespec *tp);
int clock_settime(clockid_t clock_id, const struct timespec *tp);

#ifdef __cplusplus
}
#endif

#endif // not _TIME_H_
