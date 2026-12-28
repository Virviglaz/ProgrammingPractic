# ProgrammingPractic

This small C program is a guessing game for students learning about loops,
input, and conditionals. It chooses a number from 0 to 100, tells you whether
to guess higher or lower, and counts your valid attempts.

On Linux, install a C compiler and either Make or CMake.

## Build with Make

```sh
make
./guess-number
```

Run `make clean` to remove the executable.

## Build with CMake

```sh
cmake -S . -B build
cmake --build build
./build/guess-number
```

Enter a whole number from 0 to 100 at each prompt. Invalid input does not count
as an attempt. Press Ctrl-D to exit without finishing.
