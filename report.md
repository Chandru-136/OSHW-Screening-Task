# OSHW Screening Task Report

**Name:** Chandru E
**Date:** November 23, 2025
**Topic:** ESP32 Simulation using QEMU and ESP-IDF

---

## 1. System Information
* **Operating System:** Ubuntu Linux (24.04 LTS)
* **QEMU Version:** Espressif QEMU fork (built from source for `xtensa-softmmu`)
* **ESP-IDF Version:** v5.1
* **Target Chip:** ESP32

---

## 2. Setup Steps
To establish the environment, I executed the following:

1.  **Dependencies:** Installed `git`, `python3`, `cmake`, `ninja-build` and `libgcrypt20-dev`.
2.  **Toolchain:** Cloned ESP-IDF v5.1 and ran `./install.sh esp32` to set up the cross-compiler.
3.  **Emulator:** Cloned the Espressif QEMU fork, configured it with `./configure --target-list=xtensa-softmmu --enable-debug --enable-slirp`, and compiled it using `make`.
4.  **Environment:** Created an alias `esp32` to load the export scripts automatically.

---

## 3. Challenges & Fixes
I encountered and resolved the following specific issues:

**Issue 1: Build Failure (Missing Library)**
* **Error:** `fatal error: gcrypt.h: No such file or directory`.
* **Fix:** I installed the missing library using `sudo apt-get install libgcrypt20-dev`. I then cleaned the build (`make distclean`) and re-configured QEMU to ensure the encryption module was detected.

**Issue 2: Flash Image Size Error**
* **Error:** QEMU failed with `Error: only 2, 4, 8, 16 MB flash images are supported`.
* **Fix:** The merged binary was too small (approx 0.24MB). I used the command `truncate -s 4M flash_image.bin` to pad the file size to exactly 4MB to match physical hardware specs.

**Issue 3: Temperature Sensor Driver Incompatibility**
* **Error:** The standard `temp_sensor` example failed to build because the driver code was incompatible with the default ESP32 target.
* **Fix:** I replaced the driver code with a custom C simulation. I used `esp_random()` to generate realistic random temperature fluctuations (around 25°C) and printed them to the UART console.

---

## 4. Demonstration Screenshots

### Task 1: GPIO Blink Simulation
I modified the blink delay to **10ms** to demonstrate high-frequency control.
![Blink Output](blink_output.png)

### Task 2: Temperature Sensor Simulation
I implemented a simulated sensor driver. The output below shows the random temperature generation.
![Temperature Output](temp_output.png)

---

## 5. Reflection: Automated Code Evaluation on Yaksh
This QEMU setup is ideal for automated grading platforms like Yaksh because:
1.  **Headless Execution:** It runs with `-nographic`, allowing servers to execute code without a monitor.
2.  **Log-Based Grading:** The grading script can capture the text logs (stdout). For the Blink task, it can verify the timing between "LED ON" messages.
3.  **Isolation:** If a student's code crashes the virtual chip, it does not affect the main server.
