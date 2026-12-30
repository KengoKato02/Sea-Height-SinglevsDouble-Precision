# Summation of Sea Height Data 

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
