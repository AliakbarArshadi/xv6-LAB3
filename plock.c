#include "types.h"
#include "defs.h"
#include "param.h"
#include "x86.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "plock.h"

struct plock global_plock; // The global lock instance [cite: 121]

// A pool of nodes to avoid malloc/kalloc overhead
struct plnode node_pool[NPROC]; 

// Helper to get a free node from the pool
struct plnode*
alloc_node(void)
{
  for(int i = 0; i < NPROC; i++) {
    if(node_pool[i].proc == 0) { // Found an unused slot
      return &node_pool[i];
    }
  }
  panic("plock: no free nodes"); // Should not happen if size is NPROC
  return 0;
}

// Helper to free a node
void
free_node(struct plnode *n)
{
  n->proc = 0;
  n->next = 0;
}

void
plock_init(struct plock *pl, char *name)
{
  initlock(&pl->lk, name);
  pl->locked = 0;
  pl->head = 0;
  pl->name = name;
  
  // Clear the node pool
  for(int i = 0; i < NPROC; i++)
    node_pool[i].proc = 0;
}

// Initialize the global lock (call this in main.c)
void
init_global_plock(void)
{
  plock_init(&global_plock, "global_priority_lock");
}
