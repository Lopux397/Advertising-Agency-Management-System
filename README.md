# Advertising Agency Management System

A desktop application for managing an advertising agency's clients, specialists, campaigns, projects and daily work.

## Features

- Client and specialist management.
- Advertising campaigns, budgets and expenses.
- Project and service management with readiness checks.
- Task assignment, status tracking, comments and time entries.
- Role-based user accounts and password hashing.
- Workload reports, notifications and audit history.
- Smart Project Intelligence: project risk analysis, assignment suggestions and scenario simulation.
- CSV export of reports.

## Technologies

- C++23
- Qt 6 (Core, Widgets, Network)
- CMake

## Requirements

- A C++23-compatible compiler.
- CMake 3.16 or newer.
- Qt 6 with the Core, Widgets and Network modules.

## Build and Run

### Qt Creator

1. Install Qt 6 and a matching compiler kit (MinGW or MSVC).
2. Open the project's `CMakeLists.txt` in Qt Creator.
3. Select the Qt kit and let CMake configure the project.
4. Build and run `Advertising-Agency-Management-System`.

### Command Line

Make sure CMake can find your Qt 6 installation, for example by setting `CMAKE_PREFIX_PATH` to the Qt kit directory. Then run:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="<path-to-Qt-kit>"
cmake --build build --config Release
```

## First Launch

On the first start, the application prompts you to create the initial administrator account. Application data is stored locally in `data/agency.txt`; logs are written to `logs/`.
