#ifndef USERPROG_CHILD_PROCESS_H
#define USERPROG_CHILD_PROCESS_H

#include "threads/synch.h"
#include <list.h>

/* Metadata for a child process. */
struct child_process {
    tid_t tid;                  /* Thread ID of the child process. */
    int exit_status;            /* Exit status of the child process. */
    struct semaphore sema;      /* Semaphore to synchronize parent and child. */
    struct list_elem elem;      /* List element for the parent's child list. */
};

#endif /* USERPROG_CHILD_PROCESS_H */
