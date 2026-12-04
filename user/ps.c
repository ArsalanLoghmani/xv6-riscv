#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/pinfo.h"

static char *states[] = {
  [0] "UNUSED",
  [1] "USED",
  [2] "SLEEPING",
  [3] "RUNNABLE",
  [4] "RUNNING",
  [5] "ZOMBIE"
};

int
main(int argc, char *argv[])
{
  struct pinfo procs[64];
  int n = getprocs(procs, 64);

  if(n < 0) {
    fprintf(2, "ps: getprocs failed\n");
    exit(1);
  }

printf("PID\tPPID\tSTATE\t\tSIZE\tQ\tWAIT\tBURST\tCONF\tNAME\n");
  for(int i = 0; i < n; i++) {
    char *st = (procs[i].state >= 0 && procs[i].state <= 5) ? states[procs[i].state] : "UNKNOWN";
    printf("%d\t%d\t%s\t%d\t%d\t%d\t%d\t%d\t%s\n",
           procs[i].pid,
           procs[i].ppid,
           st,
           (int)procs[i].sz,
           procs[i].queue,
           procs[i].wait_ticks,
           procs[i].burst_time,
           procs[i].confidence,
           procs[i].name);
  }

  exit(0);
}