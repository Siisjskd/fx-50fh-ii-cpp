# FX-50FH II C++ Calculator Prototype

A native Windows calculator prototype based on the behavior and layout of the FX-50FH II. Developed by [@Siisjskd](https://github.com/Siisjskd) with assistance from OpenAI Codex, building on the work of [throwingogo-hub/fx-50fh-ii](https://github.com/throwingogo-hub/fx-50fh-ii).

**[Download the Windows preview (v0.2.1)](https://github.com/Siisjskd/fx-50fh-ii-cpp/releases/tag/v0.2.1)** · [Source and build instructions](#build-on-windows) · [中文簡介](#中文簡介)

**This project is incomplete.** Program mode, non-linear regression, and some functions and edge cases are not implemented. It has not been fully checked against a physical calculator; do not rely on it for important calculations or exams.

<img src="screenshot.png" alt="Actual Windows calculator prototype window" width="280">

## Try it on Windows

1. Download `fx-50fh-ii-cpp-v0.2.1-windows.zip` from the [release page](https://github.com/Siisjskd/fx-50fh-ii-cpp/releases/tag/v0.2.1).
2. Extract the ZIP and open `calculator.exe`. Keep `face.png` in the same folder.
3. Use the on-screen keys or the computer keyboard. For example, enter `100 / 7` and press `Enter`.

The release is a preview and may produce incorrect results. Please report reproducible problems using the [issue tracker](https://github.com/Siisjskd/fx-50fh-ii-cpp/issues).

## Features and current status

Current features include ordinary and scientific arithmetic, partial complex and base-n modes, partial single-variable statistics, linear regression, variables and constants, and 23 built-in formulas. See the source and tests for the actual implementation and its limitations.

In ordinary mode, use `a b/c` to enter fractions and mixed fractions. Exact rational results that fit the ten-cell fraction display are shown as fractions. For supported results, `a b/c` toggles fraction/decimal and `SHIFT` + `a b/c` toggles mixed/improper form. When exact tracking is unavailable, the calculator may offer a close simple fraction; some results cannot be converted within the display limit.

Non-integer results display up to ten decimal places where practical, without unnecessary trailing zeroes. The result font scales to fit the screen; very large and very small numbers use scientific notation.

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

## 中文簡介

這是一個參考 FX-50FH II 的 Windows 原生 C++ 計算器原型，由 @Siisjskd 與 OpenAI Codex 協作開發，並參考上方連結的開源項目。

從 [發布頁下載 Windows 預覽版](https://github.com/Siisjskd/fx-50fh-ii-cpp/releases/tag/v0.2.1)，解壓後執行 `calculator.exe`，並保持 `face.png` 在同一資料夾。專案仍在開發，功能尚未完成，亦不能保證與實體機一致。
