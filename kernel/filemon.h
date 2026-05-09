#ifndef FILEMON_H
#define FILEMON_H

#define MAX_LOG_ENTRIES 100

// Access types
#define ACCESS_OPEN  1
#define ACCESS_READ  2
#define ACCESS_WRITE 3
#define ACCESS_CLOSE 4

struct file_access_log {
  int pid;
  char proc_name[16];
  char filename[128]; // Max path length is usually less, using 128 for safety
  int access_type;
};

#endif
