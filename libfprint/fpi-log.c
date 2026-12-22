




















#include "fpi-log.h"








gboolean
fpi_log_is_debug_transfer_enabled (void)
{
  static gsize debug_transfer_enabled = 0;

  if (g_once_init_enter (&debug_transfer_enabled))
    {
      gsize enabled = g_getenv ("FP_DEBUG_TRANSFER") != NULL ? TRUE : G_MAXSIZE;
      g_once_init_leave (&debug_transfer_enabled, enabled);
    }

  return debug_transfer_enabled == TRUE;
}








void
  (fpi_dbg_hex_dump_data) (const gchar  *log_domain,
                           const guint8 *buf,
                           gsize len)
{
  g_autoptr(GString) line = NULL;

  if (g_log_writer_default_would_drop (G_LOG_LEVEL_DEBUG, log_domain))
    return;

  if (G_UNLIKELY (len == 0 || !buf))
    return;

  line = g_string_new ("");

  for (gint i = 0; i < len; i++)
    g_string_append_printf (line, "%02x", buf[i]);

  if (line->len)
    g_log (log_domain, G_LOG_LEVEL_DEBUG, "%s", line->str);
}







void
  (fpi_dbg_hex_dump_bytes) (const gchar *log_domain,
                            GBytes      *bytes)
{
  gsize length = 0;
  const guint8 *data = g_bytes_get_data (bytes, &length);

  (fpi_dbg_hex_dump_data) (log_domain, data, length);
}
