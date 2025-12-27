#include "types.h"
#include "stat.h"
#include "user.h"

void
reader(int id)
{
  printf(1, "Reader %d attempting to acquire lock\n", id);
  rw_acq_read();
  printf(1, "Reader %d acquired lock\n", id);
  
  sleep(50); // Simulate work and allow other readers to join
  
  printf(1, "Reader %d releasing lock\n", id);
  rw_rel_read();
  exit();
}

void
writer(int id)
{
  printf(1, "Writer %d attempting to acquire lock\n", id);
  rw_acq_write();
  printf(1, "Writer %d acquired lock\n", id);
  
  sleep(50); // Simulate work, checking exclusivity
  
  printf(1, "Writer %d releasing lock\n", id);
  rw_rel_write();
  exit();
}

int
main(int argc, char *argv[])
{
  int i;
  printf(1, "Starting RW Lock Test\n");

  // Create 3 readers
  for(i = 0; i < 3; i++) {
    if(fork() == 0) {
      reader(i);
    }
  }

  // Allow readers to start
  sleep(20);

  // Create 1 writer
  if(fork() == 0) {
    writer(100);
  }

  // Wait for all children (3 readers + 1 writer)
  for(i = 0; i < 4; i++) {
    wait();
  }

  printf(1, "RW Lock Test Finished\n");
  exit();
}