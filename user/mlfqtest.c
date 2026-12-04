#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/pinfo.h"

static struct pinfo procs[64]; 

void
spin(int loops)
{
  volatile int x = 0;
  for(int i = 0; i < loops; i++) {
    x += i;
  }
}

void
print_my_children(int *pids, int n)
{
  int total = getprocs(procs, 64);
  printf("PID\tSTATE\tQ\tWAIT\tBURST\tCONF\n");
  for(int i = 0; i < total; i++) {
    for(int j = 0; j < n; j++) {
      if(procs[i].pid == pids[j]) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               procs[i].pid, procs[i].state, procs[i].queue,
               procs[i].wait_ticks, procs[i].burst_time, procs[i].confidence);
      }
    }
  }
}

int
main(int argc, char *argv[])
{
  int pids[3];

  int bursts[3] = {100, 50, 5};
  int confs[3]  = {80, 80, 95};
  int rounds[3] = {400, 100, 100};

  printf("=== Starting MLFQ Test ===\n");

  for(int i = 0; i < 3; i++) {
    int pid = fork();
    if(pid == 0) {
      setsjf(bursts[i], confs[i]);
      for(int r = 0; r < rounds[i]; r++) {
        spin(30000000);
      }
      printf("[DONE] child %d (pid=%d, burst=%d) finished at tick %d\n",
             i, getpid(), bursts[i], uptime());
      exit(0);
    }
    pids[i] = pid;
  }

  for(int s = 0; s < 5; s++) {
    printf("\n--- Snapshot %d (tick %d) ---\n", s, uptime());
    print_my_children(pids, 3);
    pause(250);
  }

  for(int i = 0; i < 3; i++) {
    wait(0);
  }

  printf("=== MLFQ Test Finished ===\n");
  exit(0);
}