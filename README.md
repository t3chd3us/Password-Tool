# Password Tool

A console C++ program for password work.

## Features

- Check password strength (5 rules) and check against the top-100 common passwords
- Generate random passwords of length 8 to 32
- Save generated passwords in Base64 and show them later

## Project structure

- `Rule` (abstract base class) with derived classes `LengthRule`, `LowerRule`, `UpperRule`, `DigitRule`, `SymbolRule`
- `PasswordChecker` uses the rules through polymorphism
- `CommonPasswords` checks the password against `top100.txt`
- `Base64` encodes and decodes text
- `PasswordGenerator` creates random passwords
- `PasswordStorage` saves and reads passwords from a file
- `PasswordTool` runs the menu

## Build and run

1. Open the project in Visual Studio 2022 (Desktop development with C++).
2. Keep `top100.txt` in the project folder.
3. Build and run (Ctrl+F5).

## Note

Base64 is encoding, not encryption. This project is for learning purposes.
