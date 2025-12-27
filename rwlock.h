// Reader-Writer lock
struct rwlock {
  struct spinlock lk; // spinlock protecting this lock
  int readers;        // count of active readers
  int writer;         // 1 if a writer is active/waiting, 0 otherwise
  char *name;         // Name of lock
};
