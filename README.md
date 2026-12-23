# (3) - Summation of Sea Height Data

KATO Kengo (加藤健吾)

## Introduction

This C program reads the dimensions nx and ny followed by nx × ny sea heights. It adds the values in four different orders and compares the single precision (32-bit) and double precision (64-bit) sums.

## How to clean, compile, and run

To force a fresh build, run these commands in order from the project directory.

```sh
make clean  # Remove the existing sea_height executable
make        # Compile sea_height.c with Clang
make run    # Read seaheight.txt.gz and print the four summations
```

The Makefile uses `gzip -dc` to read the data without changing the compressed file. For an uncompressed file, run `./sea_height < seaheight.txt`.

## Order of summation

1. **x-direction first** — Add the values from left to right along each row, starting with the first row.
2. **y-direction first** — Add the values from top to bottom down each column, starting with the first column.
3. **Ascending order** — Use `qsort` to sort all nx × ny values from the most negative to the most positive.
4. **Descending order in absolute value** — Use `qsort` to place larger absolute values first. The comparison uses `fabs`, but the summation keeps the sign of each value.

For example, given `-3, 5, -1, 2`, order (3) gives `-3, -1, 2, 5` and order (4) gives `5, -3, 2, -1`.

## Results and numerical error

The supplied file contains 100 rows of 100 values each. The program reads each value as a `double` and casts it to `float` before adding it to the `float` sum. The absolute error estimate is `fabs(single_sum - double_sum)` for the same order. It includes rounding from both the conversion and the additions.

| Order | float | double | Absolute error |
| --- | ---: | ---: | ---: |
| (1) x-direction first | 888326.5 | 888319.0830060303 | 7.41699397 |
| (2) y-direction first | 888330.1875 | 888319.08300602564 | 11.104494 |
| (3) Ascending | 888599.6875 | 888319.08300657163 | 280.604493 |
| (4) Descending in absolute value | 888326.5 | 888319.08300600795 | 7.41699399 |

The four double precision sums differ by less than 0.000001. In single precision, orders (1) and (4) gave the same sum. Order (2) gave a result 3.6875 higher, even though only the direction of traversal changed.

Order (3) had the largest error. Adding all the negative values first produces a large negative running sum. As its magnitude grows, the spacing between adjacent `float` values increases, so small additions can have little or no effect. The positive values then cancel much of the negative sum, leaving the earlier rounding errors in the result.

If “ascending” in (3) also refers to absolute value, compare `fabs(x)` and `fabs(y)` in increasing order instead. In a separate test, this gave a single precision sum of 888324.5625 and an absolute error of about 5.48. Adding the smaller terms early allowed them to contribute while the running sum was still small.
