/* Cygnus newlib 2.7-96Q3 sys/sh/syscalls.c */
#include "cygnus/reent.h"
#include "cygnus/syscall.h"

extern char end;
int
_read (int file,
       char *ptr,
       int len)
{
  return __trap34 (SYS_read, file, ptr, len);
}

int
_lseek (int file,
	int ptr,
	int dir)
{
  return __trap34 (SYS_lseek, file, ptr, dir);
}

int
_write ( int file,
	 char *ptr,
	 int len)
{
  return __trap34 (SYS_write, file, ptr, len);
}

int
_close (int file)
{
  return __trap34 (SYS_close, file, 0, 0);
}

static const char heap_collision[] = "Heap and stack collision\n";

void *
_sbrk (int incr)
{
  static char *heap_end;
  char *stack_ptr;
  char *prev_heap_end;

  if (heap_end == 0)
    {
      heap_end = &end;
    }
  prev_heap_end = heap_end;
  /* A zero-size allocation reads the current SH stack pointer. */
  stack_ptr = __builtin_alloca(0);
  if (heap_end > stack_ptr)
    {
      _write (1, (char *) heap_collision, sizeof (heap_collision) - 1);
      abort ();
    }
  heap_end += incr;
  return (void *) prev_heap_end;
}

int
_fstat (int file,
	struct stat *st)
{
  st->st_mode = S_IFCHR;
  return 0;
}

int
_open (const char *path,
	int flags)
{
  return __trap34 (SYS_open, path, flags, 0);
}

int
_creat (const char *path,
	int mode)
{
  return __trap34 (SYS_creat, path, mode, 0);
}

int
_unlink (void)
{
  return -1;
}

int
isatty (int fd)
{
  return 1;
}

int
_exit (int n)
{
  return __trap34 (SYS_exit, n, 0, 0);
}

int
_kill (int n, int m)
{
  return __trap34 (SYS_exit, 0xdead, 0, 0);
}

int
_getpid (void)
{
  return 1;
}

void
_raise (void)
{
}

int
_stat (const char *path, struct stat *st)

{
  return __trap34 (SYS_stat, path, st, 0);
}

int
_chmod (const char *path, short mode)
{
  return __trap34 (SYS_chmod, path, mode);
}

int
_chown (const char *path, short owner, short group)
{
  return __trap34 (SYS_chown, path, owner, group);
}

int
_utime (const char *path, char *times)
{
  return __trap34 (SYS_utime, path, times);
}

int
_fork (void)
{
  return __trap34 (SYS_fork);
}

int
_wait (int *statusp)
{
  return __trap34 (SYS_wait);
}

int
_execve (const char *path, char *const argv[], char *const envp[])
{
  return __trap34 (SYS_execve, path, argv, envp);
}

int
_execv (const char *path, char *const argv[])
{
  return __trap34 (SYS_execv, path, argv);
}

int
_pipe (int *fd)
{
  return __trap34 (SYS_pipe, fd);
}
