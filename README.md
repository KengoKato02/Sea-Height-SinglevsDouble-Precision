# (3) - Summation of Sea Height Data

KATO Kengo (加藤健吾)

## Introduction

This C program reads the dimensions nx and ny followed by nx × ny sea heights. It adds the values in four different orders and compares the single precision (32-bit) and double precision (64-bit) sums.

## How to clean, compile, and run

To force a fresh build, run these commands in order from the project directory.

```sh
make clean  # Remove exisiting executable
make        # Compile sea_height.c with Clang
make run    # Run the program
```

The Makefile uses `gzip -dc` to read the data without changing the compressed file. For an uncompressed file, run `./sea_height < seaheight.txt`.

## Order of summation

1. **x-direction first** — Add the values from left to right along each row, starting with the first row.
2. **y-direction first** — Add the values from top to bottom down each column, starting with the first column.
3. **Ascending order** — Use `qsort` to sort all nx × ny values from the most negative to the most positive.
4. **Descending order in absolute value** — Use `qsort` to place larger absolute values first. The comparison uses `fabs`, but the summation keeps the sign of each value.

## Results and numerical error

| Order | float | double | Absolute error |
| --- | ---: | ---: | ---: |
| (1) x-direction first | 888326.5 | 888319.0830060303 | 7.41699397 |
| (2) y-direction first | 888330.1875 | 888319.08300602564 | 11.104494 |
| (3) Ascending | 888599.6875 | 888319.08300657163 | 280.604493 |
| (4) Descending in absolute value | 888326.5 | 888319.08300600795 | 7.41699399 |