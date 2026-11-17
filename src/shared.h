#ifndef SHARED_H
#define SHARED_H
#include "math.h"

inline double clamp(const double& value, const double& min, const double& max) {
  return fmax(min, fmin(max, value));
};

#endif