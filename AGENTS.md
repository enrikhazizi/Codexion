# AGENTS.md

## Cursor Cloud specific instructions

Codexion is a single, self-contained C CLI program (a Dining Philosophers–style
concurrency simulation). There are no servers, databases, ports, or external
package dependencies — only a C compiler with pthread support and `make`, both
provided by the base image. There is nothing for the update script to install.

Build, run, clean, and usage commands are documented in `README.md`, and the
build targets live in `Makefile`. Use those as the source of truth.

Non-obvious notes:
- Lint: there is no separate linter. The build compiles with `-Wall -Wextra
  -Werror` (see `Makefile`), so any warning fails the build — a clean `make` is
  the lint gate.
- Tests: there is no automated test suite or CI. "Testing" means running the
  `./codexion` binary and visually verifying the `<timestamp_ms> <coder_id>
  <message>` log lines (see `README.md` examples).
- Runs are foreground and can take several seconds to finish (they sleep for the
  configured compile/debug/refactor durations); the process exits 0 on its own.
- The single-coder case (`n=1`) never compiles by design and is expected to end
  with `burned out` — this is correct behavior, not a bug (see `README.md`).
- A prebuilt `codexion` binary and top-level `main.o` may exist in-tree; use
  `make re` for a guaranteed clean rebuild.
