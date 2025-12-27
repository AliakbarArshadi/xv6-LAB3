#include "types.h"
#include "user.h"

#define NCPU 8 

int main(void) {
  uint64 scores[NCPU];
  
  printf(1, "Starting Heavy Contention Test...\n");

  // Reset/Get initial stats
  getlockstat(scores);
    printf(1, "\nFirst Scores:\n");
  for(int i=0; i<NCPU; i++) {
    // If the score is 0, it means that CPU didn't face contention 
    // OR the integer division rounded down.
    printf(1, "CPU %d: %d\n", i, (int)scores[i]);
  }

  int children = 4;
  int pid;

  // Fork children
  for(int i = 0; i < children; i++) {
    pid = fork();
    if(pid == 0) {
      // --- CHILD PROCESS ---
      // We loop MANY times to increase chance of collision
      for(int j = 0; j < 500; j++) {
        test_lock_acquire();
        
        // HEAVY WORK: Hold the lock for a long time!
        // volatile ensures the compiler doesn't delete this useless loop
        volatile int x = 0;
        for(int k = 0; k < 50000; k++) {
           x = x + 1; 
        }

        test_lock_release();
        
        // REST: Short rest outside the lock to let others try
        // (Optional, but helps rotation)
      }
    exit();
    }
  }

  // Parent waits for all children
  for(int i = 0; i < children; i++) {
    wait();
  }

  // Get Final Stats
  getlockstat(scores);
  
  printf(1, "\nFinal Scores:\n");
  for(int i=0; i<NCPU; i++) {
    // If the score is 0, it means that CPU didn't face contention 
    // OR the integer division rounded down.
    printf(1, "CPU %d: %d\n", i, (int)scores[i]);
  }

  exit();
}