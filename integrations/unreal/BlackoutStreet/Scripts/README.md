# Scripts (Phase 2+)

Brute Genius sweep definitions and scoring functions go here once Phase 2 starts.
The scoring contract already exists headless in `Hammer/include/tooling/brute_genius.h`.

Workflow: define the search space, score with the Hammer contract, record the seed (ADR-008),
run offline, then import the best candidates back into the movement DataAsset.
No sweep scripts ship yet.
