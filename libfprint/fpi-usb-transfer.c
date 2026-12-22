


















#include "fpi-usb-transfer.h"
#include "fpi-log.h"


















G_DEFINE_BOXED_TYPE (FpiUsbTransfer, fpi_usb_transfer, fpi_usb_transfer_ref, fpi_usb_transfer_unref)

static void
log_transfer (FpiUsbTransfer *transfer, gboolean submit, GError *error)
{
  if (fpi_log_is_debug_transfer_enabled ())
    {
      gboolean is_incoming = !!(transfer->endpoint & FPI_USB_ENDPOINT_IN);

      if (!submit)
        {
          g_autofree gchar *error_str = NULL;
          if (error)
            error_str = g_strdup_printf ("with error (%s)", error->message);
          else
            error_str = g_strdup ("successfully");

          g_debug ("Transfer %p completed %s, requested length %zd, actual length %zd, endpoint 0x%x",
                   transfer,
                   error_str,
                   transfer->length,
                   transfer->actual_length,
                   transfer->endpoint);
        }
      else
        {
          g_debug ("Transfer %p submitted, requested length %zd, endpoint 0x%x",
                   transfer,
                   transfer->length,
                   transfer->endpoint);
        }

      if (submit != is_incoming)
        {
          gsize dump_length = is_incoming ? transfer->actual_length : transfer->length;


          if (dump_length <= transfer->length)
            fp_dbg_hex_dump_data (transfer->buffer, dump_length);
        }
    }
}









FpiUsbTransfer *
fpi_usb_transfer_new (FpDevice * device)
{
  FpiUsbTransfer *self;

  g_assert (device != NULL);

  self = g_slice_new0 (FpiUsbTransfer);
  self->ref_count = 1;
  self->type = FP_TRANSFER_NONE;

  self->device = device;

  return self;
}

static void
fpi_usb_transfer_free (FpiUsbTransfer *self)
{
  g_assert (self);
  g_assert_cmpint (self->ref_count, ==, 0);

  if (self->free_buffer && self->buffer)
    self->free_buffer (self->buffer);
  self->buffer = NULL;

  g_slice_free (FpiUsbTransfer, self);
}









FpiUsbTransfer *
fpi_usb_transfer_ref (FpiUsbTransfer *self)
{
  g_return_val_if_fail (self, NULL);
  g_return_val_if_fail (self->ref_count, NULL);

  g_atomic_int_inc (&self->ref_count);

  return self;
}








void
fpi_usb_transfer_unref (FpiUsbTransfer *self)
{
  g_return_if_fail (self);
  g_return_if_fail (self->ref_count);

  if (g_atomic_int_dec_and_test (&self->ref_count))
    fpi_usb_transfer_free (self);
}











void
fpi_usb_transfer_fill_bulk (FpiUsbTransfer *transfer,
                            guint8          endpoint,
                            gsize           length)
{
  fpi_usb_transfer_fill_bulk_full (transfer,
                                   endpoint,
                                   g_malloc0 (length),
                                   length,
                                   g_free);
}











void
fpi_usb_transfer_fill_bulk_full (FpiUsbTransfer *transfer,
                                 guint8          endpoint,
                                 guint8         *buffer,
                                 gsize           length,
                                 GDestroyNotify  free_func)
{
  g_assert (transfer->type == FP_TRANSFER_NONE);
  g_assert (buffer != NULL);

  transfer->type = FP_TRANSFER_BULK;
  transfer->endpoint = endpoint;

  transfer->buffer = buffer;
  transfer->length = length;
  transfer->free_buffer = free_func;
}















void
fpi_usb_transfer_fill_control (FpiUsbTransfer       *transfer,
                               GUsbDeviceDirection   direction,
                               GUsbDeviceRequestType request_type,
                               GUsbDeviceRecipient   recipient,
                               guint8                request,
                               guint16               value,
                               guint16               idx,
                               gsize                 length)
{
  g_assert (transfer->type == FP_TRANSFER_NONE);

  transfer->type = FP_TRANSFER_CONTROL;
  transfer->direction = direction;
  transfer->request_type = request_type;
  transfer->recipient = recipient;
  transfer->request = request;
  transfer->value = value;
  transfer->idx = idx;

  transfer->length = length;
  transfer->buffer = g_malloc0 (length);
  transfer->free_buffer = g_free;
}










void
fpi_usb_transfer_fill_interrupt (FpiUsbTransfer *transfer,
                                 guint8          endpoint,
                                 gsize           length)
{
  fpi_usb_transfer_fill_interrupt_full (transfer,
                                        endpoint,
                                        g_malloc0 (length),
                                        length,
                                        g_free);
}











void
fpi_usb_transfer_fill_interrupt_full (FpiUsbTransfer *transfer,
                                      guint8          endpoint,
                                      guint8         *buffer,
                                      gsize           length,
                                      GDestroyNotify  free_func)
{
  g_assert (transfer->type == FP_TRANSFER_NONE);
  g_assert (buffer != NULL);

  transfer->type = FP_TRANSFER_INTERRUPT;
  transfer->endpoint = endpoint;

  transfer->buffer = buffer;
  transfer->length = length;
  transfer->free_buffer = free_func;
}

static void
transfer_finish_cb (GObject *source_object, GAsyncResult *res, gpointer user_data)
{
  GError *error = NULL;
  FpiUsbTransfer *transfer = user_data;
  FpiUsbTransferCallback callback;

  switch (transfer->type)
    {
    case FP_TRANSFER_BULK:
      transfer->actual_length =
        g_usb_device_bulk_transfer_finish (G_USB_DEVICE (source_object),
                                           res,
                                           &error);
      break;

    case FP_TRANSFER_CONTROL:
      transfer->actual_length =
        g_usb_device_control_transfer_finish (G_USB_DEVICE (source_object),
                                              res,
                                              &error);
      break;

    case FP_TRANSFER_INTERRUPT:
      transfer->actual_length =
        g_usb_device_interrupt_transfer_finish (G_USB_DEVICE (source_object),
                                                res,
                                                &error);
      break;

    case FP_TRANSFER_NONE:
    default:
      g_assert_not_reached ();
    }

  log_transfer (transfer, FALSE, error);


  if (error == NULL &&
      transfer->short_is_error &&
      transfer->actual_length > 0 &&
      transfer->actual_length != transfer->length)
    {
      error = g_error_new (G_USB_DEVICE_ERROR,
                           G_USB_DEVICE_ERROR_IO,
                           "Unexpected short error of %zd size (expected %zd)",
                           transfer->actual_length, transfer->length);
    }

  callback = transfer->callback;
  transfer->callback = NULL;
  callback (transfer, transfer->device, transfer->user_data, error);

  fpi_usb_transfer_unref (transfer);
}

static void
transfer_cancel_cb (FpDevice *device, gpointer user_data)
{
  FpiUsbTransfer *transfer = user_data;
  GError *error;
  FpiUsbTransferCallback callback;

  error = g_error_new_literal (G_IO_ERROR,
                               G_IO_ERROR_CANCELLED,
                               "Transfer was cancelled before being started");
  callback = transfer->callback;
  transfer->callback = NULL;
  transfer->actual_length = -1;
  callback (transfer, transfer->device, transfer->user_data, error);

  fpi_usb_transfer_unref (transfer);
}















void
fpi_usb_transfer_submit (FpiUsbTransfer        *transfer,
                         guint                  timeout_ms,
                         GCancellable          *cancellable,
                         FpiUsbTransferCallback callback,
                         gpointer               user_data)
{
  g_return_if_fail (transfer);
  g_return_if_fail (callback);


  g_return_if_fail (transfer->callback == NULL);

  transfer->callback = callback;
  transfer->user_data = user_data;

  log_transfer (transfer, TRUE, NULL);







  if (cancellable && g_cancellable_is_cancelled (cancellable))
    {
      fpi_device_add_timeout (transfer->device, 0,
                              transfer_cancel_cb, transfer, NULL);
      return;
    }

  switch (transfer->type)
    {
    case FP_TRANSFER_BULK:
      g_usb_device_bulk_transfer_async (fpi_device_get_usb_device (transfer->device),
                                        transfer->endpoint,
                                        transfer->buffer,
                                        transfer->length,
                                        timeout_ms,
                                        cancellable,
                                        transfer_finish_cb,
                                        transfer);
      break;

    case FP_TRANSFER_CONTROL:
      g_usb_device_control_transfer_async (fpi_device_get_usb_device (transfer->device),
                                           transfer->direction,
                                           transfer->request_type,
                                           transfer->recipient,
                                           transfer->request,
                                           transfer->value,
                                           transfer->idx,
                                           transfer->buffer,
                                           transfer->length,
                                           timeout_ms,
                                           cancellable,
                                           transfer_finish_cb,
                                           transfer);
      break;

    case FP_TRANSFER_INTERRUPT:
      g_usb_device_interrupt_transfer_async (fpi_device_get_usb_device (transfer->device),
                                             transfer->endpoint,
                                             transfer->buffer,
                                             transfer->length,
                                             timeout_ms,
                                             cancellable,
                                             transfer_finish_cb,
                                             transfer);
      break;

    case FP_TRANSFER_NONE:
    default:
      fpi_usb_transfer_unref (transfer);
      g_return_if_reached ();
    }
}
















gboolean
fpi_usb_transfer_submit_sync (FpiUsbTransfer *transfer,
                              guint           timeout_ms,
                              GError        **error)
{
  gboolean res;
  gsize actual_length;

  g_return_val_if_fail (transfer, FALSE);


  g_return_val_if_fail (transfer->callback == NULL, FALSE);

  log_transfer (transfer, TRUE, NULL);

  switch (transfer->type)
    {
    case FP_TRANSFER_BULK:
      res = g_usb_device_bulk_transfer (fpi_device_get_usb_device (transfer->device),
                                        transfer->endpoint,
                                        transfer->buffer,
                                        transfer->length,
                                        &actual_length,
                                        timeout_ms,
                                        NULL,
                                        error);
      break;

    case FP_TRANSFER_CONTROL:
      res = g_usb_device_control_transfer (fpi_device_get_usb_device (transfer->device),
                                           transfer->direction,
                                           transfer->request_type,
                                           transfer->recipient,
                                           transfer->request,
                                           transfer->value,
                                           transfer->idx,
                                           transfer->buffer,
                                           transfer->length,
                                           &actual_length,
                                           timeout_ms,
                                           NULL,
                                           error);
      break;

    case FP_TRANSFER_INTERRUPT:
      res = g_usb_device_interrupt_transfer (fpi_device_get_usb_device (transfer->device),
                                             transfer->endpoint,
                                             transfer->buffer,
                                             transfer->length,
                                             &actual_length,
                                             timeout_ms,
                                             NULL,
                                             error);
      break;

    case FP_TRANSFER_NONE:
    default:
      g_return_val_if_reached (FALSE);
    }

  log_transfer (transfer, FALSE, *error);

  if (!res)
    transfer->actual_length = -1;
  else
    transfer->actual_length = actual_length;

  return res;
}












void
fpi_usb_transfer_set_short_error (FpiUsbTransfer *transfer,
                                  gboolean        short_is_error)
{
  g_return_if_fail (transfer);

  transfer->short_is_error = short_is_error;
}
