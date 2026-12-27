/*
 * ion_open/ion_alloc_fd/ion_close for the spes fingerprint HALs.
 * Their only ION user is the QSEECom shared buffer, served here by the
 * qcom,qseecom DMA-BUF heap (kernel 5.15 has no /dev/ion).
 */
#include <errno.h>
#include <fcntl.h>
#include <linux/dma-heap.h>
#include <stddef.h>
#include <sys/ioctl.h>
#include <unistd.h>

int ion_open(void) {
    int fd = open("/dev/dma_heap/qcom,qseecom", O_RDONLY | O_CLOEXEC);
    return fd < 0 ? -errno : fd;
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
