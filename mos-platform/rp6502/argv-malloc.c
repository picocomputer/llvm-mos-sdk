#include <stdlib.h>

/* Linking this object gives main() its arguments, in memory from malloc(). */
void *__argv_mem(size_t size) { return malloc(size); }
