# Student Burnout & Focus Analyzer

A console-based C++ application that analyzes a student's daily routine and academic profile to estimate a **Focus Score** and a **Burnout / Default Risk Score**, then gives personalized, actionable recommendations. Built as an Object-Oriented Programming semester project.

---

## Overview

Students often miss the early warning signs of burnout: poor sleep, skipped meals, long study sessions without breaks, and piling assignments. This tool takes a quick daily check-in, scores the student's current state, and explains exactly what to change and how many points each change is worth.

**What it produces**

- A **Focus Level** out of 100
- A **Risk of Defaulting** percentage with a severity band (Safe / Low / Moderate / High / Very High)
- A list of targeted improvement steps based on the student's actual inputs
- A **Final Verdict** (On Track / At Risk / Heading Towards Default)
- A persistent daily log saved to `student_logs.txt`

---

## Features

- **Validated input handling**: numeric inputs are range-checked and re-prompted on invalid or out-of-range entries (for example, CGPA must be between 0.0 and 4.0).
- **Weighted focus scoring** across study hours, previous-day consistency, sleep, meals, physical activity, session length, and stress.
- **Multi-factor risk model** that also accounts for attendance, CGPA, semester pressure, pending assignments, and days left before exams.
- **Personalized recommendations** that only appear for the areas that need work.
- **Animated progress bar** while the score is calculated.
- **Daily log persistence**: each run appends a timestamp-free, human-readable entry to a text file.
- **Best/worst day comparison** using overloaded `>` and `<` operators on `DailyLog` objects.

---

## OOP Concepts Demonstrated

| Concept | Where it is used |
|---|---|
| **Encapsulation** | Private data members with `const` getters in `MentalHealth`, `DailyLog`, `BurnOutCalculator` |
| **Inheritance** | `Academic` extends `Student` |
| **Polymorphism** | Virtual `displayStudent()` overridden in `Academic` |
| **Composition** | `DailyLog` *has a* `MentalHealth` object |
| **Operator overloading** | `operator>` and `operator<` compare days by focus level |
| **Friend function** | `suggestion` declared as a friend of `DailyLog` |
| **Exception handling** | `try / catch` with `runtime_error` for invalid subject counts |
| **File handling** | `ofstream` / `ifstream` for saving and reading logs |
| **Dynamic memory** | Heap-allocated objects with explicit `delete` cleanup |

---

## Class Design

```
Student (base)
  └── Academic              // assignments, quizzes, subjects, credit hours, attendance

MentalHealth                // stress level, motivation
  └── composed inside → DailyLog   // daily habits + focus score + file output

BurnOutCalculator           // risk score, recommendations, final verdict
```

---

## How the Scoring Works

### Focus Level (0 to 100, capped)

| Factor | Points |
|---|---|
| Study today | 25 (6+ hrs), 16 (4 to 6 hrs), 7 (less) |
| Study yesterday | 20 (6+ hrs), 10 (4 to 6 hrs) |
| Sleep | 22 (8+ hrs), 12 (6 to 7 hrs), 3 (less) |
| Meals | 15 (3+), 10 (2) |
| Physical activity | 10 |
| Single-sitting study | 10 (2 hrs or less), 5 (up to 4 hrs) |
| Stress | 10 (3 or lower), 5 (4 to 6) |

### Risk Score (0 to 100%, capped)

Risk points are added for: low study hours, inconsistent study, under-sleeping, 2+ pending assignments, skipped meals, exams under 20 / 10 days away, long single sittings, high stress (above 7), attendance below 75%, low CGPA (semester 2 and above), and higher-semester pressure.

| Risk | Band |
|---|---|
| 0 to 19% | Safe |
| 20 to 39% | Low |
| 40 to 59% | Moderate |
| 60 to 79% | High |
| 80 to 100% | Very High |

---

## Getting Started

### Prerequisites

- A C++ compiler with C++11 support or later (for example, MinGW g++)
- **Windows** (the program uses `<windows.h>` for the `Sleep()` animation)

### Build

```bash
g++ project.cpp -o project.exe
```

### Run

```bash
.\project.exe
```

---

## Usage

The program walks through three input sections:

1. **Student profile**: name, program, semester (1 to 8), age, CGPA
2. **Daily routine**: study hours (today and yesterday), longest sitting, sleep, meals, pending assignments, days left for exams, stress level, physical activity, motivation
3. **Academic info**: subjects, credit hours, weekly assignments and quizzes, attendance percentage

It then prints a summary, the burnout analysis, tailored recommendations, and a final verdict, and appends the day's entry to `student_logs.txt`.

### Sample Run

Input: Semester 5, CGPA 3.5, 3 hrs studied today, 5 hrs yesterday, 7 hrs sleep, 2 meals, 2 pending assignments, 30 days to exams, stress 5/10, 95% attendance.

```
Your Current Focus on Study : 54 / 100
Your Focus on Study is Very Low
Your Risk of Defaulting : 55%
Default Risk : MODERATE   Needs Improvement.
```

### Log File Format

```
Study Today: 3 hours
Study Yesterday: 5 hours
Sitting Study: 1 hours
Physical Activity: No
Sleep Hours: 7 hours
Meals Taken: 2 meals
Pending Assignments: 2
Days Left For Exam: 30 days
Stress Level: 5/10
Unmotivated: Yes
---
```

---

## Project Structure

```
Semester Project/
├── project.cpp        # Full source code
├── student_logs.txt   # Generated daily logs (created on first run)
└── README.md
```

---

## Known Limitations & Roadmap

- [ ] Make the weekly log viewer (`displayWeeklyLogs`) read the current labeled log format and call it from `main`
- [ ] Cross-platform animation (replace `Sleep()` with `std::this_thread::sleep_for`)
- [ ] Add dates to log entries and trend tracking over time
- [ ] Use smart pointers instead of raw `new` / `delete`
- [ ] Validate yes/no inputs the same way as numeric inputs
- [ ] Move scoring weights into a configuration file
- [ ] Add unit tests for the scoring functions

---

## Disclaimer

This tool is an educational project. Its scores are heuristic estimates and are **not** a medical or psychological assessment. If you are struggling with stress or your mental health, please reach out to a counselor or a trusted person.

---

## Author

**Anas Afridi**
BSCS, Pak-Austria Fachhochschule: Institute of Applied Sciences and Technology
[LinkedIn](https://www.linkedin.com/in/anas-afridi-2a411929b/) | [GitHub](AnasAfridi01) | aanasafridi01@gmail.com
