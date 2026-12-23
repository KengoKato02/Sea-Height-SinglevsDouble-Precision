/*
(3) - Summation of Sea Height Data
Author: KATO Kengo (加藤健吾)
Date: 23/12/2026

The purpose of this program is to compare the summations of sea height data
in single and double precision using four different orders.

Eg. nx = 5, ny = 2
1.0 2.0 3.0 4.0 5.0
4.0 1.0 3.0 3.0 1.0

In the x-direction we add 1.0, 2.0, 3.0, ... along each row.
In the y-direction we add 1.0, 4.0, 2.0, ... down each column.
In this example all four summations give 27.0.
*/

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// qsort places a before b when the comparison returns a negative number.
static int ascending_order(const void *a, const void *b)
{
 double x = *(const double *)a;
 double y = *(const double *)b;
 return (x > y) - (x < y);
}

// Compare the absolute values, keeping the original signs for the summation.
static int descending_absolute_order(const void *a, const void *b)
{
 double x = fabs(*(const double *)a);
 double y = fabs(*(const double *)b);
 return (x < y) - (x > y);
}

static void print_summation(const char *order, const double *height,
                            int nx, int ny, int y_first)
{
 float single_sum = 0.0f;
 double double_sum = 0.0;

 // Each row contains nx values. Move by 1 along a row or nx down a column.
 int outer = y_first ? nx : ny;
 int inner = y_first ? ny : nx;
 for (int i = 0; i < outer; ++i) {
  for (int j = 0; j < inner; ++j) {
   size_t index = y_first ? (size_t)j * nx + i : (size_t)i * nx + j;
   single_sum += (float)height[index];
   double_sum += height[index];
  }
 }

 printf("%-24s | float: %.10g | double: %.17g | Absolute error: %.9g\n",
        order, single_sum, double_sum, fabs(single_sum - double_sum));
}

int main(void)
{
 int nx, ny;
 if (scanf("%d%d", &nx, &ny) != 2 || nx <= 0 || ny <= 0 ||
     (size_t)nx > SIZE_MAX / sizeof(double) / ny) {
  fprintf(stderr, "Invalid sea height dimensions.\n");
  return 1;
 }

 // Read the values as doubles so the double sum keeps the input precision.
 size_t n = (size_t)nx * ny;
 double *height = malloc(n * sizeof(double));
 if (height == NULL) {
  fprintf(stderr, "Could not allocate memory for the sea height data.\n");
  return 1;
 }

 for (size_t i = 0; i < n; ++i) {
  if (scanf("%lf", &height[i]) != 1 || !isfinite(height[i])) {
   fprintf(stderr, "Invalid or missing sea height at position %zu.\n", i + 1);
   free(height);
   return 1;
  }
 }

 printf("nx = %d, ny = %d\n", nx, ny);
 print_summation("(1) x-direction first", height, nx, ny, 0);
 print_summation("(2) y-direction first", height, nx, ny, 1);

 // Sort all nx * ny values together, then add them from beginning to end.
 qsort(height, n, sizeof(double), ascending_order);
 print_summation("(3) Ascending", height, nx, ny, 0);
 qsort(height, n, sizeof(double), descending_absolute_order);
 print_summation("(4) Descending absolute", height, nx, ny, 0);

 free(height);
}
