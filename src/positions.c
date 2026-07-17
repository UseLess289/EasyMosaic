#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "positions.h"

// get fov for a 1d problem
float get_fov1d(float sensor_dim, float focal) {
  return 2 * atan(sensor_dim / (2 * focal)) * (180 / 3.14159265358);
}

// get fov for a 2d problem
struct pairs2d *get_fov2d(struct pairs2d *dim, float focal) {
  assert(dim != NULL);

  struct pairs2d *fov2d = malloc(sizeof(struct pairs2d));
  fov2d->w = get_fov1d((dim->w), focal);
  fov2d->h = get_fov1d(dim->h, focal);

  return fov2d;
}

// this simplifies a lot : taking photos with a fixed coverage pourcecntage
// is similar than taking photos side by side with a smaller fov
struct pairs2d *get_effective_fov(struct pairs2d *fov2d, float coverage) {
  assert(fov2d != NULL);
  struct pairs2d *eff_fov = malloc(sizeof(struct pairs2d));
  if (coverage < 0.0f || coverage >= 1.0f) {
    fprintf(stderr, "Error: coverage must be in [0, 1[.\n");
    exit(EXIT_FAILURE);
  }
  eff_fov->w = fov2d->w * (1.0f - coverage);
  eff_fov->h = fov2d->h * (1.0f - coverage);

  return eff_fov;
}

int estimate_nb_photos1d(int photos_per_frame, float effective_fov,
                         float wanted_fov) {
  if (effective_fov <= 0.0f) {
    fprintf(stderr, "Error: effective_fov must be > 0.\n");
    exit(EXIT_FAILURE);
  } else if (wanted_fov <= effective_fov)
    return 1;
  return (int)floorf(wanted_fov / effective_fov) * photos_per_frame;
}

struct pairs2d *estimate_nb_photos2d(struct system *sys) {
  assert(&sys->effective_fov2d != NULL && &sys->wanted_fov2d != NULL);

  struct pairs2d *res = malloc(sizeof(struct pairs2d));

  res->h = estimate_nb_photos1d(sys->photos_per_frame, sys->effective_fov2d.h,
                                sys->wanted_fov2d.h);
  res->w = estimate_nb_photos1d(sys->photos_per_frame, sys->effective_fov2d.w,
                                sys->wanted_fov2d.w);
  return res;
}

// As a first step, we choose to make half of the photos "offset" (covering
// the mosaic at increasing angles) and half "centered" (angle 0).
// res must point to an array of length n (angles in degrees, float).
// n           : total number of photos to take (length of res)
// wanted_fov  : total field of view to cover
// angle 0 is defined as the direction where the camera is centered on the
// object.
void compute_positions(float *res, int n, float wanted_fov,
                       int photos_per_frame, float effective_fov) {
  float start = -wanted_fov / 2.0f;
  int nb_frames = (photos_per_frame > 0) ? n / photos_per_frame : 0;

  int idx = 0;
  for (int frame = 0; frame < nb_frames; frame++) {
    float angle = start + effective_fov * frame;
    for (int j = 0; j < photos_per_frame; j++) {
      res[idx++] = angle;
    }
  }

  for (; idx < n; idx++) {
    res[idx] = start + effective_fov * nb_frames;
  }
}

// This function computes all the positions in 2d from 1d positions results.
// returns a list of points (pairs2d)
struct pairs2d *compute_grid(float *positions_w, float *positions_h,
                             struct system *sys) {
  struct pairs2d *nb_photos_estim = estimate_nb_photos2d(sys);
  struct pairs2d *res =
      malloc(sizeof(struct pairs2d) * nb_photos_estim->h * nb_photos_estim->w);
  for (int i = 0; i < nb_photos_estim->h; i++) {
    for (int j = 0; j < nb_photos_estim->w; j++) {
      res[i * (int)nb_photos_estim->w + j] =
          (struct pairs2d){.h = positions_h[i], .w = positions_w[j]};
    }
  }
  assert(res != NULL);
  return res;
}

// Formats a decimal-degree value as "D° M′ S″"
void format_dms(float degrees, char *buf, size_t bufsize) {
  char sign = (degrees < 0.0f) ? '-' : '+';
  float a = fabsf(degrees);
  int d = (int)a;
  float m_full = (a - d) * 60.0f;
  int m = (int)m_full;
  float s = (m_full - m) * 60.0f;
  snprintf(buf, bufsize, "%c%d\xC2\xB0 %d\xE2\x80\xB2 %.1f\xE2\x80\xB3", sign,
           d, m, s);
}

struct pairs2d* main_foo(struct system sys) {

    /*
  printf("Enter the wanted horizontal field of view (degrees):\n");
  if (scanf("%f", &sys.wanted_fov2d.w) != 1) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }

  printf("Enter the wanted vertical field of view (degrees):\n");
  if (scanf("%f", &sys.wanted_fov2d.h) != 1) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }

  printf("Enter the coverage/overlap as a fraction (between 0 and 1):\n");
  if (scanf("%f", &sys.coverage) != 1) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }

  printf("Enter the width of the sensor (in mm):\n");
  if (scanf("%f", &sys.sensor_dim.w) != 1) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }

  printf("Enter the height of the sensor (in mm):\n");
  if (scanf("%f", &sys.sensor_dim.h) != 1) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }

  printf("Enter the focal length (in mm):\n");
  if (scanf("%f", &sys.focal) != 1) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }

  printf("Enter the number of photos to take for each frame:\n");
  if (scanf("%d", &sys.photos_per_frame) != 1 || sys.photos_per_frame <= 0) {
    fprintf(stderr, "Invalid input.\n");
    return EXIT_FAILURE;
  }
*/
  struct pairs2d *fov2d = get_fov2d(&sys.sensor_dim, sys.focal);
  sys.fov2d = *fov2d;
  free(fov2d);

  struct pairs2d *effective_fov2d = get_effective_fov(&sys.fov2d, sys.coverage);
  sys.effective_fov2d = *effective_fov2d;
  free(effective_fov2d);

  char dms_w[32], dms_h[32];
  format_dms(sys.fov2d.w, dms_w, sizeof(dms_w));
  format_dms(sys.fov2d.h, dms_h, sizeof(dms_h));
  printf("Your horizontal FOV is: %s\n", dms_w);
  printf("Your vertical FOV is: %s\n", dms_h);

  struct pairs2d *nb_photos2d = estimate_nb_photos2d(&sys);
  int nb_w = (int)nb_photos2d->w;
  int nb_h = (int)nb_photos2d->h;
  free(nb_photos2d);

  if (nb_w <= 0 || nb_h <= 0) {
    fprintf(stderr, "Computed zero or negative photos; check your inputs.\n");
    return NULL;
  }

  float *positions_w = malloc(sizeof(*positions_w) * (size_t)nb_w);
  float *positions_h = malloc(sizeof(*positions_h) * (size_t)nb_h);
  if (!positions_w || !positions_h) {
    fprintf(stderr, "Allocation failed.\n");
    free(positions_w);
    free(positions_h);
    return NULL;
  }

  compute_positions(positions_w, nb_w, sys.wanted_fov2d.w, sys.photos_per_frame,
                    sys.effective_fov2d.w);
  compute_positions(positions_h, nb_h, sys.wanted_fov2d.h, sys.photos_per_frame,
                    sys.effective_fov2d.h);

  struct pairs2d *grid = compute_grid(positions_w, positions_h, &sys);

  //free(positions_w);
  //free(positions_h);
  //free(grid);

  return grid;
}

void print_grid(struct pairs2d* grid, int nb_h, int nb_w) {
  for (int i = 0; i < nb_h; i++) {
    for (int j = 0; j < nb_w; j++) {
      struct pairs2d p = grid[i * nb_w + j];
      char daz[32], dalt[32];
      format_dms(p.w, daz, sizeof(daz));
      format_dms(p.h, dalt, sizeof(dalt));
      printf("Position (row %d, col %d): az=%s, alt=%s\n", i, j, daz, dalt);
    }
  }
}
