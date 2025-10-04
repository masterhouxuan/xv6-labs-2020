#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  (void)argc; (void)argv; // unused
  int t = uptime();
  // xv6 的时间单位是 tick（时钟中断次数）
  // 直接打印 tick 数
  printf("%d\n", t);
  exit(0);
}
