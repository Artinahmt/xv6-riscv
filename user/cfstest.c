#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define DURATION 300   // تیک (هر تیک در QEMU حدود 0.1 ثانیه است)

struct result { int nice; long count; };

static const int w_table[40] = {
  88761, 71755, 56483, 46273, 36291, 29154, 23254, 18705, 14949, 11916,
   9548,  7620,  6100,  4904,  3906,  3121,  2501,  1991,  1586,  1277,
   1024,   820,   655,   526,   423,   335,   272,   215,   172,   137,
    110,    87,    70,    56,    45,    36,    29,    23,    18,    15,
};

int
main(int argc, char *argv[])
{
  int nices[8];
  int n = 0;

  if(argc > 1 && strcmp(argv[1], "3") == 0){
    nices[n++] = -5; nices[n++] = 0; nices[n++] = 5;
  } else {
    nices[n++] = 0;  nices[n++] = 5;
  }

  int fd[2];
  if(pipe(fd) < 0){
    printf("pipe failed\n");
    exit(1);
  }

  int end = uptime() + DURATION;   // زمان پایان مشترک برای همه

  for(int i = 0; i < n; i++){
    int pid = fork();
    if(pid < 0){
      printf("fork failed\n");
      exit(1);
    }
    if(pid == 0){
      if(setnice(getpid(), nices[i]) < 0){
        printf("setnice failed\n");
        exit(1);
      }
      long counter = 0;
      while(1){
        counter++;
        if((counter & 1023) == 0 && uptime() >= end)
          break;
      }
      struct result r;
      r.nice = nices[i];
      r.count = counter;
      write(fd[1], &r, sizeof(r));
      exit(0);
    }
  }

  close(fd[1]);
  for(int i = 0; i < n; i++)
    wait(0);

  struct result res[8];
  long total = 0;
  long wsum = 0;
  for(int i = 0; i < n; i++){
    if(read(fd[0], &res[i], sizeof(struct result)) != sizeof(struct result)){
      printf("read failed\n");
      exit(1);
    }
    total += res[i].count;
    wsum += w_table[res[i].nice + 20];
  }

  printf("nice   counter        share%%   expected%%\n");
  for(int i = 0; i < n; i++){
    printf("%d      %ld      %d      %d\n",
           res[i].nice, res[i].count,
           (int)(res[i].count * 100 / total),
           (int)(w_table[res[i].nice + 20] * 100 / wsum));
  }
  exit(0);
}
