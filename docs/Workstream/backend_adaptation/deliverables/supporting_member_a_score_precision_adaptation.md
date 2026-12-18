# Supporting Member A — `getscr()` Input Adaptation and Test Instructions

**Workstream:** Backend Adaptation (Workstream 2)  
**Role:** Supporting Member A  
**Status:** Implemented locally; score-precision policy needs coordination with the API owner

## Purpose and scope

This handoff documents the current uncommitted changes against the tracked version of [`src/getscr.c`](../../../../src/getscr.c) and [`test/test_getscr.c`](../../../../test/test_getscr.c), and explains how to run the test with [`test/test_getscr_input.txt`](../../../../test/test_getscr_input.txt). It follows the [Backend Adaptation Workstream Guide](../guide/01_backend_adaptation_workstream_guide.md). The fixture itself is unchanged. This is a focused CLI input change; `scrconv()` and `lgconv()` were not modified, and the ATU grade bands and GPA formula are unchanged.

## `getscr()` changes

The tracked version left `score` uninitialized and could keep reading when invalid input reached end-of-file. The current version initializes and resets it to the existing invalid sentinel (`-1.0f`), clears input through newline or EOF, and returns the sentinel if invalid text reaches EOF. Line labels below refer to `src/getscr.c` and are not C syntax:

```text
08 | float score = -1.0f;

15 | if (scanf("%f", &score) != 1)
16 | {
17 |     score = -1.0f;
18 |
19 |     int character;
20 |     while ((character = getchar()) != '\n' && character != EOF)
21 |         ;
22 |
23 |     if (feof(stdin))
24 |     {
25 |         return score;
26 |     }
27 |
28 |     fprintf(stderr, "GETSCR_Error: Invalid input for score.\n");
29 | }
```

For scores outside 0–100, the function now also resets `score` before retrying and clears the rest of that input line:

```text
31 | else if (score < 0 || score > 100)
32 | {
33 |     fprintf(stderr, "GETSCR_Error: Score must be between 0 and 100.\n");
34 |     score = -1.0f;
36 |     int character;
37 |     while ((character = getchar()) != '\n' && character != EOF)
38 |         ;
39 | }
```

This prevents an invalid value from being returned as though it were a successful score and avoids an endless buffer-clear loop at EOF.

The precision check formerly rejected values with more than one decimal place. It now rounds to the nearest tenth and warns:

```text
48 | else if (fabsf(score * 10.0f - roundf(score * 10.0f)) > 0.001f)
49 | {
50 |     float roundedScore = roundf(score * 10.0f) / 10.0f;
51 |     fprintf(stderr,
52 |             "GETSCR_Warning: Score %.2f has more than one decimal place and was rounded to %.1f.\n",
53 |             score,
54 |             roundedScore);
55 |     score = roundedScore;
56 | }
```

Thus `50.25` returns `50.3` and prints `GETSCR_Warning: Score 50.25 has more than one decimal place and was rounded to 50.3.` The score is still constrained to 0–100; this change does not alter grade conversion or GPA calculation.

## What `test_getscr.c` tests

The test calls `getscr()` seven times. The fixture supplies one input per call, in this order:

```text
0
100
50
50.5
50.25
50abc
-1
101
abc
```

| Test case | Fixture value(s) | What the test checks or observes |
|---|---|---|
| 1–4 | `0`, `100`, `50`, `50.5` | Boundary values, whole-number input, and a one-decimal score are returned unchanged. |
| 5 | `50.25` | The assertion was changed from expecting approximately `50.0` to expecting exactly `50.3`. |
| 6 | `50abc` | The numeric prefix `50` is returned; trailing characters cause `GETSCR_Warning: Extra characters.` |
| 7 | `-1`, `101`, `abc` | Exercises below-range, above-range, and nonnumeric input paths. The test only calls `getscr()` and prints a message; it does **not** assert the error count or returned value. |

The fixture already included `50.25`; no fixture edit was needed. The test source change is specifically:

```text
87 | printf("\nTest Case 5: Invalid Input (50.25) More Than One Decimal Place.\n");
88 | score = test_getscr();
89 | if (score == 50.3f)
90 | {
91 |     printf("\n[Score Entered: %.1f]\n", score);
92 |     printf("[PASS]\n");
```

## Build and run the test in Git Bash

From the repository root, compile the test executable and run it with the fixture as standard input:

```bash
gcc test/test_getscr.c src/getscr.c -Iinclude -o obj/test_getscr
./obj/test_getscr.exe < test/test_getscr_input.txt
```

The executable checks returned scores for cases 1–6: boundaries (`0`, `100`), whole and one-decimal values (`50`, `50.5`), rounding (`50.25` returns `50.3`), and trailing text (`50abc` returns `50`). Case 7 supplies `-1`, `101`, and `abc` to exercise error handling, but only prints a status description; it does not assert error counts or the returned value. The test program also returns success regardless of printed `[FAIL]` messages, so inspect its case output. If rebuilding reports `Permission denied`, close any running `test_getscr.exe` before compiling again.

## Contract coordination needed

The [Role 3 API handoff](../../data_model_and_api_esign/deliverable/role_3_api_signatures_and_data_flow_gideon.md) currently says API input scores must have at most one decimal place and invalid precision returns `GPA_STATUS_INVALID_SCORE`. Rounding extra decimal places in `getscr()` is therefore a CLI behavior change, not a behavior authorized by that API contract.

Before using this policy in the integration/API path, coordinate with the API owner and lead: either approve rounding and update the contract consistently, or retain strict rejection at the API boundary. Regardless, the UI/API path must not depend on the terminal-only `getscr()` function.

## Handoff summary

- **Implemented:** CLI score input rounds extra precision to one decimal place, warns, and has a test expectation for `50.25` → `50.3`.
- **Error handling:** Initializes/resets invalid scores, clears bad input through newline or EOF, and returns `-1.0f` when nonnumeric input reaches EOF.
- **Unchanged:** Grade conversion, ATU grade bands, GPA calculations, and the existing input fixture contents.
- **Coordinate:** Reconcile CLI rounding with the API's current one-decimal validation rule.
- **Not covered:** Full backend adaptation, API implementation, GTK behavior, and comprehensive test-suite validation.
