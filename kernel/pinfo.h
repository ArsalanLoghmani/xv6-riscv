#ifndef _PINFO_H_
#define _PINFO_H_

#include "types.h"

struct pinfo {
  int pid;        // شناسه فرآیند
  int ppid;       // شناسه فرآیند والد
  int state;      // وضعیت فرآیند (به صورت عددی)
  uint64 sz;      // حجم حافظه اشغال شده (به بایت)
  char name[16];  // نام فرآیند
};

#endif