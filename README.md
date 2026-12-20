# Grade Records Management System

## Overview

An offline Windows command-line application for maintaining students, courses and
assessment scores. All example records are fictional.

For a first run, use the sample data and follow the [restart example](#verify-a-restart).
The [class diagram](docs/ClassDiagram.pdf) shows how the four classes work together.

## Features

| Menu | What you can do |
| --- | --- |
| 1. Manage Students | Add, rename, list or delete students. |
| 2. Manage Courses | Maintain names, positive credits and three assessment weights. |
| 3. Manage Grade Records | Enter, update or delete scores for a student and course. |
| 4. Search Grades | Look up records by student or course ID. |
| 5. Calculate Statistics | Calculate a credit-weighted student average or a course mean. |
| 6. Save / Load Data | Save the current system or replace it with a validated file. |

Use 0 to return from a submenu or exit from the main menu. Enter weights as
percentages in the menu (20, 30, 50). The file stores fractions (0.2, 0.3, 0.5).
Deleting a student or course also removes related grades after confirmation.

## Requirements

- Windows, PowerShell and MinGW-w64 g++ with C++11 support on PATH.
- The integrated build was tested with g++ 16.2.0. No third-party libraries
  or network connection are required at runtime.
- Start in the extracted project folder containing `build.bat`. Keep `data/`
  present and writable. Run only one instance against a data directory.

## Structure

| Path | Purpose |
| --- | --- |
| Student.*, Course.*, GradeRecord.*, GradeManager.* | Four core classes. See the [class diagram](docs/ClassDiagram.pdf). |
| Menu.*, Persistence.*, main.cpp | Interaction, file I/O and program entry point. |
| data/gradesystem.txt | Live file. Include a clean sample copy in the final offline package. |
| [demo/sample_gradesystem.txt](demo/sample_gradesystem.txt) | Reference sample with 3 students, 3 courses and 4 records. |
| tests/ | Member tests. A's file tests create isolated folders under tests/output/. |

## Build and run

Use the integrated project folder containing all seven application source files.
In PowerShell, run:

```powershell
.\build.bat
if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
```

### Prepare the sample

If the offline package already contains the clean sample at `data/gradesystem.txt`,
skip the copy step. A fresh Git checkout needs the following command before
first launch. For an existing installation, use a separate working copy so
the exercise cannot change your own records.

```powershell
if (!(Test-Path -LiteralPath .\data)) { New-Item -ItemType Directory -Path .\data | Out-Null }
if (Test-Path -Path '.\data\gradesystem.*') {
    throw 'Existing data found. Preserve it before restoring the sample.'
}
Copy-Item -LiteralPath .\demo\sample_gradesystem.txt -Destination .\data\gradesystem.txt
```

### Verify a restart

1. Run `.\GradeRecords.exe` from the project folder.
2. Check that startup loads 3 students, 3 courses and 4 grade records.
   If loading fails, check the working directory and sample before continuing.
3. Choose 4, then 1 and enter S001. Alice's CS101 grade should be 89.50
   (90 x 0.2 + 80 x 0.3 + 95 x 0.5). MA101 should be 90.50.
4. Enter 0 to return to the main menu. Choose 2 then 4, enter CS101, then
   30, 30 and 40, and confirm with Y. Return with 0 and repeat step 3.
   Alice's CS101 grade should change to 89.00 without re-entering scores.
5. Return to the main menu with 0. Choose 6 then 1 to save. After the success
   message, enter 0 to leave Save / Load Data, then 0 again to exit the program.
6. Run `.\GradeRecords.exe` again and repeat the search. CS101 should still be 89.00.

## Data format

The ordered markers are GRADE_RECORDS_V1, [STUDENTS], [COURSES],
[GRADE_RECORDS] and [END]. LF and CRLF line endings and empty lines are allowed.
Empty sections are valid. A blank file is invalid.

```text
studentId|name
courseId|courseName|credits|homeworkWeight|midtermWeight|finalWeight
studentId|courseId|homeworkScore|midtermScore|finalScore
```

IDs preserve leading zeros and allow ASCII letters, digits, hyphens and
underscores. Names exclude pipes and control characters. Each score is in
[0, 100]. Weights must each be in [0, 1] and sum to 1 within 0.000001.
Each student/course pair must be unique and refer to existing objects.
Totals and averages are computed on demand. A failed load leaves memory unchanged.

### Recovery after a failed save

- If a save fails, preserve unsaved changes before closing. Check directory
  permissions and locks. Avoid repeated saves over uncertain data.
- Stop file activity and copy all existing gradesystem.txt, gradesystem.tmp and
  gradesystem.bak files to a separate safe location. Keep the originals intact.
- Inspect each candidate for the version, complete sections, [END] and expected
  records. Validate copies as gradesystem.txt in a separate clean test folder.
  Choose the intended version before restoring a verified copy with the app closed.
- A leftover .bak blocks the next save. Even a successful save can leave a .bak
  when cleanup fails. Preserve and verify both versions before moving the backup
  out of the live folder. Never assume the backup is the newest file.
- Only the .txt file loads automatically. The program does not guarantee recovery
  after a crash or power loss.

## Testing

Run each build from the project root. A failed build must stop that test run.

### Team regression suite

Run `.\run_tests.bat` in PowerShell. Check that `$LASTEXITCODE` is 0.
The four steps cover 36 distinct automated cases (12 A, 9 B, 15 C).
Step 1 skips two TA12 rename checks. Step 2 reruns A's suite with both enabled.
Count each case once. TB10-TB12 add three separate CLI checks, bringing the
member total to 39. TI01-TI08 are separate system acceptance checks.
See the [test results](tests/TestResults.md) and [demo script](demo/DemoScript.md).

### Student and Course only (TA01-TA09)

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -I. -DA_ENTITIES_ONLY tests/test_A.cpp Student.cpp Course.cpp -o test_A.exe
if ($LASTEXITCODE -eq 0) { .\test_A.exe }
```

Expected output includes nine PASS lines. Tests cover construction, rejection
without state changes, credit boundaries and all-or-nothing weight updates.

### Member A file tests (TA10-TA12) and entity regression

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp -o test_A.exe
if ($LASTEXITCODE -eq 0) { .\test_A.exe }
```

TA10 checks round trips and replacement. TA11 checks failed loads against a
populated system. TA12 checks file locks, backups and cleanup. Report unexecuted
failure paths separately. The restart exercise above requires the full application.

For both rollback cases, use MinGW's linker wrapper to lock the temporary
file and, in the second case, the backup immediately before the real rename.
The default command skips these two checks.

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -I. -DA_RENAME_LOCK_TEST '-Wl,--wrap=rename' tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp -o test_A_locks.exe
if ($LASTEXITCODE -eq 0) { .\test_A_locks.exe }
```

## Team contributions

- A: Student, Course, Persistence, A tests, class diagram, sample and README.
- B: initial skeleton, GradeRecord, Menu, B tests, test report and demo script.
- C: GradeManager, main, C tests, build scripts, integration and final packaging.

## Limitations

The team runner does not test the final offline package. Verify the packaged
copy separately on Windows (TI08).
Git ignores the live file. When preparing a clean offline package, include a
copy of `demo/sample_gradesystem.txt` at `data/gradesystem.txt`.

## References

- Instructor's C++ Final Project brief, 6 December 2026.
- [Team assignment](docs/00_Team_Assignment.md) and [common specification](docs/04_Common_Development_Specification.md).
- The team used ChatGPT and Codex for planning, code generation, testing and documentation.
  Include the individual disclosures and external sources in `docs/AI_USAGE.md` in the submission package.
