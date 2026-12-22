




















#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#define FPI_BYTE_READER_DISABLE_INLINES
#include "fpi-byte-reader.h"

#include <string.h>



























FpiByteReader *
fpi_byte_reader_new (const guint8 * data, guint size)
{
  FpiByteReader *ret = g_slice_new0 (FpiByteReader);

  ret->data = data;
  ret->size = size;

  return ret;
}












FpiByteReader *
fpi_byte_reader_new_bytes (GBytes * bytes)
{
  const guint8 *data;
  gsize size = 0;

  g_return_val_if_fail (bytes != NULL, NULL);

  data = g_bytes_get_data (bytes, &size);
  g_return_val_if_fail (size <= G_MAXUINT, NULL);

  return fpi_byte_reader_new (data, (guint) size);
}








void
fpi_byte_reader_free (FpiByteReader * reader)
{
  g_return_if_fail (reader != NULL);

  g_slice_free (FpiByteReader, reader);
}











void
fpi_byte_reader_init (FpiByteReader * reader, const guint8 * data, guint size)
{
  g_return_if_fail (reader != NULL);

  reader->data = data;
  reader->size = size;
  reader->byte = 0;
}










FpiByteReader *
fpi_byte_reader_init_bytes (FpiByteReader * reader, GBytes * bytes)
{
  g_return_val_if_fail (reader != NULL, NULL);
  g_return_val_if_fail (bytes != NULL, NULL);

  gsize size = 0;
  const guint8 *data = g_bytes_get_data (bytes, &size);

  g_return_val_if_fail (size <= G_MAXUINT, NULL);
  fpi_byte_reader_init (reader, data, (guint) size);

  return reader;
}



















gboolean
fpi_byte_reader_peek_sub_reader (FpiByteReader * reader,
    FpiByteReader * sub_reader, guint size)
{
  return fpi_byte_reader_peek_sub_reader_inline (reader, sub_reader, size);
}



















gboolean
fpi_byte_reader_get_sub_reader (FpiByteReader * reader,
    FpiByteReader * sub_reader, guint size)
{
  return fpi_byte_reader_get_sub_reader_inline (reader, sub_reader, size);
}











gboolean
fpi_byte_reader_set_pos (FpiByteReader * reader, guint pos)
{
  g_return_val_if_fail (reader != NULL, FALSE);

  if (pos > reader->size)
    return FALSE;

  reader->byte = pos;

  return TRUE;
}









guint
fpi_byte_reader_get_pos (const FpiByteReader * reader)
{
  return fpi_byte_reader_get_pos_inline (reader);
}









guint
fpi_byte_reader_get_remaining (const FpiByteReader * reader)
{
  return fpi_byte_reader_get_remaining_inline (reader);
}









guint
fpi_byte_reader_get_size (const FpiByteReader * reader)
{
  return fpi_byte_reader_get_size_inline (reader);
}

#define fpi_byte_reader_get_remaining fpi_byte_reader_get_remaining_inline
#define fpi_byte_reader_get_size fpi_byte_reader_get_size_inline










gboolean
fpi_byte_reader_skip (FpiByteReader * reader, guint nbytes)
{
  return fpi_byte_reader_skip_inline (reader, nbytes);
}










































































































































































































































































































































































































#define FPI_BYTE_READER_PEEK_GET(bits,type,name) \
gboolean \
fpi_byte_reader_get_##name (FpiByteReader * reader, type * val) \
{ \
  return fpi_byte_reader_get_##name##_inline (reader, val); \
} \
\
gboolean \
fpi_byte_reader_peek_##name (const FpiByteReader * reader, type * val) \
{ \
  return fpi_byte_reader_peek_##name##_inline (reader, val); \
}



FPI_BYTE_READER_PEEK_GET(8,guint8,uint8)
FPI_BYTE_READER_PEEK_GET(8,gint8,int8)

FPI_BYTE_READER_PEEK_GET(16,guint16,uint16_le)
FPI_BYTE_READER_PEEK_GET(16,guint16,uint16_be)
FPI_BYTE_READER_PEEK_GET(16,gint16,int16_le)
FPI_BYTE_READER_PEEK_GET(16,gint16,int16_be)

FPI_BYTE_READER_PEEK_GET(24,guint32,uint24_le)
FPI_BYTE_READER_PEEK_GET(24,guint32,uint24_be)
FPI_BYTE_READER_PEEK_GET(24,gint32,int24_le)
FPI_BYTE_READER_PEEK_GET(24,gint32,int24_be)

FPI_BYTE_READER_PEEK_GET(32,guint32,uint32_le)
FPI_BYTE_READER_PEEK_GET(32,guint32,uint32_be)
FPI_BYTE_READER_PEEK_GET(32,gint32,int32_le)
FPI_BYTE_READER_PEEK_GET(32,gint32,int32_be)

FPI_BYTE_READER_PEEK_GET(64,guint64,uint64_le)
FPI_BYTE_READER_PEEK_GET(64,guint64,uint64_be)
FPI_BYTE_READER_PEEK_GET(64,gint64,int64_le)
FPI_BYTE_READER_PEEK_GET(64,gint64,int64_be)

























































































FPI_BYTE_READER_PEEK_GET(32,gfloat,float32_le)
FPI_BYTE_READER_PEEK_GET(32,gfloat,float32_be)
FPI_BYTE_READER_PEEK_GET(64,gdouble,float64_le)
FPI_BYTE_READER_PEEK_GET(64,gdouble,float64_be)
















gboolean
fpi_byte_reader_get_data (FpiByteReader * reader, guint size,
    const guint8 ** val)
{
  return fpi_byte_reader_get_data_inline (reader, size, val);
}














gboolean
fpi_byte_reader_peek_data (const FpiByteReader * reader, guint size,
    const guint8 ** val)
{
  return fpi_byte_reader_peek_data_inline (reader, size, val);
}












gboolean
(fpi_byte_reader_get_data_static) (FpiByteReader * reader, guint size,
    const guint8 * val)
{
  return (fpi_byte_reader_get_data_inline_static) (reader, size, val);
}











gboolean
(fpi_byte_reader_peek_data_static) (const FpiByteReader * reader, guint size,
    guint8 * val)
{
  return (fpi_byte_reader_peek_data_inline_static) (reader, size, val);
}
















gboolean
fpi_byte_reader_dup_data (FpiByteReader * reader, guint size, guint8 ** val)
{
  return fpi_byte_reader_dup_data_inline (reader, size, val);
}


static inline gint
_scan_for_start_code (const guint8 * data, guint size)
{
  guint8 *pdata = (guint8 *) data;
  guint8 *pend = (guint8 *) (data + size - 4);

  while (pdata <= pend) {
    if (pdata[2] > 1) {
      pdata += 3;
    } else if (pdata[1]) {
      pdata += 2;
    } else if (pdata[0] || pdata[2] != 1) {
      pdata++;
    } else {
      return (pdata - data);
    }
  }


  return -1;
}

static inline guint
_masked_scan_uint32_peek (const FpiByteReader * reader,
    guint32 mask, guint32 pattern, guint offset, guint size, guint32 * value)
{
  const guint8 *data;
  guint32 state;
  guint i;

  g_return_val_if_fail (size > 0, -1);
  g_return_val_if_fail ((guint64) offset + size <= reader->size - reader->byte,
      -1);


  if (G_UNLIKELY (size < 4))
    return -1;

  data = reader->data + reader->byte + offset;


  if ((pattern == 0x00000100) && (mask == 0xffffff00)) {
    gint ret = _scan_for_start_code (data, size);

    if (ret == -1)
      return ret;

    if (value != NULL)
      *value = (1 << 8) | data[ret + 3];

    return ret + offset;
  }


  state = ~pattern;


  for (i = 0; i < size; i++) {

    state = ((state << 8) | data[i]);
    if (G_UNLIKELY ((state & mask) == pattern)) {


      if (G_LIKELY (i >= 3)) {
        if (value)
          *value = state;
        return offset + i - 3;
      }
    }
  }


  return -1;
}












































guint
fpi_byte_reader_masked_scan_uint32 (const FpiByteReader * reader, guint32 mask,
    guint32 pattern, guint offset, guint size)
{
  return _masked_scan_uint32_peek (reader, mask, pattern, offset, size, NULL);
}


























guint
fpi_byte_reader_masked_scan_uint32_peek (const FpiByteReader * reader,
    guint32 mask, guint32 pattern, guint offset, guint size, guint32 * value)
{
  return _masked_scan_uint32_peek (reader, mask, pattern, offset, size, value);
}

#define FPI_BYTE_READER_SCAN_STRING(bits) \
static guint \
fpi_byte_reader_scan_string_utf##bits (const FpiByteReader * reader) \
{ \
  guint len, off, max_len; \
  \
  max_len = (reader->size - reader->byte) / sizeof (guint##bits); \
  \
    \
  if (max_len < 1) \
    return 0; \
  \
  len = 0; \
  off = reader->byte; \
    \
  while (FP_READ_UINT##bits##_LE (&reader->data[off]) != 0) { \
    ++len; \
    off += sizeof (guint##bits); \
      \
    if (len == max_len) \
      return 0; \
  } \
    \
  return (len + 1) * sizeof (guint##bits); \
}

#define FP_READ_UINT8_LE FP_READ_UINT8
FPI_BYTE_READER_SCAN_STRING (8);
#undef FP_READ_UINT8_LE
FPI_BYTE_READER_SCAN_STRING (16);
FPI_BYTE_READER_SCAN_STRING (32);

#define FPI_BYTE_READER_SKIP_STRING(bits) \
gboolean \
fpi_byte_reader_skip_string_utf##bits (FpiByteReader * reader) \
{ \
  guint size;   \
  \
  g_return_val_if_fail (reader != NULL, FALSE); \
  \
  size = fpi_byte_reader_scan_string_utf##bits (reader); \
  reader->byte += size; \
  return (size > 0); \
}



























FPI_BYTE_READER_SKIP_STRING (8);














FPI_BYTE_READER_SKIP_STRING (16);














FPI_BYTE_READER_SKIP_STRING (32);



































gboolean
fpi_byte_reader_peek_string_utf8 (const FpiByteReader * reader,
    const gchar ** str)
{
  g_return_val_if_fail (reader != NULL, FALSE);
  g_return_val_if_fail (str != NULL, FALSE);

  if (fpi_byte_reader_scan_string_utf8 (reader) > 0) {
    *str = (const gchar *) (reader->data + reader->byte);
  } else {
    *str = NULL;
  }
  return (*str != NULL);
}



















gboolean
fpi_byte_reader_get_string_utf8 (FpiByteReader * reader, const gchar ** str)
{
  guint size;

  g_return_val_if_fail (reader != NULL, FALSE);
  g_return_val_if_fail (str != NULL, FALSE);

  size = fpi_byte_reader_scan_string_utf8 (reader);
  if (size == 0) {
    *str = NULL;
    return FALSE;
  }

  *str = (const gchar *) (reader->data + reader->byte);
  reader->byte += size;
  return TRUE;
}

#define FPI_BYTE_READER_DUP_STRING(bits,type) \
gboolean \
fpi_byte_reader_dup_string_utf##bits (FpiByteReader * reader, type ** str) \
{ \
  guint size;   \
  \
  g_return_val_if_fail (reader != NULL, FALSE); \
  g_return_val_if_fail (str != NULL, FALSE); \
  \
  size = fpi_byte_reader_scan_string_utf##bits (reader); \
  if (size == 0) { \
    *str = NULL; \
    return FALSE; \
  } \
  *str = g_memdup2 (reader->data + reader->byte, size); \
  reader->byte += size; \
  return TRUE; \
}



















FPI_BYTE_READER_DUP_STRING (8, gchar);

























FPI_BYTE_READER_DUP_STRING (16, guint16);

























FPI_BYTE_READER_DUP_STRING (32, guint32);
