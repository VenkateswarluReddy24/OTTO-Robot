# Review and test plan

## Findings

| Item | Action |
|---|---|
| Two independent hardware arrangements | Retained as separate Arduino sketches with separate pin maps |
| Direct-servo no-echo sentinel of 999 cm | Replaced with -1 and neutral hold before advancing |
| Implausible distance values | Both sketches reject outside nominal HC-SR04 2–400 cm range |
| No rear or cliff sensing | Explicitly documented; supervise on clear level floor |
| Third-party library | Otto9 external dependency not bundled or relicensed |
| Student privacy | Original classroom-specific filenames not included |

## Verification status

- Source inspection and static regression checks: performed.
- Real Arduino compile: pending; Arduino CLI and exact Otto9 library are not available in the review environment.
- Physical revalidation of the modified sketches: pending.

## Acceptance checklist

- [ ] Verify exact servo wiring and regulated supply with common ground.
- [ ] Compile each variant independently with correct board and library; record versions.
- [ ] Confirm neutral pose and correct left/right servo orientation while supported.
- [ ] Confirm valid forward readings and single-cycle motion.
- [ ] Disconnect or obstruct sensor and confirm invalid echo stops forward movement.
- [ ] Check obstacle warning, reverse and turn on clear floor, with space behind.
- [ ] Record peak supply current, voltage stability, temperature and repeatability.
- [ ] Verify no stalling, unsafe edges, or unexpected servo movement. Do not claim safe autonomous operation.
