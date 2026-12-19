# Portable runtime tests

`runtime_tests.cpp` exercises Pojav v8 parsing, dynamic button placement, hold/toggle input state, editor data operations, and JSON persistence while checking that unknown layout fields and drawer data survive a save.

The suite is compiled with `-Wall -Wextra -Werror`; CI runs it before building both Android ABIs.
