


















#include "fpi-spi-transfer.h"
#include "fpi-log.h"
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <errno.h>


#define SPIDEV_BLOCK_SIZE_PARAM "/sys/module/spidev/parameters/bufsiz"
#define SPIDEV_BLOCK_SIZE_FALLBACK 4096
static gsize block_size = 0;




















G_DEFINE_BOXED_TYPE (FpiSpiTransfer, fpi_spi_transfer, fpi_spi_transfer_ref, fpi_spi_transfer_unref)

static void
log_transfer (FpiSpiTransfer *transfer, gboolean submit, GError *error)
{
  if (fpi_log_is_debug_transfer_enabled ())
    {
      if (submit)
        {
          g_debug ("Transfer %p submitted, write length %zd, read length %zd",
                   transfer,
                   transfer->length_wr,
                   transfer->length_rd);

          if (transfer->buffer_wr)
            fp_dbg_hex_dump_data (transfer->buffer_wr, transfer->length_wr);
        }
      else
        {
          g_autofree gchar *error_str = NULL;
          if (error)
            error_str = g_strdup_printf ("with error (%s)", error->message);
          else
            error_str = g_strdup ("successfully");

          g_debug ("Transfer %p completed %s, write length %zd, read length %zd",
                   transfer,
                   error_str,
                   transfer->length_wr,
                   transfer->length_rd);
          if (transfer->buffer_rd)
            fp_dbg_hex_dump_data (transfer->buffer_rd, transfer->length_rd);
        }
    }
}










FpiSpiTransfer *
fpi_spi_transfer_new (FpDevice * device, int spidev_fd)
{
  FpiSpiTransfer *self;

  g_assert (FP_IS_DEVICE (device));

  if (G_UNLIKELY (block_size == 0))
    {
      g_autoptr(GError) error = NULL;
      g_autofree char *contents = NULL;

      block_size = SPIDEV_BLOCK_SIZE_FALLBACK;

      if (g_file_get_contents (SPIDEV_BLOCK_SIZE_PARAM, &contents, NULL, &error))
        {
          block_size = MIN (g_ascii_strtoull (contents, NULL, 0), G_MAXUINT16);
          if (block_size == 0)
            {
              block_size = SPIDEV_BLOCK_SIZE_FALLBACK;
              g_warning ("spidev blocksize could not be decoded, using %" G_GSIZE_FORMAT, block_size);
            }
        }
      else
        {
          g_message ("Failed to read spidev block size, using %" G_GSIZE_FORMAT, block_size);
        }
    }

  self = g_slice_new0 (FpiSpiTransfer);
  self->ref_count = 1;


  self->length_wr = -1;
  self->length_rd = -1;

  self->device = device;
  self->spidev_fd = spidev_fd;

  return self;
}

static void
fpi_spi_transfer_free (FpiSpiTransfer *self)
{
  g_assert (self);
  g_assert_cmpint (self->ref_count, ==, 0);

  if (self->free_buffer_wr && self->buffer_wr)
    self->free_buffer_wr (self->buffer_wr);
  if (self->free_buffer_rd && self->buffer_rd)
    self->free_buffer_rd (self->buffer_rd);
  self->buffer_wr = NULL;
  self->buffer_rd = NULL;

  g_slice_free (FpiSpiTransfer, self);
}









FpiSpiTransfer *
fpi_spi_transfer_ref (FpiSpiTransfer *self)
{
  g_return_val_if_fail (self, NULL);
  g_return_val_if_fail (self->ref_count, NULL);

  g_atomic_int_inc (&self->ref_count);

  return self;
}








void
fpi_spi_transfer_unref (FpiSpiTransfer *self)
{
  g_return_if_fail (self);
  g_return_if_fail (self->ref_count);

  if (g_atomic_int_dec_and_test (&self->ref_count))
    fpi_spi_transfer_free (self);
}









void
fpi_spi_transfer_write (FpiSpiTransfer *transfer,
                        gsize           length)
{
  fpi_spi_transfer_write_full (transfer,
                               g_malloc0 (length),
                               length,
                               g_free);
}










void
fpi_spi_transfer_write_full (FpiSpiTransfer *transfer,
                             guint8         *buffer,
                             gsize           length,
                             GDestroyNotify  free_func)
{
  g_assert (buffer != NULL);
  g_return_if_fail (transfer);


  g_return_if_fail (transfer->buffer_wr == NULL);
  g_return_if_fail (transfer->buffer_rd == NULL);

  transfer->buffer_wr = buffer;
  transfer->length_wr = length;
  transfer->free_buffer_wr = free_func;
}









void
fpi_spi_transfer_read (FpiSpiTransfer *transfer,
                       gsize           length)
{
  fpi_spi_transfer_read_full (transfer,
                              g_malloc0 (length),
                              length,
                              g_free);
}










void
fpi_spi_transfer_read_full (FpiSpiTransfer *transfer,
                            guint8         *buffer,
                            gsize           length,
                            GDestroyNotify  free_func)
{
  g_assert (buffer != NULL);
  g_return_if_fail (transfer);
  g_return_if_fail (transfer->buffer_rd == NULL);

  transfer->buffer_rd = buffer;
  transfer->length_rd = length;
  transfer->free_buffer_rd = free_func;
}

static void
transfer_finish_cb (GObject *source_object, GAsyncResult *res, gpointer user_data)
{
  GTask *task = G_TASK (res);
  FpiSpiTransfer *transfer = g_task_get_task_data (task);
  GError *error = NULL;
  FpiSpiTransferCallback callback;

  g_task_propagate_boolean (task, &error);

  log_transfer (transfer, FALSE, error);

  callback = transfer->callback;
  transfer->callback = NULL;
  callback (transfer, transfer->device, transfer->user_data, error);
}

static int
transfer_chunk (FpiSpiTransfer *transfer, gsize full_length, gsize *transferred)
{
  struct spi_ioc_transfer xfer[2] = { 0 };
  gsize skip = *transferred;
  gsize len = 0;
  int transfers = 0;
  int status;

  if (transfer->buffer_wr)
    {
      if (skip < transfer->length_wr && len < block_size)
        {
          xfer[transfers].tx_buf = (gsize) transfer->buffer_wr + skip;
          xfer[transfers].len = MIN (block_size, transfer->length_wr - skip);

          len += xfer[transfers].len;
          skip += xfer[transfers].len;

          transfers += 1;
        }


      skip -= transfer->length_wr;
    }

  if (transfer->buffer_rd)
    {
      if (skip < transfer->length_rd && len < block_size)
        {
          xfer[transfers].rx_buf = (gsize) transfer->buffer_rd + skip;
          xfer[transfers].len = MIN (block_size, transfer->length_rd - skip);

          len += xfer[transfers].len;


          transfers += 1;
        }



    }

  g_assert (transfers > 0);






  if (full_length < *transferred + len)
    {
      static gboolean warned = FALSE;

      if (!warned)
        {
          g_message ("Split SPI transfer. In case of issues, try increasing the spidev buffer size.");
          warned = TRUE;
        }

      xfer[transfers - 1].cs_change = TRUE;
    }


  status = ioctl (transfer->spidev_fd, SPI_IOC_MESSAGE (transfers), xfer);

  if (status >= 0)
    *transferred += len;

  return status;
}

static void
transfer_thread_func (GTask        *task,
                      gpointer      source_object,
                      gpointer      task_data,
                      GCancellable *cancellable)
{
  FpiSpiTransfer *transfer = (FpiSpiTransfer *) task_data;
  gsize full_length;
  gsize transferred = 0;
  int status = 0;

  if (transfer->buffer_wr == NULL && transfer->buffer_rd == NULL)
    {
      g_task_return_new_error (task,
                               G_IO_ERROR,
                               G_IO_ERROR_INVALID_ARGUMENT,
                               "Transfer with neither write or read!");
      return;
    }

  full_length = 0;
  if (transfer->buffer_wr)
    full_length += transfer->length_wr;
  if (transfer->buffer_rd)
    full_length += transfer->length_rd;

  while (transferred < full_length && status >= 0)
    status = transfer_chunk (transfer, full_length, &transferred);

  if (status < 0)
    {
      g_task_return_new_error (task,
                               G_IO_ERROR,
                               g_io_error_from_errno (errno),
                               "Error invoking ioctl for SPI transfer (%d)",
                               errno);
    }
  else
    {
      g_task_return_boolean (task, TRUE);
    }
}

















void
fpi_spi_transfer_submit (FpiSpiTransfer        *transfer,
                         GCancellable          *cancellable,
                         FpiSpiTransferCallback callback,
                         gpointer               user_data)
{
  g_autoptr(GTask) task = NULL;

  g_return_if_fail (transfer);
  g_return_if_fail (callback);


  g_return_if_fail (transfer->callback == NULL);

  transfer->callback = callback;
  transfer->user_data = user_data;

  log_transfer (transfer, TRUE, NULL);

  task = g_task_new (transfer->device,
                     cancellable,
                     transfer_finish_cb,
                     NULL);
  g_task_set_task_data (task,
                        g_steal_pointer (&transfer),
                        (GDestroyNotify) fpi_spi_transfer_unref);

  g_task_run_in_thread (task, transfer_thread_func);
}














gboolean
fpi_spi_transfer_submit_sync (FpiSpiTransfer *transfer,
                              GError        **error)
{
  g_autoptr(GTask) task = NULL;
  GError *err = NULL;
  gboolean res;

  g_return_val_if_fail (transfer, FALSE);


  g_return_val_if_fail (transfer->callback == NULL, FALSE);

  log_transfer (transfer, TRUE, NULL);

  task = g_task_new (transfer->device,
                     NULL,
                     NULL,
                     NULL);
  g_task_set_task_data (task,
                        fpi_spi_transfer_ref (transfer),
                        (GDestroyNotify) fpi_spi_transfer_unref);

  g_task_run_in_thread_sync (task, transfer_thread_func);

  res = g_task_propagate_boolean (task, &err);

  log_transfer (transfer, FALSE, err);

  g_propagate_error (error, err);

  return res;
}
