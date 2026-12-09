#ifndef _PINFO_H_
#define _PINFO_H_

#include "types.h"

struct pinfo {
  int pid;
  int ppid;
  int state;
  uint64 sz;
  char name[16];

  // MLFQ scheduling information
  int queue;
  uint waiting_time;
  int burst_time;
  int confidence;
  int quantum_ticks;
};

#endif