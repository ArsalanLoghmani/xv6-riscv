#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/pinfo.h"

int
main(int argc, char *argv[])
{
  struct pinfo procs[64];
  int n;

  printf("=== Starting getprocs tests ===\n");

  if(getprocs(procs, -1) != -1) {
    printf("FAIL: negative max should return -1\n");
    exit(1);
  }
  if(getprocs(0, 10) != -1) {
    printf("FAIL: NULL buffer should return -1\n");
    exit(1);
  }
  printf("PASS: invalid arguments\n");

  if(getprocs(procs, 0) != 0) {
    printf("FAIL: max=0 should return 0\n");
    exit(1);
  }
  printf("PASS: max = 0\n");

  n = getprocs(procs, 2);
  if(n != 2) {
    printf("FAIL: max=2 returned %d instead of 2\n", n);
    exit(1);
  }
  printf("PASS: max truncation (max = 2)\n");

  int p[2];
  pipe(p);
  int child_pids[3];
  int my_pid = getpid();

  for(int i = 0; i < 3; i++) {
    int pid = fork();
    if(pid == 0) {

      char c;
      close(p[1]);
      read(p[0], &c, 1);
      close(p[0]);
      exit(0);
    }
    child_pids[i] = pid;
  }
  close(p[0]);

  n = getprocs(procs, 64);
  int found = 0;
  for(int i = 0; i < n; i++) {
    for(int j = 0; j < 3; j++) {
      if(procs[i].pid == child_pids[j] && procs[i].ppid == my_pid) {
        found++;
      }
    }
  }

  close(p[1]);
  for(int i = 0; i < 3; i++) {
    wait(0);
  }

  if(found != 3) {
    printf("FAIL: expected 3 children, found %d\n", found);
    exit(1);
  }
  printf("PASS: fork children & PPID verification (%d/3 found)\n", found);

  printf("=== ALL TESTS PASSED ===\n");
  exit(0);
}