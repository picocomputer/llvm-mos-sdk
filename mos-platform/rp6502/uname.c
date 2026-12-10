#include <__internal.h>
#include <string.h>
#include <sys/utsname.h>

int uname(struct utsname *buf) {
  strcpy(buf->sysname, "llvm-mos");
  strcpy(buf->nodename, "");
  strcpy(buf->release, _VALUE_TO_STRING(__clang_major__) "." _VALUE_TO_STRING(
                           __clang_minor__));
  strcpy(buf->version, "0");
  strcpy(buf->machine, "RP6502");
  return 0;
}
