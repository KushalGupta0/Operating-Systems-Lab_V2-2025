# 📚 Operating Systems Lab — CodeTantra (NIET)

This repository contains C solutions for the Operating Systems lab assignments used in the CodeTantra platform (NIET). The solutions are organized by lab number and problem file. Use these as study/reference material — understand the code before using it.

---

## 📋 Notice

- ✅ This repo contains solutions for Lab 4, Lab 5 and Lab 6 (see `Lab 4/`, `Lab 5/`, `Lab 6/`).
- ⚠️ Solutions are intended as references for learning; do not submit without understanding and adapting them to your assignment rules.

---

## 🗂 Repository structure (top-level)

- `Lab 4/` — files: `1_1_1.c`, `1_1_2.c`, `1_1_3.c`
- `Lab 5/` — files: `2_1_1.c`, `2_1_2.c`, `2_1_3.c`
- `Lab 6/` — many problem files (`3_1_1.c`, `3_1_2.c`, ..., `3_1_20.c`)

If you add new solutions, keep them in the appropriate `Lab X/` folder and use clear file names.

---

## 📝 Notes

- The solutions are arranged by lab and problem number to match the CodeTantra problem set.
- If a file contains helper code or multiple solutions, add a short comment header explaining inputs/outputs and usage.

---

## 🛠 How to compile & run (Windows / cmd.exe)

Install a C compiler like MinGW (provides `gcc`) or use WSL. From a `cmd.exe` prompt you can compile and run a single C file like this:

```bat
gcc "Lab 6\3_1_20.c" -o "Lab 6\3_1_20.exe"
"Lab 6\3_1_20.exe"
```

Replace the path and filename as needed. For compilation warnings, consider adding `-Wall`:

```bat
gcc -Wall "Lab 6\3_1_20.c" -o "Lab 6\3_1_20.exe"
```

For multiple-source projects, compile all needed `.c` files together or create a small Makefile / build script.

---

## ✅ How to contribute

- Add missing solutions under the correct `Lab X/` folder.
- Keep code style consistent and include comments explaining non-trivial logic.
- If you improve or refactor a solution, include a short note at the top of the file describing the change.

---

## 📚 About

This repository is a study/reference collection of lab solutions for Operating Systems problems provided through CodeTantra at NIET. Use responsibly for learning.

---

If you'd like, I can also:

- add a small script to compile all `.c` files in a chosen lab folder,
- generate a table of contents listing every file automatically,
- or add comments/headers to each C file describing inputs/outputs.

Happy studying! 🎯
