# Power_PU_Huck_OS_App
Port Max Power App (port_max_power.bin) for Huck-OS

This repository contains the native ARM Thumb-2 (HBIN ABI v1) hub application source code (port_max_power_bin.c) and a GitHub Actions workflow that builds port_max_power.bin without compiling the full firmware.

Controls on SPIKE Prime Hub

Left / Right buttons: Cycle the selected port number (1–6) displayed on the 5x5 LED matrix while in selection mode.

Center button (short click): Enable full power on the selected port (status LED turns red); clicking again toggles power off.

Center button (hold for 2000 ms): Turn off port power and return to the port selection menu (status LED returns to violet).

Building with GitHub Actions

Place the workflow file in .github/workflows/build-port-max-power-bin.yml.

Ensure huck.h is available in your repository (or let the workflow generate a minimal huck.h header during the build step).

Push to main or master, or trigger the workflow manually from the Actions tab.

Download port_max_power.bin from the port-max-power-bin build artifact.

Installing on the Hub (SLOT2–SLOT5)

Boot your SPIKE Prime Hub into Huck-OS idle mode (white light) and press Left + Right together to mount the HUCK-OS USB disk.

Copy port_max_power.bin into SLOT2, SLOT3, SLOT4, or SLOT5 (SLOT1 is reserved for USB HID keyboard scripts).

Exit disk mode (press Center or Left + Right again, or eject the drive).

Select the slot using Left / Right and press Center to run port_max_power.bin
