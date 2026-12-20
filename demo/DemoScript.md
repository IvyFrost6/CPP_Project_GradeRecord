# Grade Records Management System | Live demo

**Rehearsal draft · V1.2-D0 · Lead: Member B**
Menu paths follow B `a46bb93`. On 2026-12-20, B replayed steps 1–12 with the real Windows build (A `e62caf5`, B `a46bb93`, C `3ed1c0b`) and A's sample. The grade change, averages, deletion and restart checks passed. A timed team rehearsal is still pending. Use fictional data only.

**Question for the audience:** What happens to Alice's grade when her instructor changes the grading policy? Watch her CS101 result move from **89.50 to 89.00** while the three scores stay the same.

## Running order · 13 minutes

| Time | Lead | Cue |
|---|---|---|
| 00:00–01:00 | C | “An instructor needs to record marks, revise a grading policy and reopen the same records tomorrow.” Introduce the six menu sections. |
| 01:00–03:00 | A | Show the class diagram. Explain IDs, valid course weights and who owns each object. Hand over to B with the CS101 policy. |
| 03:00–05:00 | B | Explain the three scores, validation before assignment and the current Course reference. Ask the audience to predict Alice's new result. |
| 05:00–09:00 | ABC | Perform steps 1–10 below. Each member operates their own section. Keep one terminal open. |
| 09:00–11:00 | B and C | B shows TB06 and TB08. C shows TC11 or TC12. Keep the running application at the main menu. |
| 11:00–12:00 | A | Perform steps 11–12. Verify what survived the restart. |
| 12:00–13:00 | C | “The scores stayed the same. The new policy survived the restart, and deleting a student left the course intact.” State any remaining test limits. |

## Before the audience arrives

1. A verifies that `demo/sample_gradesystem.txt` matches specification §4.3. Expect S001 Alice, S002 Bob, S003 Charlie, courses CS101, MA101, EN101 and four grades. S004 and DS101 must be free.
2. C checks that the integrated build uses the relative directory `data`. From the project root, run the PowerShell block below on the presentation laptop. Keep this terminal for the demo.
3. B opens [test evidence](../tests/TestResults.md) separately. Enlarge the terminal enough to show an entire grade row. Prepare one verified screenshot of the results in case the projector is narrow.

### Build and stage a fresh rehearsal

Run once per rehearsal from the **integrated project root**. A new working directory keeps all writes away from the original sample and the project's live data. Keep the MinGW runtime available on PATH.

~~~powershell
$root = (Get-Location).Path
$sample = Join-Path $root 'demo\sample_gradesystem.txt'
if (!(Test-Path -LiteralPath $sample -PathType Leaf)) { throw 'Sample missing. Ask A for the verified file.' }
.\build.bat
if ($LASTEXITCODE -ne 0) { throw 'Build failed. Ask C to check the build.' }
$stage = Join-Path $env:TEMP ("GradeDemo-" + [guid]::NewGuid())
New-Item -ItemType Directory -Path $stage -ErrorAction Stop | Out-Null
New-Item -ItemType Directory -Path "$stage\data" -ErrorAction Stop | Out-Null
Copy-Item -LiteralPath "$root\GradeRecords.exe" -Destination $stage -ErrorAction Stop
Copy-Item -LiteralPath $sample -Destination "$stage\data\gradesystem.txt" -ErrorAction Stop
Set-Location -LiteralPath $stage
Get-Location
~~~

Stay in this directory through the restart. Launch the program only at step 1. To reset after rehearsal, close the program, run `Set-Location -LiteralPath $root` and repeat the block. Never reset between steps 11 and 12.

## Live inputs · four minutes

Each arrow means **press Enter, then type the next value**. Do not type the arrows. Every numbered row begins and ends at the main menu unless it starts or exits the program. A final `0` inside a submenu means Back. Use the row number to hand over the keyboard.

| Step | Lead / budget | Enter in order | What to show or say |
|---|---|---|---|
| 1 | A · 15 s | PowerShell: `.\GradeRecords.exe`. Then `1 → 4 → 0 → 2 → 6 → 0` | Loaded **3 students, 3 courses, 4 records**. Show CS101, 3 credits, 20/30/50%. Stop if startup failed. |
| 2 | A · 15 s | `1 → 1 → S004 → Dana → 0` | Student added. “The ID is the link between objects.” |
| 3 | A · 25 s | `2 → 1 → DS101 → Data Skills → 2 → 20 → 30 → 50 → 0` | Course added. Enter percentages as numbers without a percent sign. The new course keeps Alice's statistics independent. |
| 4 | B · 20 s | `3 → 1 → S004 → DS101 → 80 → 90 → 100 → 0` | Grade added. No update confirmation for a new pair. |
| 5 | B · 30 s | `3 → 1 → S004 → DS101 → Y → 80 → -1` **pause**, then `90 → 100 → 0` | Point out the old 80/90/100 and the repeated midterm prompt. “The menu rejects −1 before submitting an update.” Re-enter the original valid scores to finish. |
| 6 | B · 20 s | `4 → 1 → S004 → 1 → S001 → 0` | Dana has 80/90/100, overall **93.00**. Alice has CS101 **89.50** and MA101 **90.50**. |
| 7 | B · 25 s | `2 → 4 → CS101 → 30 → 30 → 40 → Y → 0` | Check the old and new weights and **2 affected records** before confirming. |
| 8 | C · 35 s | `4 → 1 → S001 → 0 → 5 → 1 → S001 → 2 → CS101 → 0` | Alice still has 90/80/95, now **89.00**. Show **2 records, 7 credits, 89.86** for Alice. CS101 has **2 records, 85.65** average. |
| 9 | C · 25 s | `1 → 3 → S004 → N → 0 → 4 → 1 → S004 → 0` | Warning shows **1** dependent grade. Cancel. Dana and the grade are still present. |
| 10 | C · 30 s | `1 → 3 → S004 → Y → 0 → 4 → 2 → DS101 → 0` | Confirm deletion. DS101 still exists with **0 records**. “We removed Dana's grade without deleting the course.” Leave the main menu open. |

### Test evidence · two minutes

- **B:** Show TB06 in `tests/test_B.cpp` and its recorded PASS. The test sends invalid triples directly to `updateScores` and checks all five fields after each rejection. Step 5 demonstrates input filtering and a subsequent valid update. Only TB06 directly proves the rejected update left the object intact.
- **B:** Show TB08 with the real Course. “20%, 30%, 50% gives 18 + 24 + 47.5 = 89.50. With 30%, 30%, 40%, the same scores give 27 + 24 + 38 = 89.00.”
- **C:** Explain that Alice's average is `(89 × 3 + 90.5 × 4) / 7 = 89.857…`. Present recorded outcomes only. Use TC12 to show the course average changing from 86.55 to 85.65.

### Save and restart · one minute

| Step | Lead | Enter in order | Success check |
|---|---|---|---|
| 11 | A | From the main menu, `6 → 1`. Wait for `[OK] Data saved.` Then `0 → 0`. | Manual save succeeds. Back, then Exit, with no unsaved prompt. If saving fails, stop before exiting. |
| 12 | A | From the **same PowerShell directory**, run `.\GradeRecords.exe`, then `4 → 1 → S001 → 2 → DS101 → 0 → 0`. | **3 students, 4 courses, 4 records**. Alice's CS101 still shows **89.00**. DS101 is still empty. Exit cleanly. |

## Recovery and rehearsal sign-off

- **Wrong counts or startup warning:** do not approve an overwrite. Exit without saving and stage a fresh copy from the verified sample.
- **Unexpected prompt:** read the current field. Invalid input repeats that field. Use N only for a Y/N prompt. Use 0 to go back only at a submenu. If the data diverges, restart with a fresh stage.
- **Save failure:** keep the program open, check the staged directory and permissions, and preserve any backup. If necessary, use captured evidence from a successful rehearsal and identify it as recorded.
- **Time pressure:** shorten narration and skip the second list in step 1. Keep the rejection, recalculation, cancellation and restart checks.

Before presenting, record the tested build and measured duration here. Leave items unchecked until performed.

- [ ] A verified the sample, fresh reset and saved restart.
- [ ] B verified every prompt, score and handoff against the executable.
- [ ] C verified the build, statistics and both deletion outcomes.
- [ ] ABC completed a timed run within 10–15 minutes.

Final integrated build: pending team sign-off · Duration: pending rehearsal
