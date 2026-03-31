# Doxygen Documentation

This folder contains everything needed to generate HTML documentation for the SimpleGFX library.

## Prerequisites

**Install Doxygen** (required - works on Windows, Linux, macOS):

**Windows:**
- Download installer: [doxygen.nl/download.html](https://www.doxygen.nl/download.html)
- Or use winget: `winget install Doxygen.Doxygen`
- Or use Chocolatey: `choco install doxygen`

**Linux:**
```bash
sudo apt-get install doxygen      # Ubuntu/Debian
sudo dnf install doxygen          # Fedora
sudo pacman -S doxygen            # Arch
```

**macOS:**
```bash
brew install doxygen
```

## Quick Start

### 1. Setup (First Time Only)

Download the Doxygen Awesome CSS theme:

**Linux/Mac:**
```bash
cd doxygen
bash setup-doxygen.sh
```

**Windows (Command Prompt or PowerShell):**
```cmd
cd doxygen
mkdir css
curl -sL https://raw.githubusercontent.com/jothepro/doxygen-awesome-css/main/doxygen-awesome.css -o css/doxygen-awesome.css
curl -sL https://raw.githubusercontent.com/jothepro/doxygen-awesome-css/main/doxygen-awesome-sidebar-only.css -o css/doxygen-awesome-sidebar-only.css
```
Note: curl is built into Windows 10+ and Windows 11

### 2. Generate Documentation

From the **project root** directory:

**Linux/Mac:**
```bash
doxygen doxygen/Doxyfile
```

**Windows:**
```cmd
doxygen doxygen/Doxyfile
```

This creates documentation in `docs/html/` folder.

### 3. View Documentation

**Linux:**
```bash
xdg-open docs/html/index.html
```

**Mac:**
```bash
open docs/html/index.html
```

**Windows:**
```cmd
start docs\html\index.html
```

## Files

- **Doxyfile** - Doxygen configuration file
- **setup-doxygen.sh** - Script to download CSS theme
- **css/** - Modern CSS theme files (auto-downloaded)

## Theme

Uses [doxygen-awesome-css](https://github.com/jothepro/doxygen-awesome-css) for a modern, clean documentation appearance.
