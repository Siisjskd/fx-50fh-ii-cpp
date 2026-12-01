# FX-50FH II C++ Calculator Prototype

A native Windows calculator prototype based on the behavior and layout of the FX-50FH II. Developed by [@Siisjskd](https://github.com/Siisjskd) with assistance from OpenAI Codex, building on the work of [throwingogo-hub/fx-50fh-ii](https://github.com/throwingogo-hub/fx-50fh-ii).

**This project is incomplete.** Program mode, non-linear regression, and some functions and edge cases are not implemented. It has not been fully checked against a physical calculator; do not rely on it for important calculations or exams.

Current features include ordinary and scientific arithmetic, partial complex and base-n modes, partial single-variable statistics, linear regression, variables and constants, and 23 built-in formulas. See the source and tests for the actual implementation and its limitations.

In ordinary mode, use `a b/c` to enter fractions and mixed fractions. Exact rational results that fit the ten-cell fraction display are shown as fractions; longer or unsupported exact representations fall back to decimal. For supported results, `a b/c` toggles fraction/decimal and `SHIFT` + `a b/c` toggles mixed/improper form. Some complex expressions do not yet retain exact fraction representations.

Non-integer results display ten decimal places where practical. The result font scales to fit the screen; very large and very small numbers use scientific notation.

The REPLAY pad moves the editing cursor left or right and browses previous calculations up or down in COMP, CMPLX, and BASE modes. The computer arrow keys work as well. The LCD uses a dot-matrix input line and segmented result digits; these are an approximation of the physical display.

For linear regression: select `MODE` → `5` → `1` (Lin), enter each pair as `x , y` followed by `M+`, then use `SHIFT` → `2` → `1` (VAR) and the right arrow to navigate to coefficients `a`, `b`, and `r`.

## Build on Windows

Install Visual Studio 2022 C++ Build Tools, open an **x64 Native Tools Command Prompt**, and run in this folder:

```bat
build.cmd
```

The build script compiles the Windows icon resource and embeds it in the executable. Run `calculator.exe` with `face.png` in the same directory. No browser or web server is required.

To build and run the current core tests:

```bat
cl /EHsc /std:c++17 /utf-8 test.cpp /Fe:core-test.exe
core-test.exe
```

## Credits and license

The upstream project's MIT license and copyright notice are preserved in [LICENSE](LICENSE). Its behavior and formula definitions informed this C++ implementation. The calculator artwork and CASIO names are not covered by that upstream source-code license; CASIO and the product names are trademarks of their respective owner. This is an independent, unofficial project.

---

这是一个 Windows 原生 C++ 计算器原型，由 @Siisjskd 与 OpenAI Codex 协作开发，参考了上方链接的开源项目。功能尚未完成，不能保证与实体机一致。编译和测试命令见上文。
