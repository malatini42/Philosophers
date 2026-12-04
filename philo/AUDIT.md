# Philosophers audit

## Corrections prepared for review

- The project no longer links a prebuilt macOS `libftprintf.a`; it uses the standard `printf` and can be built with `cc` or `clang`.
- The Makefile exposes compiler, preprocessor, linker, flags, and removal variables. CI builds and tests on Linux and macOS.
- Argument parsing now rejects signs without digits, repeated signs, non-digits, and values outside the supported integer range. Invalid arguments return a failing process status.
- The one-philosopher case keeps its expected death output and returns successfully.
- The C parser tester exercises 20 valid and invalid inputs.

## Follow-up findings

These findings remain outside this change because safely correcting them needs dedicated concurrency tests and a broader simulation review:

- `stop` is read and written from multiple threads; some accesses do not consistently use `stop_protect`.
- The meal counter and stop condition need a synchronized, explicit completion protocol. A short one-meal run does not currently provide a reliable proof that every philosopher reached the quota before the process ends.
- Thread creation and mutex initialization failures need complete rollback and cleanup of only the successfully initialized resources.
- The monitor polls using `gettimeofday` and short sleeps. A monotonic clock and a condition-based wait would make deadlines less sensitive to wall-clock changes and reduce polling.
