cmake_minimum_required(VERSION 3.10)
project(guess_number LANGUAGES C)

add_executable(guess-number guess.c)
set_target_properties(guess-number PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

add_executable(students students.c)
set_target_properties(students PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
