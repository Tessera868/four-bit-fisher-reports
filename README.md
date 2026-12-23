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

## Version 2: all nonnegative coordinate weights

A complete six-weight mathematical extension, with independent exact checking of all extreme rays and a classification of the fixed-weight optima:
- [General theorem](GLOBAL_THEOREM.pdf) ([Markdown](GLOBAL_THEOREM.md))
- [Compact fixed-weight upper certificate](SHORT_PROOF.md)
- [All-optimum census](CENSUS.md) (7,151 arbitrary hierarchies)
- [Local sensitivity](SENSITIVITY.md)
- [Complete source, certificate, and replay bundle](Tessera_Fisher_All_Weights_v2.zip)

Extract the bundle and run `python3 REPRODUCE_ALL.py` (Python 3.10+, C++17 compiler; no network). The original release remains available in commit 4860453f9b4bc2ef7c9b5343168ab54a12cdaa2b. The all-weight result is a finite computer-assisted proof, not a claim of human peer review or universal optimality for unrelated models.
