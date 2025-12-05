# Multithreaded Pattern Search 

This project was developed as part of the Operating Systems course at Berlin School of Economics and Law
(Winter Semester 2025/26).


## 🪟 **Setup Guide**

### 📋 **Prerequisites**

### **For Windows Users Only**
### **1. Install MinGW (GCC Compiler)**

1. **Download MinGW:**
    - Go to: https://sourceforge.net/projects/mingw/
    - Download `mingw-get-setup.exe`

2. **Run the Installer:**
    - Execute the downloaded file
    - Click "Install"
    - Choose installation directory (default: `C:\MinGW`)
    - Click "Continue"

3. **Select Packages:**
    - The MinGW Installation Manager will open
    - Check these packages:
        - ✅ `mingw32-base-bin`
        - ✅ `mingw32-gcc-g++-bin`
        - ✅ `mingw32-pthreads-w32`**->(VERY IMPORTANT for threading!)**
    - Go to **Installation → Apply Changes**
    - Wait for installation to complete

4. **Add MinGW to System PATH:**
    - Right-click **This PC** → **Properties**
    - Click **Advanced system settings**
    - Click **Environment Variables**
    - Under **System variables**, find **Path**
    - Click **Edit**
    - Click **New**
    - Add: `C:\MinGW\bin`
    - Click **OK** on all windows

5. **Verify Installation:**
   Open Command Prompt (Win + R, type `cmd`, press Enter):
   ```cmd
   gcc --version
   ```
   You should see something like:
   ```
   gcc (MinGW.org GCC-X.X.X) ...
   ```
---
### For macOS Users Only

1. Install Xcode Command Line Tools
macOS comes with GCC (via Clang), but you need to install the Command Line Tools or CLion as IDE:

   - Optional:
     - Open Terminal (⌘ + Space, type "Terminal")
     - Install Command Line Tools:
        ```bash   
          xcode-select --install
        ```
     - A popup will appear, click "Install"
     - Wait for installation to complete

2. Verify Installation:

```bash   
  gcc --version
```
You should see something like:
```bash   
  Apple clang version 14.x.x ...
```

---

### 📁 **2. Project Structure**

1. **Keep all these:**
    - `os.c`
    - `os.h`
    - `sched.c`
    - `inifini.c`
    - `progs.c`
    - `makefile`
    - `ToSearch/

⚠️ Important: About CMakeLists.txt

| Platform  | Action                                                                 |
|-----------|------------------------------------------------------------------------|
| `Windows` | **Delete CMakeLists.txt** - The makefile works directly with GCC       |
| `macOS`   | **Keep CMakeLists.txt** - Useful if you're using CLion or prefer CMake |

---

### 🚀 **3. Building and Running the Program**
**Windows**
```cmd
mingw32-make
mingw32-make run
mingw32-make clean
```

**macOS**

```cmd
make
make run
make clean
```
---

## 📝 **Quick Reference - Common Commands**
**Windows Commands**

## Windows Commands

| Command                  | What it does                       |
|--------------------------|------------------------------------|
| `mingw32-make`           | Compile the program                |
| `mingw32-make run`       | Compile and run                    |
| `mingw32-make clean`     | Delete compiled files and logs     |
| `search.exe`             | Run the program directly           |
| `dir`                    | List files in current directory    |
| `dir logs`               | List log files                     |
| `cd ToSearch`            | Change to the *ToSearch* directory |
| `type file1.txt`         | View contents of a file            |
| `type logs\thread_1.log` | View a log file                    |

**macOS Commands**

| Command                 | What it does                       |
|-------------------------|------------------------------------|
| `make`                  | Compile the program                |
| `make run`              | Compile and run                    |
| `make clean`            | Delete compiled files and logs     |
| `./search`              | Run the program directly           |
| `ls`                    | List files in current directory    |
| `ls logs/`              | List log files                     |
| `cd ToSearch`           | Change to the *ToSearch* directory |
| `cat file1.txt`         | View contents of a file            |
| `cat logs/thread_1.log` | View a log file                    |

---



## **For Both Platforms**

After successful run, you will have:

```
project/
├── search (or search.exe on Windows)
├── obj/
│   └── *.o files
├── logs/
│   ├── thread_1.log
│   ├── thread_2.log
│   └── ...
└── ToSearch/
    └── *.txt files
```
