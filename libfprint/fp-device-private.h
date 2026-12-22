



















#pragma once

#include "fpi-device.h"





#define TEMP_COLD_THRESH (0.26894142136999512075)
#define TEMP_WARM_HOT_THRESH (1.0 - TEMP_COLD_THRESH)
#define TEMP_HOT_WARM_THRESH (0.5)


#define TEMP_DELAY_SECONDS 0.1




#define DEFAULT_TEMP_HOT_SECONDS (3 * 60)
#define DEFAULT_TEMP_COLD_SECONDS (9 * 60)

typedef struct
{
  FpDeviceType type;

  GUsbDevice  *usb_device;
  gchar       *virtual_env;
  struct
  {
    gchar *spidev_path;
    gchar *hidraw_path;
  } udev_data;

  gboolean        is_removed;
  gboolean        is_open;
  gboolean        is_suspended;

  gchar          *device_id;
  gchar          *device_name;
  FpScanType      scan_type;
  FpDeviceFeature features;

  guint64         driver_data;

  gint            nr_enroll_stages;
  GSList         *sources;


  FpiDeviceAction     current_action;
  GTask              *current_task;
  GError             *current_cancellation_reason;
  GAsyncReadyCallback current_user_cb;
  GCancellable       *current_cancellable;
  gulong              current_cancellable_id;
  gulong              current_task_cancellable_id;
  GSource            *current_idle_cancel_source;
  GSource            *current_task_idle_return_source;


  gboolean            wait_for_finger;
  FpFingerStatusFlags finger_status;


  guint    critical_section;
  GSource *critical_section_flush_source;
  gboolean cancel_queued;
  gboolean suspend_queued;
  gboolean resume_queued;


  GTask  *suspend_resume_task;
  GError *suspend_error;


  GSource      *temp_timeout;
  FpTemperature temp_current;
  gint32        temp_hot_seconds;
  gint32        temp_cold_seconds;
  gint64        temp_last_update;
  gboolean      temp_last_active;
  gdouble       temp_current_ratio;
} FpDevicePrivate;


typedef struct
{
  FpPrint         *print;

  FpEnrollProgress enroll_progress_cb;
  gpointer         enroll_progress_data;
  GDestroyNotify   enroll_progress_destroy;
} FpEnrollData;

typedef struct
{
  FpPrint       *enrolled_print;
  GPtrArray     *gallery;

  gboolean       result_reported;
  FpPrint       *match;
  FpPrint       *print;
  GError        *error;

  FpMatchCb      match_cb;
  gpointer       match_data;
  GDestroyNotify match_destroy;
} FpMatchData;


void fpi_device_suspend (FpDevice *device);
void fpi_device_resume (FpDevice *device);

void fpi_device_configure_wakeup (FpDevice *device,
                                  gboolean  enabled);
void fpi_device_update_temp (FpDevice *device,
                             gboolean  is_active);
