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
printf("PID\tPPID\tSTATE\t\tSIZE\tQUEUE\tWAIT\tBURST\tCONF\tNAME\n");
  for(int i = 0; i < count; i++) {
    char *state;

    switch(processes[i].state) {
    case 1:
      state = "USED      ";
      break;
    case 2:
      state = "SLEEPING";
      break;
    case 3:
      state = "RUNNABLE   ";
      break;
    case 4:
      state = "RUNNING    ";
      break;
    case 5:
      state = "ZOMBIE  ";
      break;
    default:
      state = "UNKNOWN  ";
      break;
    }

    
// برای هر سطر:
printf("%d\t%d\t%s\t%d\t%d\t%d\t%d\t%d\t%s\n", processes[i].pid, processes[i].ppid, state,
       (int)processes[i].sz, processes[i].queue, processes[i].wait_time, processes[i].burst,
       processes[i].confidence, processes[i].name);
  }

  exit(0);
}