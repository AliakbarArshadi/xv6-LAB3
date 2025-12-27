#include "types.h"
#include "defs.h"
#include "param.h"
#include "x86.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "plock.h"

struct plock global_plock; // The global lock instance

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

void
plock_acquire(struct plock *pl, int priority)
{
  acquire(&pl->lk);

  // If free, take it immediately
  if(pl->locked == 0) {
    pl->locked = 1;
    release(&pl->lk);
    return;
  }

  // If busy, create a node and add to queue
  struct plnode *node = alloc_node();
  node->proc = myproc();
  node->priority = priority;
  
  // Add to head of list (order doesn't matter yet, we search on release)
  node->next = pl->head;
  pl->head = node;

  // Sleep. IMPORTANT: We sleep on the *node*, not the lock address.
  sleep(node, &pl->lk);
  
  // HANDOFF SUCCESS:
  // When we wake up here, the previous owner has already passed 
  // the 'locked' state to us. We don't need to set locked=1.
  
  // We just need to clean up our node (it was already removed from list by release)
  free_node(node);
  
  release(&pl->lk);
}

void
plock_release(struct plock *pl)
{
  acquire(&pl->lk);

  if(pl->head == 0) {
    // No one is waiting, just unlock
    pl->locked = 0;
    release(&pl->lk);
    return;
  }

  // Find the highest priority node
  struct plnode *max_node = pl->head;
  struct plnode *prev = 0;
  struct plnode *max_prev = 0;
  
  struct plnode *curr = pl->head;

  while(curr != 0) {
    if(curr->priority > max_node->priority) { // Strict Priority
      max_node = curr;
      max_prev = prev;
    }
    prev = curr;
    curr = curr->next;
  }

  // Remove max_node from the list
  if(max_prev == 0) {
    pl->head = max_node->next; // Removing head
  } else {
    max_prev->next = max_node->next; // Removing middle/tail
  }

  // HANDOFF: Transfer ownership directly. 
  // We leave pl->locked as 1. The waking process inherits it.
  
  wakeup(max_node); // Wake up ONLY the winner

  release(&pl->lk);
}
