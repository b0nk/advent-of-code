#define NOB_IMPLEMENTATION
#include "nob.h"

#define CFLAGS "-Wall", "-Wextra", "-pedantic", "-O2"
#define CFLAGS_DEBUG "-Wall", "-Wextra", "-pedantic", "-ggdb"
#define CFLAGS_MATH "-lm"

int main(int argc, char **argv) {
	NOB_GO_REBUILD_URSELF(argc, argv);

	if (argc < 2) {
		nob_log(NOB_ERROR, "Usage: ./nob <program> [d] [m]");
		return 1;
	}

	nob_shift_args(&argc, &argv);                       // ./nob
	const char *program = nob_shift_args(&argc, &argv); // day01

	bool use_debug = false; // 'd' -> CFLAGS_DEBUG instead of CFLAGS
	bool use_math = false;  // 'm' -> add CFLAGS_MATH
	while (argc > 0) {
		const char *arg = nob_shift_args(&argc, &argv);
		if (strcmp(arg, "d") == 0)
			use_debug = true;
		else if (strcmp(arg, "m") == 0)
			use_math = true;
		else {
			nob_log(NOB_ERROR, "Unknown flag: %s", arg);
			return 1;
		}
	}

	Nob_Cmd cmd = {0};
	nob_cmd_append(&cmd, "cc");
	if (use_math)
		nob_cmd_append(&cmd, CFLAGS_MATH);
	if (use_debug)
		nob_cmd_append(&cmd, CFLAGS_DEBUG);
	else
		nob_cmd_append(&cmd, CFLAGS);
	nob_cmd_append(&cmd, nob_temp_sprintf("%s.c", program));
	if (!nob_cmd_run_sync(cmd))
		return 1;

	cmd.count = 0;
	nob_cmd_append(&cmd, "./a.out");
	if (!nob_cmd_run_sync(cmd))
		return 1;

	return 0;
}
