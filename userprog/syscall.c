#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "userprog/pagedir.h"
#include "devices/input.h"

/* Validates a user pointer. */
static void validate_user_pointer(const void *uaddr) {
  if (!is_user_vaddr(uaddr) || pagedir_get_page(thread_current()->pagedir, uaddr) == NULL) {
    thread_exit();
  }
}

/* Reads a byte from user memory. */
static int get_user(const uint8_t *uaddr) {
  validate_user_pointer(uaddr);
  int result;
  asm volatile ("movl $1f, %0; movzbl %1, %0; 1:"
                : "=&a" (result) : "m" (*uaddr));
  return result;
}

/* Writes a byte to user memory. */
static bool put_user(uint8_t *udst, uint8_t byte) {
  validate_user_pointer(udst);
  int error_code;
  asm volatile ("movl $1f, %0; movb %b2, %1; 1:"
                : "=&a" (error_code), "=m" (*udst) : "q" (byte));
  return error_code != -1;
}

static void syscall_handler (struct intr_frame *);

void
syscall_init (void) 
{
  intr_register_int (0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static int sys_write(int fd, const void *buffer, unsigned size) {
  if (fd == 1) { // STDOUT_FILENO
    putbuf(buffer, size);
    return size;
  }
  return -1;
}

static void
syscall_handler (struct intr_frame *f) 
{
  int syscall_number = *(int *)f->esp;
  switch (syscall_number) {
    case SYS_EXIT:
      {
        int status = *((int *)f->esp + 1);
        printf("%s: exit(%d)\n", thread_name(), status);
        thread_exit();
        break;
      }
    case SYS_WRITE:
      {
        int fd = *((int *)f->esp + 1);
        const void *buffer = *((void **)f->esp + 2);
        unsigned size = *((unsigned *)f->esp + 3);
        f->eax = sys_write(fd, buffer, size);
        break;
      }
    default:
      printf("Unimplemented system call: %d\n", syscall_number);
      thread_exit();
  }
}
