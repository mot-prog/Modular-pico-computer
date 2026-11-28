# IOT4 - Pico-ordinateur (TERRIER & RAMESH)

Conception et réalisation d'un pico-ordinateur modulaire (carte mère multi-AVR et cartes filles).

---

## 📁 Structure du Projet

- [Datasheets/](./Datasheets) : Spécifications techniques des composants matériels (microcontrôleurs AVR, mémoire Flash SPI, contrôleur Ethernet).
- [Kicad/](./Kicad) : Schémas électroniques et routages PCB :
  - [carte_mere/](./Kicad/carte_mere) : ATmega32U4, ATmega16U2 et AT90USB1287.
  - [carte_memoire/](./Kicad/carte_memoire) : Carte fille de stockage Flash SPI basée sur l'`AT45DB641E`.
  - [Carte_reseaux/](./Kicad/Carte_reseaux) : Carte fille Ethernet basée sur le contrôleur `ENC28J60` et connecteur MagJack.

- [media/](./media) : Rendus 3D, photographies des cartes soudées et visuels de sérigraphie (wiki).
- [src/](./src) : Code source embarqué du micro-noyau et des applications :
  - [core/](./src/core) : Noyau temps réel (configuration du Timer1, commutation de contexte et gestion des TCB).
  - [drivers/](./src/drivers) : Pilotes d'abstraction matérielle (HAL bas niveau pour les broches GPIO).
  - (`main.c`) et les fonctions des tâches concurrentes.
- [Makefile](./src/Makefile) : Script de compilation avec isolation des objets dans un dossier temporaire `build/`.

- [wiki.txt](./wiki.txt) : backup du wiki.

---

## Compilation et Téléversement

### Prérequis

- `avr-gcc` et `avr-libc`
- `avrdude`
- `make`

### Commandes principales (depuis le dossier `src/`)

- **Compiler le projet :**

```bash
make
```

_Génère le binaire exécutable dans `build/os.hex`._

- **Flasher la puce cible :**

```bash
make upload
```

- **Nettoyer les fichiers de compilation :**

```bash
make clean
```
