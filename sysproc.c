#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "rwlock.h"
#include "plock.h"

extern struct plock global_plock;
struct sleeplock testlock;
struct rwlock testrw; 

int
sys_plock_acquire(void)
{
  int priority;
  if(argint(0, &priority) < 0)
    return -1;
  plock_acquire(&global_plock, priority);
  return 0;
}

int
sys_plock_release(void)
{
  plock_release(&global_plock);
  return 0;
}

void
testlockinit(void)
{
  initsleeplock(&testlock, "test_sleep_lock");
}

int
sys_getlockstat(void)
{
  uint64 *user_score;
  if(argptr(0, (void*)&user_score, sizeof(uint64)*NCPU) < 0)
    return -1;

  struct spinlock *target_lk = &testlock.lk; 
  uint64 kernel_score[NCPU]; 

  for(int i = 0; i < NCPU; i++) {
    uint64 spins = target_lk->total_spins[i];
    uint64 acqs = target_lk->acq_count[i];
    if (spins == 0) {
        kernel_score[i] = 0;
    } else {
        kernel_score[i] = (uint)spins /(uint)acqs;
    }
  }
  memmove(user_score, kernel_score, sizeof(kernel_score));
  return 0;
}

int
sys_test_lock_acquire(void)
{
  acquiresleep(&testlock); 
  return 0;
}

void testrwinit(void) {
  rwlock_init(&testrw, "test_rw_lock");
}

int sys_rw_acq_read(void) {
  rwlock_acquire_read(&testrw);
  return 0;
}

int sys_rw_rel_read(void) {
  rwlock_release_read(&testrw);
  return 0;
}

int sys_rw_acq_write(void) {
  rwlock_acquire_write(&testrw);
  return 0;
}

int sys_rw_rel_write(void) {
  rwlock_release_write(&testrw);
  return 0;
}

int
sys_test_lock_release(void)
{
  releasesleep(&testlock); 
  return 0;
}

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
