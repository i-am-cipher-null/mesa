/*
 * Copyright © 2014-2018 NVIDIA Corporation
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice (including the next
 * paragraph) shall be included in all copies or substantial portions of the
 * Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#include <fcntl.h>

#include "util/os_file.h"
#include "util/u_screen.h"

#ifdef GALLIUM_GRATE
#include <xf86drm.h>
#include "grate/grate_screen.h"
#endif
#include "tegra_drm_public.h"

#ifdef GALLIUM_GRATE
static bool
use_grate(int fd)
{
   drmDevicePtr dev;
   bool use_grate = false;

   if (drmGetDevice2(fd, 0, &dev) == 0) {
      if (dev->bustype == DRM_BUS_HOST1X && dev->deviceinfo.host1x) {
         char **compatible = dev->deviceinfo.host1x->compatible;
         for (char **compat = compatible; *compat; compat++) {
            if (strstr(*compat, "nvidia,tegra20") ||
                strstr(*compat, "nvidia,tegra30") ||
                strstr(*compat, "nvidia,tegra114"))
               use_grate = true;
         }
      }
      drmFreeDevice(&dev);
   }
   return use_grate;
}
#endif

static struct pipe_screen *
tegra_or_grate_screen_create(int fd, const struct pipe_screen_config *config,
                             struct renderonly *ro) {
#ifdef GALLIUM_GRATE
   if (use_grate(fd))
      return grate_screen_create(fd);
#endif

#ifdef GALLIUM_TEGRA
   return tegra_screen_create(fd);
#endif

   return NULL;
}

struct pipe_screen *
tegra_drm_screen_create(int fd, const struct pipe_screen_config *config)
{
   return u_pipe_screen_lookup_or_create(os_dupfd_cloexec(fd), config, NULL,
                                         tegra_or_grate_screen_create);
}
