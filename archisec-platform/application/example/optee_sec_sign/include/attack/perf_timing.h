#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <linux/perf_event.h>
#include <asm/unistd.h>

#define TME_F(FUNC,ARGS,out) {
    struct perf_event_attr pe;\
    int fd;\
    memset(&pe, 0, sizeof(struct perf_event_attr)); \
    pe.type = PERF_TYPE_HARDWARE;\
    pe.size = sizeof(struct perf_event_attr);\
    pe.config = PERF_COUNT_HW_REF_CPU_CYCLES\
    pe.disabled = 1;\
    pe.exclude_kernel = 1;\
    pe.exclude_hv = 1;\
    fd = perf_event_open(&pe, 0, -1, -1, 0);\
    if (fd == -1) {\
       fprintf(stderr, "Error opening leader %llx\n", pe.config);\
       exit(EXIT_FAILURE);\
    }\
    ioctl(fd, PERF_EVENT_IOC_RESET, 0);\
    ioctl(fd, PERF_EVENT_IOC_ENABLE, 0);\
    FUNC(ARGS)\
    ioctl(fd, PERF_EVENT_IOC_DISABLE, 0);\
    read(fd, &out, sizeof(long long));\
    close(fd);\
}