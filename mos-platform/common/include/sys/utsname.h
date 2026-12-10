#ifndef _SYS_UTSNAME_H
#define _SYS_UTSNAME_H

#ifdef __cplusplus
extern "C" {
#endif

struct utsname {
  char sysname[17];
  char nodename[9];
  char release[9];
  char version[9];
  char machine[25];
};

int uname(struct utsname *buf);

#ifdef __cplusplus
}
#endif

#endif // not _SYS_UTSNAME_H
