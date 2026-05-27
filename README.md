# Simple To-Do App

A desktop to-do list application built with C++ and Qt 6.

## Features
- Add tasks
- Mark tasks as complete
- Delete tasks
- Tasks persist between sessions via JSON

## Build Instructions
1. Install Qt 6
2. Run `qmake todo-qt.pro`
3. Run `mingw32-make`
4. Run `windeployqt .\release\todo-qt.exe`
5. Launch `.\release\todo-qt.exe`

## Tech Stack
- C++
- Qt 6.11
- JSON for storage