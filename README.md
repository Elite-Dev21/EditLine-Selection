# EditLine Text Selection & Unicode Clipboard (`ENABLE_EDITLINE_SELECTION`)

![Metin2](https://img.shields.io/badge/Metin2-Client-gold.svg)
![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)
![C++](https://img.shields.io/badge/C++-20-brightgreen.svg)
![Python](https://img.shields.io/badge/Python-2.7-yellow.svg)

A clean, self-contained **EditLine Text Selection & Unicode Clipboard** system for clients.

---

## Features Overview

- **`Ctrl+A`** — Select all text.
- **`Ctrl+C`** — Copy selection (Unicode, blocked on password fields).
- **`Ctrl+X`** — Cut selection (Unicode, blocked on password fields).
- **`Ctrl+V`** — Paste (Unicode with ANSI fallback, replaces selection).
- **`Shift+Left` / `Shift+Right`** — Extend selection character by character.
- **`Shift+Home` / `Shift+End`** — Select from cursor to start / end.
- **`Left` / `Right`** — Collapse selection to its left / right edge.
- **`Backspace` / `Delete` / Typing** — Delete or replace selected text.
- **Click / `Shift+Click` / Drag** — Place caret or select text with mouse.
- **Double-Click** — Select all text.

---

## Prerequisites

- **C++20** client compiler (`std::clamp` in `<algorithm>`).
---

Created and released by **Elite**.  

- **Website:** https://samaservice.store/
- **Discord Community:** https://discord.gg/vECN6u9Ahj
- **Discord Contact:** `dev_elite`
