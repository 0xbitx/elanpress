



















#pragma once















#ifdef FP_COMPONENT
#undef G_LOG_DOMAIN
#ifndef __GTK_DOC_IGNORE__
#define G_LOG_DOMAIN "libfprint-"FP_COMPONENT
#endif
#endif

#include <glib.h>







#define fp_dbg g_debug






#define fp_info g_debug






#define fp_warn g_warning








#define fp_err g_critical







#define BUG_ON(condition) \
  G_STMT_START          \
  if (condition) \
    {                        \
      char *s;                        \
      s = g_strconcat ("BUG: (", #condition, ")", NULL); \
      fp_err ("%s: %s() %s:%d", s, G_STRFUNC, __FILE__, __LINE__); \
      g_free (s);                     \
    } \
  G_STMT_END






#define BUG() BUG_ON (1)

void (fpi_dbg_hex_dump_data) (const gchar  *log_domain,
                              const guint8 *buf,
                              gsize len);








#define fp_dbg_hex_dump_data(buf, len) \
  (fpi_dbg_hex_dump_data) (G_LOG_DOMAIN, (buf), (len))

void (fpi_dbg_hex_dump_bytes) (const gchar *log_domain,
                               GBytes      *bytes);







#define fp_dbg_hex_dump_bytes(bytes) \
  (fpi_dbg_hex_dump_bytes) \
  (G_LOG_DOMAIN, (bytes))

gboolean fpi_log_is_debug_transfer_enabled (void);
