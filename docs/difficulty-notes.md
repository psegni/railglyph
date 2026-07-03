# Railglyph Difficulty Notes

This repository intentionally avoids one-field, one-call bug triggers for hard tasks.

## Hard-band design

- Hard tasks rely on **stateful sequencing** (`stage -> promote/merge -> free/evict -> walk/finalize`).
- Several paths require valid setup before an invalid mutation can expose memory errors.
- Trigger conditions are distributed across modules (`compact`, `index`, `replay`) to make
  direct brute-force reconstruction less trivial.

## Expected outcomes

- 24 total tasks.
- 12 hard tasks centered on lifecycle/UAF/double-free style issues.
- Remaining medium tasks focus on bounds and parser hardening.
