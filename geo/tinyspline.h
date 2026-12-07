#ifndef GEO_TINYSPLINE
#define GEO_TINYSPLINE
#include <tinyspline.h>

tsBSpline *geo_create_spline(double *plot, size_t plot_size);
void geo_spline_at(tsBSpline *spline, double pos, tsReal *x, tsReal *y);
void geo_spline_free(tsBSpline *spline);
#endif
