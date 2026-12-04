# Repository Guidelines

## Project Structure

Starta compiles to threaded code for a stack machine. The CLI entry point is `programs/sl.c`, the Bison grammar is `grammar.y`, and the Flex lexer is `lexer.flex`. Compiler data structures and runtime code live in the root C sources. Stack-machine implementations live in `interpreters/`, with `packed-type` selected by default. Starta modules live in `modules/`, native extension sources in `libraries/src/`, examples in `sl-sources/`, and design notes in `doc/`.

## Build and Run

Work from `starta/` within the parent compiler checkout. The local `Makefile` links to `../MasterMakefile`, and `Makeconf.example` documents the sibling dependencies and interpreter selection. The build uses GNU Make, GCC, Bison, and Flex.

- `make` builds the `sl` executable and libraries.
- `./starta -I modules t.snl` runs a local program. Add `-c` to compile it without running it.
- `make tests` runs both the language and shell regression suites. Run `make failed` afterward to list nonempty diffs.

## Coding Style

Match the surrounding code. Use four-column indentation levels in C, lowercase snake_case for functions and variables, and uppercase names for macros and existing opaque node types such as `DNODE`. Follow the local brace and continuation style in files that mix tabs and spaces. Make parser, lexer, and opcode changes in their source definitions or templates so the build can regenerate derived files.

## Testing

Check the baseline with `make tests` and `make failed` before editing. Resolve failures before unrelated changes. Add new behavior in a separate numbered case such as `inputs/arithm001.snl`, with matching expected output under `outputs/out/`. For CLI or environment behavior, use an executable script in `shtests/` and a matching baseline in `shoutputs/out/`. To rerun one language case, use `make outputs/diff/arithm001.diff -W sl`.

## Commits and Review

This checkout uses Subversion. Keep commits focused and review them with `svn status` and `svn diff`. Start the log message with a concise description of the change. Recent entries often use an opening such as “Adding a test for…” or “Fixing type compatibility…” Add the reason or observable effect when it helps explain the change. For merges, name the source branch and destination, and record which interpreter variants were tested when relevant (see r5061).

In a review request, describe the behavior change, include a reproducer or related issue when available, and report the test commands and results.
