

















#pragma once

#include <glib.h>


#define ELANPRESS_PRINT_VERSION 2

typedef struct
{
  double mean;
  double contrast;
  double coverage;
} ElanpressQuality;






#define ELANPRESS_MIN_MEAN 150.0
#define ELANPRESS_MIN_CONTRAST 40.0
#define ELANPRESS_MIN_COVERAGE 0.35


#define ELANPRESS_MAX_FRAMES 14

#define ELANPRESS_MAX_ENROLL_STAGES 40






typedef struct
{
  double threshold;
  int    enroll_stages;
  int    images_per_touch;
  double dup_similarity;

  int    score_mode;
} ElanpressDeviceConfig;


typedef struct
{
  double min_mean;
  double min_contrast;
  double min_coverage;
} ElanpressGates;

typedef struct
{
  double rot_range;
  double rot_step;
  double min_overlap;
  double threshold;
  int    norm_win;
  int    candidates;
  int    score_mode;

  int    sidelobe_r;
  double block_weight;
  int    rot_prefilter;

  int    coarse_peaks;



  double reg_thresh;
  int    max_side;
} ElanpressMatchParams;

typedef struct
{
  double score;
  double peak;
  double sidelobe;
  double block_min;
  double block_mean;
  int    dx, dy;
  double rot;
  int    overlap;
} ElanpressMatchResult;





#define ELANPRESS_MAX_ROT_RANGE 90.0
#define ELANPRESS_MIN_ROT_STEP 1.0



#define ELANPRESS_MAX_CANDIDATES 64

typedef struct _ElanpressProbe ElanpressProbe;

void      elanpress_match_params_default (ElanpressMatchParams *p);
void      elanpress_match_params_from_env (ElanpressMatchParams *p);


void      elanpress_device_config_from_env (ElanpressDeviceConfig *cfg);
void      elanpress_gates_from_env (ElanpressGates *g);



double    elanpress_env_double (const char *name,
                                double      def);


void      elanpress_rotate_frame (const guint8 *raw,
                                  guint16      *out,
                                  int           w,
                                  int           h);


guint8 *  elanpress_process_frame (const guint16    *frame,
                                   const guint16    *bg,
                                   int               w,
                                   int               h,
                                   int               norm_win,
                                   ElanpressQuality *q);


void      elanpress_frame_stats (const guint16 *frame,
                                 int            w,
                                 int            h,
                                 double        *mean,
                                 double        *stddev);

gboolean  elanpress_quality_passes (const ElanpressQuality *q,
                                    const ElanpressGates   *g);



double    elanpress_contrast_bar (const ElanpressQuality *q,
                                  guint                   n,
                                  const ElanpressGates   *g);



void      elanpress_frames_pass (const ElanpressQuality *q,
                                 guint                   n,
                                 const ElanpressGates   *g,
                                 gboolean               *pass);


double    elanpress_similarity (const guint8 *a,
                                const guint8 *b,
                                int           w,
                                int           h);

ElanpressProbe *elanpress_probe_new (const guint8               *img,
                                     int                         w,
                                     int                         h,
                                     const ElanpressMatchParams *p);
void      elanpress_probe_free (ElanpressProbe *probe);


int       elanpress_probe_n_rotations (const ElanpressProbe *probe);


double    elanpress_probe_match (const ElanpressProbe *probe,
                                 const guint8         *tmpl,
                                 ElanpressMatchResult *res);



double    elanpress_probe_match_canvas (const ElanpressProbe *probe,
                                        const guint8         *px,
                                        const guint8         *mask,
                                        int                   tw,
                                        int                   th,
                                        ElanpressMatchResult *res);


typedef struct
{
  int     w, h;
  guint8 *px;
  guint8 *mask;
  int     n_images;
} ElanpressCanvas;

ElanpressCanvas *elanpress_canvas_new_from_image (const guint8 *img,
                                                  int           w,
                                                  int           h);
void            elanpress_canvas_free (ElanpressCanvas *c);




GPtrArray *     elanpress_mosaic_build (GPtrArray                  *images,
                                        int                         w,
                                        int                         h,
                                        const ElanpressMatchParams *p,
                                        double                      reg_thresh,
                                        int                         max_side);


double    elanpress_match (const guint8               *probe,
                           const guint8               *tmpl,
                           int                         w,
                           int                         h,
                           const ElanpressMatchParams *p,
                           ElanpressMatchResult       *res);


gboolean  elanpress_pgm_write8 (const char   *path,
                                const guint8 *px,
                                int           w,
                                int           h);
gboolean  elanpress_pgm_write16 (const char    *path,
                                 const guint16 *px,
                                 int            w,
                                 int            h);
guint8 *  elanpress_pgm_read8 (const char *path,
                               int        *w,
                               int        *h);
guint16 * elanpress_pgm_read16 (const char *path,
                                int        *w,
                                int        *h);
