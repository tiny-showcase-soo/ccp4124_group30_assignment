# CCP4124 Group 30 — University Management System

A menu-driven C++ console application for managing **programs, subjects, lecturers, faculties, and students** — with add, edit, delete, and display operations for each entity, input validation, and dynamic memory management.

**Live site (WebAssembly):** https://tiny-showcase-soo.github.io/ccp4124_group30_assignment/

## Features

- Main menu over five entities: Program, Subject, Lecturer, Faculty, Student
- Sub-menu per entity: **Add / Edit / Delete / Display**
- Input validation with user feedback on invalid selections
- Dynamically allocated objects, cleaned up on exit
- Runs natively in the console **or** in the browser via Emscripten + xterm-pty

## Project Structure

```
ccp4124_group30_assignment/
├── Group30.cpp             # Entry point: menu loop
├── program/                # Program entity
├── subject/                # Subject entity
├── lecturer/               # Lecturer entity
├── faculty/                # Faculty entity
├── student/                # Student entity
├── person/                 # Shared person.hpp base
├── utils/                  # Shared helpers
├── web/index.html          # Browser shell (xterm)
├── build.sh                # WebAssembly build script
├── Group30.pdf             # Assignment report
└── .github/workflows/deploy-pages.yml
```

## Build & Run

### Native (console)

```sh
g++ Group30.cpp \
  program/program.cpp subject/subject.cpp lecturer/lecturer.cpp \
  faculty/faculty.cpp student/student.cpp utils/utils.cpp \
  -o Group30
./Group30
```

### Web (WebAssembly)

Requires the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html):

```sh
./build.sh        # produces dist/ (Group30.mjs + web/index.html)
```

The build uses `em++` with `-sASYNCIFY`, a forced filesystem, and the `xterm-pty` JS library so the console UI runs in the browser.

## Deployment

`.github/workflows/deploy-pages.yml` runs `build.sh` with `emscripten-core/setup-emsdk` on every push to `main` and publishes `dist/` to **GitHub Pages**.
