#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int
main(void)
{
  struct pinfo processes[NPROC];

  int count = getprocs(processes, NPROC);

  if(count < 0) {
    printf("ps: getprocs failed\n");
    exit(1);
  }

  //printf("PID  PPID  STATE      SIZE  NAME\n");

  for(int i = 0; i < count; i++) {
    char *state;

    switch(processes[i].state) {
    case 1:
      state = "USED";
      break;
    case 2:
      state = "SLEEPING";
      break;
    case 3:
      state = "RUNNABLE";
      break;
    case 4:
      state = "RUNNING";
      break;
    case 5:
      state = "ZOMBIE";
      break;
    default:
      state = "UNKNOWN";
      break;
    }

    printf("PID PPID STATE SIZE QUEUE WAIT BURST CONF NAME\n");
// برای هر سطر:
printf("%d %d %s %d %d %d %d %d %s\n", b[i].pid, b[i].ppid, st,
       (int)b[i].sz, b[i].queue, b[i].wait_time, b[i].burst,
       b[i].confidence, b[i].name);
  }

  exit(0);
}