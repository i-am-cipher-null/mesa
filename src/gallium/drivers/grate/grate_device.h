#ifndef GRATE_DEVICE_H
#define GRATE_DEVICE_H


#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include <util/sparse_array.h>

#ifndef __maybe_unused
#define __maybe_unused  __attribute__((unused))
#endif

struct grate_device {
    bool close;

    /* Device handle */
    int fd;

#ifndef NDEBUG
    bool debug_bo;
#endif

   pthread_mutex_t bo_map_lock;
   struct util_sparse_array bo_map;
};

int grate_device_new(int fd, struct grate_device **drmp);
void grate_device_close(struct grate_device *drm);

static inline struct grate_bo *
grate_lookup_bo(struct grate_device *drm, uint32_t handle)
{
   return util_sparse_array_get(&drm->bo_map, handle);
}

#endif // GRATE_DEVICE_H