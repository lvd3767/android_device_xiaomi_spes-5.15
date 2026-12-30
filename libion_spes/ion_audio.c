/*
 * ion_open/ion_alloc_fd/ion_close for libacdbloader (audio calibration),
 * served by a DMA-BUF heap (kernel 5.15 has no /dev/ion). Uncached first:
 * the ADSP reads what userspace wrote without any cache sync.
 */
#include <errno.h>
#include <fcntl.h>
#include <linux/dma-heap.h>
#include <stddef.h>
#include <sys/ioctl.h>
#include <unistd.h>

int ion_open(void) {
    static const char* const heaps[] = {
        "/dev/dma_heap/qcom,system-uncached",
        "/dev/dma_heap/system-uncached",
        "/dev/dma_heap/qcom,system",
    };
    size_t i;
    for (i = 0; i < sizeof(heaps) / sizeof(heaps[0]); i++) {
        int fd = open(heaps[i], O_RDONLY | O_CLOEXEC);
        if (fd >= 0) return fd;
    }
    return -errno;
}

int ion_close(int fd) {
    return close(fd) < 0 ? -errno : 0;
}

int ion_alloc_fd(int fd, size_t len, size_t align, unsigned int heap_mask,
                 unsigned int flags, int* handle_fd) {
    struct dma_heap_allocation_data data = {
        .len = len,
        .fd_flags = O_RDWR | O_CLOEXEC,
    };
    (void)align;
    (void)heap_mask;
    (void)flags;
    if (ioctl(fd, DMA_HEAP_IOCTL_ALLOC, &data) < 0) return -errno;
    *handle_fd = (int)data.fd;
    return 0;
}
