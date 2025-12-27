#include "types.h"
#include "user.h"

int main(void) {
  printf(1, "Starting Sleeplock Ownership Test...\n");

  test_lock_acquire(); 
  printf(1, "Parent (PID %d) acquired the lock.\n", getpid()); 

  int pid = fork();

  if (pid < 0) {
    printf(1, "Fork failed\n");
    exit();
  }

  if (pid == 0) {
    printf(1, "Child (PID %d) attempting to release parent's lock...\n", getpid()); 
    test_lock_release(); 
    
    
    exit();
  } else {
    wait(); 
    printf(1, "Parent releasing lock normally.\n");
    test_lock_release();
  }

  exit();
}