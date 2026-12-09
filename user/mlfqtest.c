#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static struct pinfo processes[NPROC];

int
main(void)
{
  int children[3];
  int pid = getpid();

  printf("Starting MLFQ test...\n");

  // Create three child processes.
  for(int i = 0; i < 3; i++) {
    int child = fork();

    if(child < 0) {
      printf("FAIL: fork\n");
      exit(1);
    }

    if(child == 0) {
      printf("Child %d started\n", getpid());

      // CPU-bound workload.
      for(volatile int j = 0; j < 10000000; j++)
        ;

      printf("Child %d finished\n", getpid());
      exit(0);
    }

    children[i] = child;
  }

  // Inspect process scheduling information.
  int count = getprocs(processes, NPROC);

  if(count < 0) {
    printf("FAIL: getprocs\n");
    exit(1);
  }

  printf("\nPID QUEUE WAIT BURST CONF Q_TICKS\n");

  for(int i = 0; i < count; i++) {
    if(processes[i].pid == pid ||
       processes[i].pid == children[0] ||
       processes[i].pid == children[1] ||
       processes[i].pid == children[2]) {

      printf("%d %d %d %d %d %d\n",
             processes[i].pid,
             processes[i].queue,
             (int)processes[i].waiting_time,
             processes[i].burst_time,
             processes[i].confidence,
             processes[i].quantum_ticks);
    }
  }

  for(int i = 0; i < 3; i++)
    wait(0);

  printf("\nMLFQ test completed.\n");
  exit(0);
}