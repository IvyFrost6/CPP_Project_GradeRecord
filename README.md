# Grade Records Management System

## Overview

An offline Windows command-line application for maintaining students, courses and
assessment scores. All example records are fictional.

**Integration draft | V1.2-D0.** Member A verified the build and restart steps
in an isolated checkout combining A's WP2 files with B's a46bb93 and C's 3ed1c0b.
Use all three members' sources for the full build and persistence tests.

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
- Member A tested the entity suite with g++ 16.2.0. No third-party libraries
  or network connection are required at runtime.
- Start in the repository root, the folder containing build.bat. Keep data/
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

On an integrated checkout with all seven application source files, run:

```powershell
.\build.bat
if ($LASTEXITCODE -eq 0) { .\GradeRecords.exe }
```

### Try the example and verify a restart

1. Close the program. For a fresh checkout, copy the example using the guarded
   command below. If any live, temporary or backup file exists, preserve it first
   and use a separate clean working copy for the demo.
2. Start the program. It attempts to read data/gradesystem.txt automatically.
3. Choose 4, then 1 and enter S001. Alice's CS101 grade should be 89.50
   (90 x 0.2 + 80 x 0.3 + 95 x 0.5). MA101 should be 90.50.
4. Change CS101 weights to 30, 30, 40. Search again. Alice's CS101 grade
   should change to 89.00 without re-entering scores.
5. Choose 6 then 1 to save. Check for success, exit with 0, start the program
   again and repeat the search. The expected CS101 grade is still 89.00.

```powershell
if (Test-Path -Path '.\data\gradesystem.*') {
    throw 'Existing data found. Preserve it before restoring the sample.'
}
Copy-Item -LiteralPath .\demo\sample_gradesystem.txt -Destination .\data\gradesystem.txt
```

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

### Student and Course only (TA01-TA09)

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -I. -DA_ENTITIES_ONLY tests/test_A.cpp Student.cpp Course.cpp -o test_A.exe
if ($LASTEXITCODE -eq 0) { .\test_A.exe }
```

Expected output includes nine PASS lines. Tests cover construction, rejection
without state changes, credit boundaries and all-or-nothing weight updates.

### Full A suite after integration (TA01-TA12)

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

This draft awaits C's final team test commands and the final test report.
The live file is ignored by Git and must be
included separately when packaging the offline submission.

## References

- Instructor's C++ Final Project brief, 6 December 2026.
- [Team assignment](docs/00_Team_Assignment.md) and [common specification](docs/04_Common_Development_Specification.md).
- AI assistance and external sources: AI_USAGE.md (team record pending).
