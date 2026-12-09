#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int
main(void)
{
  static struct pinfo processes[NPROC];
  int count;
  int found_self = 0;
  int found_child = 0;
  int pid = getpid();

  printf("Testing getprocs...\n");

  // Test 1: max = 0
  if(getprocs(processes, 0) != 0) {
    printf("FAIL: max=0\n");
    exit(1);
  }
  printf("PASS: max=0\n");

  // Test 2: negative max
  if(getprocs(processes, -1) != -1) {
    printf("FAIL: negative max\n");
    exit(1);
  }
  printf("PASS: negative max\n");

  // Test 3: invalid null pointer
  if(getprocs((struct pinfo *)0, 1) != -1) {
    printf("FAIL: null pointer\n");
    exit(1);
  }
  printf("PASS: null pointer\n");

  // Test 4: create a child
  int child = fork();

  if(child < 0) {
    printf("FAIL: fork\n");
    exit(1);
  }

  if(child == 0) {
    // Child stays alive until parent finishes checking.
    for(volatile int i = 0; i < 10000000; i++)
      ;
    exit(0);
  }

  // Parent collects process information.
  count = getprocs(processes, NPROC);

  if(count < 0 || count > NPROC) {
    printf("FAIL: invalid process count\n");
    wait(0);
    exit(1);
  }

  printf("PASS: valid process count (%d)\n", count);

  for(int i = 0; i < count; i++) {
    if(processes[i].pid == pid)
      found_self = 1;

    if(processes[i].pid == child && processes[i].ppid == pid)
      found_child = 1;
  }

  if(!found_self) {
    printf("FAIL: current process not found\n");
    wait(0);
    exit(1);
  }
  printf("PASS: current process found\n");

  if(!found_child) {
    printf("FAIL: child or PPID incorrect\n");
    wait(0);
    exit(1);
  }
  printf("PASS: child and PPID correct\n");

  wait(0);

  printf("All getprocs tests passed!\n");
  exit(0);
}