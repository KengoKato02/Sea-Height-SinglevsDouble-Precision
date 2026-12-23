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
#include <stdbool.h>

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
                            int nx, int ny, bool y_first)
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
 scanf("%d%d", &nx, &ny);

 // Allocate memory for sea height data
 size_t n = (size_t)nx * ny;
 double *height = malloc(n * sizeof(double));

 if (height == NULL)
  return 1;

 // Read all sea height values
 for (size_t i = 0; i < n; ++i) {
  scanf("%lf", &height[i]);
 }

 printf("nx = %d, ny = %d\n", nx, ny);

 // (1) and (2) Sum in the x and y directions
 print_summation("(1) x-direction first", height, nx, ny, false);
 print_summation("(2) y-direction first", height, nx, ny, true);

 // (3) Sort in ascending order
 qsort(height, n, sizeof(double), ascending_order);
 print_summation("(3) Ascending", height, nx, ny, false);

 // (4) Sort in descending order of absolute value
 qsort(height, n, sizeof(double), descending_absolute_order);
 print_summation("(4) Descending absolute", height, nx, ny, false);

 free(height);
 return 0;
}
