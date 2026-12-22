



















#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#define FPI_BYTE_WRITER_DISABLE_INLINES
#include "fpi-byte-writer.h"
























FpiByteWriter *
fpi_byte_writer_new (void)
{
  FpiByteWriter *ret = g_slice_new0 (FpiByteWriter);

  ret->owned = TRUE;
  return ret;
}













FpiByteWriter *
fpi_byte_writer_new_with_size (guint size, gboolean fixed)
{
  FpiByteWriter *ret = fpi_byte_writer_new ();

  ret->alloc_size = size;
  ret->parent.data = g_malloc0 (ret->alloc_size);
  ret->parent.size = size;
  ret->fixed = fixed;
  ret->owned = TRUE;

  return ret;
}















FpiByteWriter *
fpi_byte_writer_new_with_data (guint8 * data, guint size, gboolean initialized)
{
  FpiByteWriter *ret = fpi_byte_writer_new ();

  ret->parent.data = data;
  ret->parent.size = (initialized) ? size : 0;
  ret->alloc_size = size;
  ret->fixed = TRUE;
  ret->owned = FALSE;

  return ret;
}







void
fpi_byte_writer_init (FpiByteWriter * writer)
{
  g_return_if_fail (writer != NULL);

  memset (writer, 0, sizeof (FpiByteWriter));

  writer->owned = TRUE;
}









void
fpi_byte_writer_init_with_size (FpiByteWriter * writer, guint size,
    gboolean fixed)
{
  g_return_if_fail (writer != NULL);

  fpi_byte_writer_init (writer);

  writer->parent.data = g_malloc0 (size);
  writer->parent.size = size;
  writer->alloc_size = size;
  writer->fixed = fixed;
  writer->owned = TRUE;
}












void
fpi_byte_writer_init_with_data (FpiByteWriter * writer, guint8 * data,
    guint size, gboolean initialized)
{
  g_return_if_fail (writer != NULL);

  fpi_byte_writer_init (writer);

  writer->parent.data = data;
  writer->parent.size = (initialized) ? size : 0;
  writer->alloc_size = size;
  writer->fixed = TRUE;
  writer->owned = FALSE;
}








void
fpi_byte_writer_reset (FpiByteWriter * writer)
{
  g_return_if_fail (writer != NULL);

  if (writer->owned)
    g_free ((guint8 *) writer->parent.data);
  memset (writer, 0, sizeof (FpiByteWriter));
}












guint8 *
fpi_byte_writer_reset_and_get_data (FpiByteWriter * writer)
{
  guint8 *data;

  g_return_val_if_fail (writer != NULL, NULL);

  data = (guint8 *) g_steal_pointer (&writer->parent.data);
  if (!writer->owned)
    data = g_memdup2 (data, writer->parent.size);
  fpi_byte_writer_reset (writer);

  return data;
}









GBytes *
fpi_byte_writer_reset_and_get_bytes (FpiByteWriter * writer)
{
  GBytes *bytes;

  g_return_val_if_fail (writer != NULL, NULL);

  if (!writer->owned)
    {
      bytes = g_bytes_new (g_steal_pointer (&writer->parent.data),
                           writer->parent.size);
    }
  else
    {
      bytes = g_bytes_new_take ((gpointer) g_steal_pointer (&writer->parent.data),
                                writer->parent.size);
    }

  fpi_byte_writer_reset (writer);
  return g_steal_pointer (&bytes);
}







void
fpi_byte_writer_free (FpiByteWriter * writer)
{
  g_return_if_fail (writer != NULL);

  fpi_byte_writer_reset (writer);
  g_slice_free (FpiByteWriter, writer);
}












guint8 *
fpi_byte_writer_free_and_get_data (FpiByteWriter * writer)
{
  guint8 *data;

  g_return_val_if_fail (writer != NULL, NULL);

  data = fpi_byte_writer_reset_and_get_data (writer);
  g_slice_free (FpiByteWriter, writer);

  return data;
}










guint
fpi_byte_writer_get_remaining (const FpiByteWriter * writer)
{
  g_return_val_if_fail (writer != NULL, -1);

  if (!writer->fixed)
    return -1;
  else
    return writer->alloc_size - writer->parent.byte;
}











gboolean
fpi_byte_writer_ensure_free_space (FpiByteWriter * writer, guint size)
{
  return fpi_byte_writer_ensure_free_space_inline (writer, size);
}


#define CREATE_WRITE_FUNC(bits,type,name,write_func) \
gboolean \
fpi_byte_writer_put_##name (FpiByteWriter *writer, type val) \
{ \
  return fpi_byte_writer_put_##name##_inline (writer, val); \
}

CREATE_WRITE_FUNC (8, guint8, uint8, GST_WRITE_UINT8);
CREATE_WRITE_FUNC (8, gint8, int8, GST_WRITE_UINT8);
CREATE_WRITE_FUNC (16, guint16, uint16_le, GST_WRITE_UINT16_LE);
CREATE_WRITE_FUNC (16, guint16, uint16_be, GST_WRITE_UINT16_BE);
CREATE_WRITE_FUNC (16, gint16, int16_le, GST_WRITE_UINT16_LE);
CREATE_WRITE_FUNC (16, gint16, int16_be, GST_WRITE_UINT16_BE);
CREATE_WRITE_FUNC (24, guint32, uint24_le, GST_WRITE_UINT24_LE);
CREATE_WRITE_FUNC (24, guint32, uint24_be, GST_WRITE_UINT24_BE);
CREATE_WRITE_FUNC (24, gint32, int24_le, GST_WRITE_UINT24_LE);
CREATE_WRITE_FUNC (24, gint32, int24_be, GST_WRITE_UINT24_BE);
CREATE_WRITE_FUNC (32, guint32, uint32_le, GST_WRITE_UINT32_LE);
CREATE_WRITE_FUNC (32, guint32, uint32_be, GST_WRITE_UINT32_BE);
CREATE_WRITE_FUNC (32, gint32, int32_le, GST_WRITE_UINT32_LE);
CREATE_WRITE_FUNC (32, gint32, int32_be, GST_WRITE_UINT32_BE);
CREATE_WRITE_FUNC (64, guint64, uint64_le, GST_WRITE_UINT64_LE);
CREATE_WRITE_FUNC (64, guint64, uint64_be, GST_WRITE_UINT64_BE);
CREATE_WRITE_FUNC (64, gint64, int64_le, GST_WRITE_UINT64_LE);
CREATE_WRITE_FUNC (64, gint64, int64_be, GST_WRITE_UINT64_BE);

CREATE_WRITE_FUNC (32, gfloat, float32_be, GST_WRITE_FLOAT_BE);
CREATE_WRITE_FUNC (32, gfloat, float32_le, GST_WRITE_FLOAT_LE);
CREATE_WRITE_FUNC (64, gdouble, float64_be, GST_WRITE_DOUBLE_BE);
CREATE_WRITE_FUNC (64, gdouble, float64_le, GST_WRITE_DOUBLE_LE);

gboolean
fpi_byte_writer_put_data (FpiByteWriter * writer, const guint8 * data,
    guint size)
{
  return fpi_byte_writer_put_data_inline (writer, data, size);
}

gboolean
fpi_byte_writer_fill (FpiByteWriter * writer, guint8 value, guint size)
{
  return fpi_byte_writer_fill_inline (writer, value, size);
}

#define CREATE_WRITE_STRING_FUNC(bits,type) \
gboolean \
fpi_byte_writer_put_string_utf##bits (FpiByteWriter *writer, const type * data) \
{ \
  guint size = 0; \
  \
  g_return_val_if_fail (writer != NULL, FALSE); \
  \
    \
  while (data[size] != 0) { \
      \
    if (G_UNLIKELY (size == G_MAXUINT)) \
      return FALSE; \
    ++size; \
  } \
  ++size; \
  \
  if (G_UNLIKELY (!fpi_byte_writer_ensure_free_space_inline(writer, size * (bits / 8)))) \
    return FALSE; \
  \
  fpi_byte_writer_put_data_inline (writer, (const guint8 *) data, size * (bits / 8)); \
  \
  return TRUE; \
}

CREATE_WRITE_STRING_FUNC (8, gchar);
CREATE_WRITE_STRING_FUNC (16, guint16);
CREATE_WRITE_STRING_FUNC (32, guint32);































































































































































































































































