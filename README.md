# threemouse

threemouse is a DIY SpaceMouse-style 6DOF input device built around magnetic sensors, custom PCB hardware, and ESP32-S3 firmware.  
The hardware side (CAD, PCB, and manufacturing exports) is largely in place, while the firmware is currently a proof-of-concept scaffold with the core motion transform logic implemented.

![Top view of threemouse PCB and case concept](media/Screenshot%202026-04-21%20160914.png)
![Alternate view of threemouse hardware](media/Screenshot%202026-04-21%20143542.png)

## Current Status

### ✅ Done
- Custom PCB and schematic in KiCad (`/PCB`)
- Manufacturing outputs exported (`/PCB/production`)
- CAD files for body/case (`/CAD`)
- ESP-IDF + TinyUSB firmware project skeleton (`/firmware`)
- Motion transform pipeline for translation/rotation math (`MotionController.c`)

### 🚧 In Progress
- Real sensor read path through the TCA9544A + TLE493D chain
- Final HID report format and host-side compatibility tuning
- Integration of display, LED ring, and haptic motor behavior in firmware

### ❌ Not Done Yet
- Full calibration workflow and persistent calibration storage
- Production-ready input smoothing/filtering and tuning
- End-to-end tested host integration profile

## Hardware Overview

Key hardware blocks currently present in the PCB design/BOM:

- **MCU:** Seeed **XIAO ESP32-S3 DIP** (`U1`)
- **I2C multiplexer:** **TCA9544A** (`U2`)
- **Magnetic sensors:** **4× TLE493DA2B6HTSA1** (`U3-U6`)
- **Regulator:** **AP2112K-3.3** (`U7`)
- **I/O connectors:** Display (`J1`), LED Ring (`J2`), Haptic Motor (`J3`)
- **User input connectors:** Radial switch (`SW1`), Menu switch (`SW2`)

Full manufacturing/export files are in:
- `/PCB/production/threemouse.zip`
- `/PCB/production/bom.csv`
- `/PCB/production/positions.csv`

## Firmware Overview

The firmware is an ESP-IDF project in `/firmware` that uses TinyUSB HID.

Implemented now:
- I2C master init and button GPIO init in `/firmware/main/main.c`
- Motion math (`Tx/Ty/Tz` and `Rx/Ry/Rz`) with deadzone/gain mapping in `/firmware/main/MotionController.c`
- TinyUSB project wiring and HID report descriptor scaffold

Current limitations:
- Sensor reads are still TODO placeholders in `main.c`
- HID report send path is scaffolded but not fully implemented
- Display/LED/haptic logic is not yet connected in firmware

## Pin / Signal Map

From firmware and schematic labels:

### Known MCU GPIO assignments (from firmware)
- `GPIO5` → I2C SDA (`I2C_MASTER_SDA_IO`)
- `GPIO6` → I2C SCL (`I2C_MASTER_SCL_IO`)
- `GPIO4` → Radial button input (`BUTTON_RADIAL`)
- `GPIO43` → Menu button input (`BUTTON_MENU`)

### Schematic signal nets (from KiCad)
- Sensor bus: `TCA_SCL`, `TCA_SDA`
- Display signals: `DISP_SCL`, `DISP_SDA`, `DISP_DC`, `DISP_CS`, `DISP_RST`
- LED: `LED_DATA`
- Haptics: `HAPTIC`
- Buttons: `RADIAL_SW`, `MENU_SW`
- Power rails: `5V`, `3V3`, `GND`

## Build & Flash Firmware (ESP-IDF)

Prerequisites:
- ESP-IDF installed and exported in your shell environment
- USB access to the ESP32-S3 board

From `/firmware`:

```bash
idf.py set-target esp32s3
idf.py build
idf.py -p <PORT> flash monitor
```

Expected early monitor output includes:

```text
Initializing SpaceMouse Proof of Concept...
```

## Manufacturing / Assembly

PCB production artifacts:
- `threemouse.zip`: fabrication archive for board manufacturer
- `bom.csv`: component list for sourcing/assembly
- `positions.csv`: pick-and-place coordinates/rotations

Suggested high-level assembly flow:
1. Order/fabricate PCB from `threemouse.zip`
2. Populate board components (starting with power + MCU + mux + sensors)
3. Wire/connect display, LED ring, haptic motor, and switches
4. Install assembled electronics into printed case from `/CAD`
5. Flash firmware and verify basic USB enumeration + serial logs

## Repository Structure

- `/firmware` - ESP-IDF firmware project (TinyUSB + motion pipeline scaffold)
- `/PCB` - KiCad project files (schematic, PCB, STEP, fabrication outputs)
- `/CAD` - 3D CAD source and mesh exports for the enclosure
- `/media` - project screenshots/images

## Roadmap / Next Steps

- Implement live sensor polling via TCA9544A + TLE493D stack
- Finalize HID descriptor/report format for strong app compatibility
- Add display UI state and status rendering
- Add haptic feedback events and tuning
- Add calibration routine and save/load configuration flow
- Validate motion mapping and ergonomics with real CAD/assembly iterations

## License

No license file is currently present in this repository.  
Add a `LICENSE` file before redistribution or reuse.
