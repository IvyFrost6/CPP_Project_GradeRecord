# Grade Records Management System | Test results

**Integration report · main `ae70d4c` · V1.2-D0 · Compiled by Member B**

**46 of 47 cases passed.** All 39 member cases and seven system cases passed. TI08 awaits the final offline package.

| Suite | Owner | PASS | FAIL | BLOCKED | NOT RUN | Total |
|---|---|---:|---:|---:|---:|---:|
| Entities and persistence | A | 12 | 0 | 0 | 0 | 12 |
| Grades and CLI | B | 12 | 0 | 0 | 0 | 12 |
| GradeManager | C | 15 | 0 | 0 | 0 | 15 |
| System | C leads, ABC verify | 7 | 0 | 1 | 0 | 8 |
| **Total** | | 46 | 0 | 1 | 0 | 47 |

PASS and FAIL require an observed result. BLOCKED means a required dependency was unavailable in this snapshot. NOT RUN means an executable case has no run yet. Counts cover test IDs, including their subcases. They describe the revisions below, without assuming the state of other branches.

## Evidence and reproduction

Historical runs A1 and B1 used Windows PowerShell, MSYS2 MinGW-w64 UCRT64, g++ 16.2.0 Rev4, C++11. Assertions enabled. Each suite ran in a separate temporary directory with its own main. Both builds produced no diagnostic messages. The executables returned 0. Each printed its nine IDs in order, each followed by PASS.

| Run | Files and revisions | Observed output range |
|---|---|---|
| A1 | A `8317de3115dad9f2330b5f8e106b5c80fd8b7fcd` · Student and Course headers and sources, tests/test_A.cpp. Member B reproduced A's WP1 results. | `TA01 PASS` through `TA09 PASS` |
| B1 | A1 entity files plus GradeRecord.h, GradeRecord.cpp and tests/test_B.cpp from B `a46bb93a16c9d1e987ca35c1acdcd61d28db8469` | `TB01 PASS` through `TB09 PASS` |

Run each command pair from its corresponding source root. Stop on any compiler or test failure. A1 covers the WP1 test file only. Later versions with file tests require additional sources.

~~~powershell
# A1
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_A.cpp Student.cpp Course.cpp -o test_A.exe
if ($LASTEXITCODE -eq 0) { .\test_A.exe }

# B1
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe
if ($LASTEXITCODE -eq 0) { .\test_B.exe }
~~~

The actual values below summarize successful assertions. B1 compares scores within 1e-6. A1 checks weights within 1e-12. Each evidence entry identifies a run and its test function. The earlier 30 simulated menu scenarios used temporary substitutes and are excluded from formal results.

### Isolated regression · 2026-12-20

Member B built seven real sources with build.bat using A e62caf5, B a46bb93 and C 3ed1c0b. A2 (including the rename wrapper), B2 (test_B), C2 (test_C) and the CLI all returned 0. A1 and B1 above are historical runs. All 18 earlier cases passed again. No mocks. See commands below.

CLI checks used redirected input and separate working directories. TB10 tried abc, 90abc, 7, 2.0, NaN, Inf, negative scores, invalid weight totals and EOF. TB11 declined five operations, first clean and then after adding Dana. TB12 used missing and corrupt files, both save paths, cancellation, successful reload, EOF and a leftover gradesystem.bak to block saving. Checked prompts, saved bytes and restart results against the sample.

### Team update and independent rerun · 2026-12-20

C updated run_tests.bat in `0c9ad30` and separated operations from assertions in tests/test_C.cpp in `49278b9`. B reran `.\run_tests.bat` in a fresh directory with A `e62caf5`, B `a46bb93` and C `49278b9`. Exit code 0. All **36 distinct automated cases** passed (12 A, 9 B, 15 C). Step 1 skips two TA12 recovery paths by design. Step 2 uses the rename wrapper and passed both. TB10–TB12 were verified separately in the CLI run above. Neither C change touched application sources.

### Integrated run · main `ae70d4c`

Member C reported a clean build (0 errors, 0 warnings) from a fresh clone of `main`. All 36 automated cases passed, including the separate TA12 recovery checks. Each test ID counts once. The three additional member cases (TB10–TB12) come from the earlier CLI run above.

Member A reported an independent verification of `ae70d4c` using Codex in an isolated directory (WP4 handoff, README revision `fe69afb`). The build succeeded, all 36 automated cases passed, and both TA12 recovery checks passed. All 12 steps of the demo script at `ae70d4c` passed, including saving, exiting and restoring the data after restart. This rerun adds no new test IDs.

C also reported that TI01–TI07 passed in the CLI. The system table records C's verdicts. The report did not include per-case terminal output. TI08 requires the final offline release package (PKG).

## A · Student, Course and persistence

| ID | Owner | Type | Starting state | Input / action | Expected | Actual | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| TA01 | A | Normal | New students | Use 001, padded Alice Smith and A_b-9 | Keep IDs and internal space | Both IDs preserved, name trimmed | PASS | A1 TA01 |
| TA02 | A | Invalid | New student | Empty, non-ASCII or malformed IDs and blank, delimited or control-bearing names | Reject and throw invalid_argument | Validators rejected and constructors threw | PASS | A1 TA02 |
| TA03 | A | Normal | 001 Alice | Rename to padded Alice Brown | Trim and keep ID | true, 001 Alice Brown | PASS | A1 TA03 |
| TA04 | A | Invalid | 001 Alice | Try each invalid name | Reject without mutation | false, 001 Alice after every call | PASS | A1 TA04 |
| TA05 | A | Normal | New course | Create 01_C-x, 3 credits, weights .2/.3/.5, rename to Modern C++ | Only name changes | Trimmed names, ID, credits and weights verified | PASS | A1 TA05 |
| TA06 | A | Invalid | New course and valid Math course | Bad IDs, names, nonpositive or nonfinite credits and invalid initial weights | Reject construction or edits | Expected exceptions and failed edits, old fields retained | PASS | A1 TA06 |
| TA07 | A | Normal | Math, 3 credits | Change credits to 4 then 0.5 | Accept both | Both true, other fields intact | PASS | A1 TA07 |
| TA08 | A | Boundary | Weights .2/.3/.5 | Change to .3/.3/.4, unit triples and sums within tolerance | Accept all | All six triples stored | PASS | A1 TA08 |
| TA09 | A | Invalid | Weights .2/.3/.5 | Wrong sums, negatives, over 1, NaN and infinity | Reject entire update | false, original triple retained | PASS | A1 TA09 |
| TA10 | A | Integration | Empty and populated fixtures | Save and reload into a different state | Replace all collections and preserve decimals | Round-trip and replacement checks passed | PASS | A2 TA10 |
| TA11 | A | Invalid | Populated manager, reset per case | Load each malformed file below | false, entire manager unchanged | Invalid loads rejected, state retained | PASS | A2 TA11 |
| TA12 | A | Integration | Disposable save directory | Force write, replacement, recovery and backup failures | Protect old or recoverable data before commit. Return true after commit even if backup cleanup fails | Lock, backup, cleanup and both rollback paths passed | PASS | A2 TA12 |

TA11 needs separate missing/unreadable files, wrong version, missing/repeated/reordered sections, wrong field counts, invalid numbers, duplicate IDs or pairs, orphan records, bad weights/scores, missing END and trailing content. Independently substitute `S001|Alice|`, `S001||Alice` and `S001|` in STUDENTS. For TA12 include an existing .bak and document any failure paths that cannot be reproduced.

## B · GradeRecord and menu

Unless specified, the record is S001 / CS101 with scores 90/80/95 and weights 20/30/50 percent. Invalid scores are -0.01, 100.01, NaN and both infinities.

| ID | Owner | Type | Starting state | Input / action | Expected | Actual | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| TB01 | B | Invalid | New record | Construct valid record, then bad IDs and invalid scores in each position | Valid fields or invalid_argument | All five getters matched, all invalid constructions threw | PASS | B1 testConstruction |
| TB02 | B | Boundary | Static validators | Single 0 and triple zeros | Accept | Both true | PASS | B1 testBoundary(0) |
| TB03 | B | Boundary | Static validators | Single 100 and triple hundreds | Accept | Both true | PASS | B1 testBoundary(100) |
| TB04 | B | Invalid | Static validators | Try five invalid values alone and in each position | Reject each | All checks returned false | PASS | B1 testInvalidScores |
| TB05 | B | Normal | Original record | Set 0/86.25/100 twice | Accept both, keep IDs | Both true, all fields matched | PASS | B1 testUpdate |
| TB06 | B | Invalid | Fresh record per case | Replace one of 10/20/30 with each invalid value | false, all old fields unchanged | 15 rejections, original IDs and 90/80/95 retained | PASS | B1 testRejectedUpdate |
| TB07 | B | Normal | Two records | Compare homework 90 and 90.125 | 89.50 and 89.525 | Both totals within tolerance | PASS | B1 testOverall |
| TB08 | B | Integration | Same record and real Course | Change weights to 30/30/40 | 89.50 to 89.00 | Update true, both totals matched, original fields intact | PASS | B1 testWeightChange |
| TB09 | B | Invalid | CS101 record | Calculate with MA101 | invalid_argument | Exception caught, record unchanged | PASS | B1 testWrongCourse |
| TB10 | B | Invalid | Running CLI | Enter abc, 90abc, out-of-range options, percentages and EOF | Retry field, convert once, exit safely on EOF | Retried invalid fields, 89.00 after change, safe EOF | PASS | CLI TB10 |
| TB11 | B | Integration | Existing records, clean and dirty runs | Cancel grade and weight edits, single deletion and both cascade types | No data or flag changes | Five cancellations per run, dirty prompt only after prior edit | PASS | CLI TB11 |
| TB12 | B | Integration | Successful, missing and corrupt startup files | Exercise exit choices, load replacement, save failures and retries | Follow protection checks below | Both saves protected, failed saves retained Dana and prompted again | PASS | CLI TB12 |

For TB12 test both manual save and Save and Exit. After failed startup, both must request confirmation. Refusal or failure keeps both flags and returns to the menu. A successful save or load clears both. Check failed loads preserve memory, unsaved loads require confirmation, and EOF warns on unsaved changes without writing. Verify file contents and subsequent prompts.

## C · GradeManager

See tests/test_C.cpp for independent fixtures. TC09–12, TC14 and TC15 use two students, two courses and three records. Keep assertions enabled.

| ID | Owner | Type | Starting state | Input / action | Expected | Actual | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| TC01 | C | Normal | Empty manager | Add students and courses, try valid and invalid edits | Find added objects, only valid edits persist | Valid edits kept, bad edits rejected | PASS | C2 testTC01 |
| TC02 | C | Invalid | Case fixture | Repeat S001 or CS101 | false, collections unchanged | Both duplicates rejected | PASS | C2 testTC02 |
| TC03 | C | Boundary | Sample | Find missing entities and pairs, count and query | Null pointers, zero counts, empty results | Null, zero and empty results | PASS | C2 testTC03 |
| TC04 | C | Invalid | Case fixture | Add S999 / CS101 | false, no orphan | Rejected, zero records | PASS | C2 testTC04 |
| TC05 | C | Invalid | Case fixture | S001 / CS999 | false, no orphan | Rejected, zero records | PASS | C2 testTC05 |
| TC06 | C | Invalid | Case fixture | Add S001 / CS101 again | false, original scores intact | Original scores retained | PASS | C2 testTC06 |
| TC07 | C | Normal | Sample | Update a pair, then submit an invalid score | Valid update stays after rejection | 85, 90, 100 retained after rejection | PASS | C2 testTC07 |
| TC08 | C | Invalid | Sample | Edit or delete missing entities and pairs | false, state unchanged | All rejected, entities intact | PASS | C2 testTC08 |
| TC09 | C | Normal | Case fixture | Query S001 and edit a returned copy | Two matches, stored values unchanged | Two copies, stored scores unchanged | PASS | C2 testTC09 |
| TC10 | C | Normal | Case fixture | Query CS101 | Only S001 and S002 | Two CS101 matches | PASS | C2 testTC10 |
| TC11 | C | Normal | Case fixture | Change CS101 credits from 3 to 5 | Alice average displays 90.07 then 89.94 | 90.07 then 89.94 rounded | PASS | C2 testTC11 |
| TC12 | C | Normal | Case fixture | Change CS101 weights to 30/30/40 | Course average 86.55 then 85.65 | 86.55 then 85.65 | PASS | C2 testTC12 |
| TC13 | C | Boundary | Missing, ungraded and zero-score fixtures | Request averages with preset output | Unavailable returns false without writing, valid zero returns true and 0 | Sentinel retained on failure, zero accepted | PASS | C2 testTC13 |
| TC14 | C | Integration | Three grades, reset per direction | Delete S001 or CS101 | Keep one unrelated grade and opposite entities | One unrelated record survived each deletion | PASS | C2 testTC14 |
| TC15 | C | Integration | Three grades | Delete S001-CS101, then S002, then MA101 | Recompute after each deletion | 90.50 and 83.60 after single deletion, empty averages rejected | PASS | C2 testTC15 |

## System · C coordinates, all members verify

| ID | Owner | Type | Starting state | Input / action | Expected | Actual | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| TI01 | ABC | Integration | Empty system | Create student, course and grade, list and query | One of each with matching fields | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI02 | ABC | Integration | Existing entities | Enter valid and invalid scores, then edit | Only valid values stored | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI03 | ABC | Integration | Fresh sample per change | Change weights and credits separately | Alice averages 89.86 and 89.94 respectively | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI04 | ABC | Integration | Fresh sample per deletion | Cancel then confirm record, student and course deletion | Cancel preserves state, only confirmed targets and dependent grades disappear | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI05 | ABC | Integration | Modified sample | Save, quit and restart | Reload original inputs and recompute matching totals | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI06 | ABC | Integration | Nonempty dirty system | Confirm load of a malformed file | Memory, dirty flag and file unchanged | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI07 | ABC | Integration | Clean and failed startup fixtures | Exercise dirty exit, load and both protected saves | No unintended overwrite or lost changes | Matched expected result | PASS | C · CLI `ae70d4c` |
| TI08 | ABC | Integration | Clean offline Windows package | Build and run all test programs and CLI | No project warnings, reproducible results | — | BLOCKED | PKG |

## Regression commands and release checks

Use a disposable copy, including its own data directory. Record the integrated commit, compiler version, commands, exit codes and representative output. Recheck all previously passing cases on the release build. Keep unexecuted cases separate if an assertion stops a suite.

For the integrated build, run `.\build.bat` and then `.\run_tests.bat` from the project root. Stop if either returns a nonzero exit code. Use the individual commands below for isolated checks with assertions enabled.

~~~powershell
g++ --version
g++ -std=c++11 -Wall -Wextra -pedantic -I. -DA_RENAME_LOCK_TEST '-Wl,--wrap=rename' tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp -o test_A_locks.exe
if ($LASTEXITCODE -eq 0) { .\test_A_locks.exe }
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe
if ($LASTEXITCODE -eq 0) { .\test_B.exe }
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_C.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp -o test_C.exe
if ($LASTEXITCODE -eq 0) { .\test_C.exe }
.\build.bat
if ($LASTEXITCODE -eq 0) { .\GradeRecords.exe }
~~~

Use the [demo walkthrough](../demo/DemoScript.md) for the rehearsal sequence. Run the independent failure cases above separately. Each owner should confirm their evidence before Member B updates this report.
