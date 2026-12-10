#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int bursts[] = {10, 3, 7, 1, 5};
  int dur = 3000;   // مدت اجرا (تیک)
  for(int i = 0; i < 5; i++){
    if(fork() == 0){
      setsched(bursts[i], 70);
      pause(100);   // اگر در نسخه‌ی شما sleep نبود، pause(100) را امتحان کنید
      int start = uptime();
      long cnt = 0;
      while(uptime() - start < dur)
        cnt++;
      printf("child %d (burst=%d) count=%ld\n", getpid(), bursts[i], cnt);
      exit(0);
    }
  }
  for(int i = 0; i < 5; i++)
    wait(0);
  exit(0);
}