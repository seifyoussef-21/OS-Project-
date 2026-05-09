#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/filemon.h"

char* get_access_name(int type) {
    switch (type) {
        case ACCESS_OPEN: return "OPEN";
        case ACCESS_READ: return "READ";
        case ACCESS_WRITE: return "WRITE";
        case ACCESS_CLOSE: return "CLOSE";
        default: return "UNKNOWN";
    }
}

int main(int argc, char *argv[]) {
    struct file_access_log logs[MAX_LOG_ENTRIES];
    int count = getfileaccesses(logs, MAX_LOG_ENTRIES);

    if (count < 0) {
        printf("Error: Could not retrieve file accesses.\n");
        exit(1);
    }

    if (count == 0) {
        printf("No file accesses recorded yet.\n");
        exit(0);
    }

    printf("=== SECURE FILE ACCESS MONITOR ===\n");
    printf("%-5s | %-12s | %-10s | %s\n", "PID", "Process", "Access", "File");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-5d | %-12s | %-10s | %s\n",
            logs[i].pid,
            logs[i].proc_name,
            get_access_name(logs[i].access_type),
            logs[i].filename
        );
    }
    printf("------------------------------------------------------------\n");
    printf("Total records: %d\n", count);

    exit(0);
}
