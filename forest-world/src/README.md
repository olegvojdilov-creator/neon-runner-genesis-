# Runtime source

SGDK compiles C and assembly sources from this directory. Keep the root entry point small: startup, scene selection and the top-level frame loop only.

Subdirectories are limited to the SGDK makefile's supported source nesting depth. Module ownership and migration order are documented in [the architecture guide](../docs/ARCHITECTURE.md).

Current code is still in `main.c`; do not move functions piecemeal without first defining shared types and interfaces in `inc/`.
