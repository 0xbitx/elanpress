



















#pragma once

#include "fp-image.h"












typedef enum {
  FPI_IMAGE_NONE            = 0,
  FPI_IMAGE_V_FLIPPED       = 1 << 0,
  FPI_IMAGE_H_FLIPPED       = 1 << 1,
  FPI_IMAGE_COLORS_INVERTED = 1 << 2,
  FPI_IMAGE_PARTIAL         = 1 << 3,
} FpiImageFlags;











struct _FpImage
{

  GObject parent;


  guint         width;
  guint         height;

  gdouble       ppmm;

  FpiImageFlags flags;


  guint8    *data;
  guint8    *binarized;

  GPtrArray *minutiae;

  gboolean   detection_in_progress;
};

gint fpi_std_sq_dev (const guint8 *buf,
                     gint          size);
gint fpi_mean_sq_diff_norm (const guint8 *buf1,
                            const guint8 *buf2,
                            gint          size);

FpImage *fpi_image_resize (FpImage *orig,
                           guint    w_factor,
                           guint    h_factor);
