# IOT4 - Pico-computer (TERRIER & RAMESH)

Design and realization of a modular pico-computer (multi-AVR motherboard and daughter boards).

---

## 📁 Project Structure

- [Datasheets/](./Datasheets): Technical specifications of the hardware components (AVR microcontrollers, SPI Flash memory, Ethernet controller).
- [Kicad/](./Kicad): Electronic schematics and PCB layouts:
  - [carte_mere/](./Kicad/carte_mere): ATmega32U4, ATmega16U2 and AT90USB1287.
  - [carte_memoire/](./Kicad/carte_memoire): SPI Flash storage daughter board based on the `AT45DB641E`.
  - [Carte_reseaux/](./Kicad/Carte_reseaux): Ethernet daughter board based on the `ENC28J60` controller and a MagJack connector.

- [media/](./media): 3D renders, photographs of the soldered boards and silkscreen artwork (wiki).
- [src/](./src): Embedded source code of the micro-kernel and the applications:
  - [core/](./src/core): Real-time kernel (Timer1 configuration, context switching and TCB management).
  - [drivers/](./src/drivers): Hardware abstraction drivers (low-level HAL for the GPIO pins).
  - (`main.c`) and the concurrent task functions.
- [Makefile](./src/Makefile): Build script isolating the object files in a temporary `build/` folder.

---

## Documentation

The full project (french) documentation (objectives, design choices, hardware and software notes) lives in the project wiki:
[wiki](https://projets-se.plil.fr/mediawiki/index.php/SE4Binome2026-6)

---

## Build and Upload

### Prerequisites

- `avr-gcc` and `avr-libc`
- `avrdude`
- `make`

### Main commands (from the `src/` folder)

- **Build the project:**

```bash
make
```

_Generates the executable binary in `build/os.hex`._

- **Flash the target chip:**

```bash
make upload
```

- **Clean the build files:**

```bash
make clean
```
