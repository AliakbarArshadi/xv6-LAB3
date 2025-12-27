#include "types.h"
#include "user.h"

void worker(int priority) {
  printf(1, "Child (PID %d) requesting lock with Priority %d\n", getpid(), priority);
  plock_acquire(priority);
  
  // Critical Section
  printf(1, ">>> Child (PID %d, Prio %d) ACQUIRED lock!\n", getpid(), priority);
  sleep(50); // Hold it for a bit
  
  plock_release();
  printf(1, "Child (PID %d) released lock\n", getpid());
  exit();
}

int main(void) {
  printf(1, "Starting Priority Lock Test...\n");

  // 1. Parent grabs lock first to force everyone else to queue up
  plock_acquire(100);
  printf(1, "Parent has the lock. Creating children...\n");

  // 2. Create children with INCREASING priority
  // If it was FIFO, they would run in creation order (10, 20, 30).
  // Since it's Priority, they should run in reverse (30, 20, 10).
  
  int pids[3];
  int priorities[3] = {10, 20, 30};

  for(int i=0; i<3; i++) {
    pids[i] = fork();
    if(pids[i] == 0) {
      worker(priorities[i]);
    }
    sleep(10); // Short delay to ensure they arrive in order 10 -> 20 -> 30
  }

  printf(1, "All children waiting. Parent releasing lock...\n");
  plock_release();

  // Wait for everyone
  for(int i=0; i<3; i++) wait();

  printf(1, "Test Finished.\n");
  exit();
}