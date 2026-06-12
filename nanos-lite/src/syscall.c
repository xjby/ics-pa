#include "common.h"
#include "syscall.h"

_RegSet* do_syscall(_RegSet *r) {
  uintptr_t a[4];
  a[0] = SYSCALL_ARG1(r);
  a[1] = SYSCALL_ARG2(r);
  a[2] = SYSCALL_ARG3(r);
  a[3] = SYSCALL_ARG4(r);

  switch (a[0]) {
    case SYS_none:
      r->eax = 1;       // dummy 期望返回值是 1
      break;
    case SYS_exit:
      _halt(a[1]);
      break;
    case SYS_write:
      // a[1]=fd, a[2]=buf, a[3]=count
      // 对于 stdout(1) 和 stderr(2)，通过串口输出字符
      if (a[1] == 1 || a[1] == 2) {
        for (int i = 0; i < a[3]; i++) {
          _putc(((char *)a[2])[i]);
        }
        r->eax = a[3];  // 返回实际写入的字节数
      } else {
        r->eax = -1;    // 不支持的文件描述符
      }
      break;
    default: panic("Unhandled syscall ID = %d", a[0]);
  }

  return NULL;
}