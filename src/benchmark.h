#pragma once

// Renders each model over a full rotation without opening a window and prints
// a table of frame times. With no paths given, it uses the models in assets/.
// Arguments: [--markdown] [model paths...]; --markdown prints a table for the README.
// Returns 0 on success, 1 if any model failed to load.
int benchmark_run(int argc, char **argv);
