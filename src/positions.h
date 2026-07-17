#ifndef __POSITIONS_H__
#define __POSITIONS_H__


#endif

// represents any 2d couple of values.
struct pairs2d {
  float h;
  float w;
};

// represents the global infos of the system
struct system {
  struct pairs2d sensor_dim;
  struct pairs2d fov2d;
  struct pairs2d effective_fov2d;
  struct pairs2d wanted_fov2d;
  float focal;
  float coverage;
  int photos_per_frame;
};

struct pairs2d* main_foo(struct system sys);
