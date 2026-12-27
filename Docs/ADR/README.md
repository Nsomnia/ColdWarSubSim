# Architecture Decision Records (ADR)

One file per decision that reverses or pins a prior choice:
`NNNN-<slug>.md` (e.g. `0001-engine-pin.md`). Template:

```markdown
# NNNN — <title>
- Status: Proposed | Accepted | Superseded by NNNN | Deprecated
- Date: YYYY-MM-DD
- Deciders: Derek (human gate) — evidence tasks in TODO.md

## Context
What forced the decision, with links/evidence (versions, spike results).

## Decision
The choice, in one paragraph.

## Consequences
What becomes easier/harder; what must change in Docs/, .uproject, TODO.md.
```

Pending ADRs are tracked as `DEC-*` tasks in `TODO.md` §4 (`DEC-01`
engine pin is the first expected ADR).
