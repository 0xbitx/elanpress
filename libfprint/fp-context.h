


















#pragma once

#include "fp-device.h"

G_BEGIN_DECLS

#define FP_TYPE_CONTEXT (fp_context_get_type ())
G_DECLARE_DERIVABLE_TYPE (FpContext, fp_context, FP, CONTEXT, GObject)








struct _FpContextClass
{
  GObjectClass parent_class;

  void         (*device_added)            (FpContext *context,
                                           FpDevice  *device);
  void         (*device_removed)          (FpContext *context,
                                           FpDevice  *device);
};

FpContext *fp_context_new (void);

void fp_context_enumerate (FpContext *context);

GPtrArray *fp_context_get_devices (FpContext *context);

G_END_DECLS
