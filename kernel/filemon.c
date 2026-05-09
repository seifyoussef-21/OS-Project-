#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "spinlock.h"
#include "proc.h"
#include "filemon.h"

struct {
  struct spinlock lock;
  struct file_access_log logs[MAX_LOG_ENTRIES];
  int count;
  int head;
} access_log_buf;

void filemon_init(void) {
  initlock(&access_log_buf.lock, "filemon");
  access_log_buf.count = 0;
  access_log_buf.head = 0;
}

void log_file_access(char *filename, int type) {
  acquire(&access_log_buf.lock);
  
  int i = access_log_buf.head;
  struct proc *p = myproc();
  if (p) {
    access_log_buf.logs[i].pid = p->pid;
    safestrcpy(access_log_buf.logs[i].proc_name, p->name, sizeof(access_log_buf.logs[i].proc_name));
  } else {
    access_log_buf.logs[i].pid = -1;
    safestrcpy(access_log_buf.logs[i].proc_name, "kernel", sizeof(access_log_buf.logs[i].proc_name));
  }
  safestrcpy(access_log_buf.logs[i].filename, filename, sizeof(access_log_buf.logs[i].filename));
  access_log_buf.logs[i].access_type = type;

  access_log_buf.head = (access_log_buf.head + 1) % MAX_LOG_ENTRIES;
  if (access_log_buf.count < MAX_LOG_ENTRIES) {
    access_log_buf.count++;
  }

  release(&access_log_buf.lock);
}

uint64 sys_getfileaccesses(void) {
  uint64 buf;
  int max_entries;
  
  argaddr(0, &buf);
  argint(1, &max_entries);
  
  if (max_entries < 0) return -1;
  
  acquire(&access_log_buf.lock);
  
  int to_copy = access_log_buf.count;
  if (to_copy > max_entries) {
    to_copy = max_entries;
  }
  
  int copied = 0;
  int start = 0;
  if (access_log_buf.count == MAX_LOG_ENTRIES) {
      start = access_log_buf.head;
  }
  struct proc *p = myproc();
  for (int i = 0; i < to_copy; i++) {
      int idx = (start + i) % MAX_LOG_ENTRIES;
      if (copyout(p->pagetable, buf + i * sizeof(struct file_access_log), (char *)&access_log_buf.logs[idx], sizeof(struct file_access_log)) < 0) {
          release(&access_log_buf.lock);
          return -1;
      }
      copied++;
  }
  
  release(&access_log_buf.lock);
  return copied;
}
