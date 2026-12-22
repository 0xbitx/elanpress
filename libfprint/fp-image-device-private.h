


















#pragma once

#include "fpi-image-device.h"

#define IMG_ENROLL_STAGES 5

typedef struct
{
  FpiImageDeviceState state;
  gboolean            active;

  gboolean            finger_present;

  gint                enroll_stage;

  gboolean            minutiae_scan_active;
  GError             *action_error;
  FpImage            *capture_image;

  gint                bz3_threshold;
} FpImageDevicePrivate;


void fpi_image_device_activate (FpImageDevice *image_device);
void fpi_image_device_deactivate (FpImageDevice *image_device,
                                  gboolean       cancelling);
