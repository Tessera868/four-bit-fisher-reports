# Replay: four-bit Fisher reports
Read PAPER.md first. The input model is fully specified there; the original article and its code are not redistributed. New verification code was written independently from the stated score model.

Requirements: Python 3.10+; g++ or clang++ with C++17 and GNU/Clang bit-count builtins. No network, extra Python packages, downloaded input or nonstandard compiler libraries are needed. From this directory run:
    python3 reproduce.py
The runner compiles into a temporary directory, runs all four implementations, checks their output against the provided text logs, and leaves no build files. Alternatively, python3 binary_reference.py verifies the binary-tree theorem and witnesses using only the standard library. Estimate: several seconds to a minute on a recent desktop. Source files and logs only; the zip never includes native binaries, usernames, contact info or credentials. See LICENSE.md for scoped permissions; external acceptance is not claimed.

## Main result

For the 16-state model in Nilsson (2026), the unrestricted nested 2/4/8-partition optimum equals 17, and 2,707 optimal binary hierarchies exist (147 compatible with a fourth-question identification deadline). This is an independently replayable finite computational result generated with AI, not human peer review.

- [Research note (PDF)](PAPER.pdf)
- [Research note (Markdown)](PAPER.md)
- [License and credit](LICENSE.md)
