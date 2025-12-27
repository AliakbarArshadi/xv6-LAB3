#ifndef PLOCK_H
#define PLOCK_H

struct plnode {
  struct proc *proc;   // The process waiting
  int priority;        // Its priority (higher = better)
  struct plnode *next; // Next node in the list
};

struct plock {
  struct spinlock lk;  // Protects the plock internals
  int locked;          // 1 if locked, 0 if free
  struct plnode *head; // Head of the waiting queue
  char *name;
};

#endif