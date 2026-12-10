#include "rp6502.h"
#include <time.h>

// Runs a RIA op that returns a 64-bit time_t on the XSTACK.
// Returns -1 with errno set by the OS, else 0 with the time in *t.
int __ria_call_time(unsigned char op, time_t *t) {
  unsigned i;
  RIA.op = op;
  if (ria_spin() < 0)
    return -1;
  for (i = 0; i < sizeof(*t); i++)
    ((char *)t)[i] = RIA.xstack;
  return 0;
}
