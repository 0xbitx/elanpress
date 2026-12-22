























#pragma once

#include "fpi-device.h"
#include "fpi-usb-transfer.h"
#include "elanpress-match.h"

#define ELANPRESS_VEND_ID 0x04f3

#define ELANPRESS_EP_CMD_OUT (0x1 | FPI_USB_ENDPOINT_OUT)
#define ELANPRESS_EP_CMD_IN (0x3 | FPI_USB_ENDPOINT_IN)
#define ELANPRESS_EP_IMG_IN (0x2 | FPI_USB_ENDPOINT_IN)

#define ELANPRESS_CMD_LEN 2
#define ELANPRESS_CMD_TIMEOUT 5000
#define ELANPRESS_FRAME_TIMEOUT 2000



#define ELANPRESS_WAIT_FINGER_TIMEOUT 10000


#define ELANPRESS_FINGER_GONE_TIMEOUT 300


#define ELANPRESS_POLL_INTERVAL_MS 30


#define ELANPRESS_FINGER_PRESENT 0x55


#define ELANPRESS_MIN_FRAMES 3



#define ELANPRESS_MAX_PROBES 3


#define ELANPRESS_ENROLL_STAGES 20




#define ELANPRESS_BG_MAX_DELTA 500
#define ELANPRESS_BG_ATTEMPTS 8


#define ELANPRESS_BG_ATTEMPTS_FIRST 60

#define ELANPRESS_MIN_CALIBRATION_FW 0x0138






#define ELANPRESS_CALIBRATED_MIN_BG_MEAN 500
#define ELANPRESS_CALIBRATED_MAX_CALIB_MEAN 10000


#define ELANPRESS_CALIB_POLLS 100
#define ELANPRESS_CALIB_POLL_MS 50
#define ELANPRESS_CALIB_RUNNING 0x01
#define ELANPRESS_CALIB_DONE 0x03

G_DECLARE_FINAL_TYPE (FpiDeviceElanPress, fpi_device_elanpress, FPI,
                      DEVICE_ELANPRESS, FpDevice);


enum {
  ELANPRESS_0C3D,
  ELANPRESS_0C4B,
  ELANPRESS_0C4D,
  ELANPRESS_0C63,
  ELANPRESS_0C6E,
  ELANPRESS_0903,
};

static const ElanpressDeviceConfig elanpress_devices[] = {




  [ELANPRESS_0C3D] = { 0.76, 20, 3, 0.85, 0 },



  [ELANPRESS_0C4B] = { 0.85, 40, 3, 0.85, 0 },







  [ELANPRESS_0C4D] = { 0.86, 20, 1, 0.95, 0 },


  [ELANPRESS_0C63] = { 0.85, 20, 3, 0.85, 0 },






  [ELANPRESS_0C6E] = { 0.80, 20, 1, 0.95, 0 },





  [ELANPRESS_0903] = { 0.95, 40, 3, 0.85, 3 },
};

static const FpIdEntry elanpress_id_table[] = {
  {.vid = ELANPRESS_VEND_ID, .pid = 0x0903, .driver_data = ELANPRESS_0903, },
  {.vid = ELANPRESS_VEND_ID, .pid = 0x0c3d, .driver_data = ELANPRESS_0C3D, },
  {.vid = ELANPRESS_VEND_ID, .pid = 0x0c4b, .driver_data = ELANPRESS_0C4B, },
  {.vid = ELANPRESS_VEND_ID, .pid = 0x0c4d, .driver_data = ELANPRESS_0C4D, },
  {.vid = ELANPRESS_VEND_ID, .pid = 0x0c63, .driver_data = ELANPRESS_0C63, },
  {.vid = ELANPRESS_VEND_ID, .pid = 0x0c6e, .driver_data = ELANPRESS_0C6E, },
  {.vid = 0, .pid = 0, },
};
