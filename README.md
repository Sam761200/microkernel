# 🪐 Microkernel Multiboot

Ce projet est un **microkernel minimal multiboot** permettant de comprendre les bases du développement d'OS et le chargement via GRUB.

## 📂 Structure

```
microkernel/
│
├── src/
│   ├── boot.asm      # Bootloader multiboot (header et jump vers kernel_main)
│   ├── kernel.c      # Kernel principal
│   ├── linker.ld     # Script de linkage ELF 32 bits
│
├── iso/
│   └── boot/
│       └── grub/
│           └── grub.cfg  # Configuration GRUB pour charger le kernel
│
├── Makefile          # Automatisation compilation et linkage
└── my_kernel.iso     # ISO générée bootable via QEMU ou VirtualBox
```

## 🚀 Compilation et génération de l'ISO

### 1️⃣ Prérequis

- `nasm` (assembleur)
- `gcc` (support `-m32`)
- `grub-mkrescue`
- `qemu` (pour tests rapides)

### 2️⃣ Compiler le kernel

```bash
make
```

Cela génère :
- `my_microkernel.bin` : binaire ELF exécutable.

### 3️⃣ Créer l'ISO bootable

```bash
mkdir -p iso/boot/grub
cp my_microkernel.bin iso/boot/my_kernel.bin
cp grub.cfg iso/boot/grub/grub.cfg
grub-mkrescue -o my_kernel.iso iso
```

### 4️⃣ Tester dans QEMU

```bash
qemu-system-i386 -cdrom my_kernel.iso
```

### 5️⃣ Nettoyer

```bash
make clean
```

## ⚙️ Fonctionnement

- **`boot.asm`** contient :
  - Le **header Multiboot** (`0x1BADB002`) reconnu par GRUB.
  - L'initialisation de la pile (`esp`).
  - L'appel à `kernel_main`.

- **`kernel.c`** :
  - Initialise le terminal (placeholder).
  - Affiche "Welcome to the microkernel!" (fonction à implémenter pour affichage réel).
  - Boucle infinie maintenant le kernel actif.

- **`linker.ld`** :
  - Positionne le kernel à `0x100000`.
  - Place le header multiboot en premier, puis `.text`, `.data`, `.bss`.

- **`grub.cfg`** :
  - Configuration pour GRUB pour charger `/boot/my_kernel.bin`.

## 🛠️ Roadmap

- ✅ Bootloader multiboot
- ✅ Passage en mode protégé via GRUB
- ✅ Lancement d'un kernel C
- 🛠️ Implémenter `terminal_write` (affichage texte en VGA)
- 🛠️ Gestion des interruptions (IDT, ISR)
- 🛠️ Gestion mémoire (paging, heap)
- 🛠️ Gestion multitâche et IPC (futures étapes)

## 💡 Objectif pédagogique

Ce microkernel est conçu pour **apprendre** :
- Les concepts bas-niveau du boot et du multiboot.
- La création d'un kernel en C/ASM.
- L'utilisation de GRUB et linker scripts.
- Les fondations nécessaires pour écrire un OS.

## 🖥️ Licence

Projet open-source éducatif sous licence **MIT**.

---

Si tu souhaites, je peux également :

✅ Te générer un **diagramme visuel de l'architecture du boot**  
✅ Écrire `terminal_write` en VGA directement pour que tu aies un affichage réel  
✅ Préparer un guide détaillé "Comment écrire ton OS étape par étape"

Dis-moi si tu souhaites poursuivre immédiatement sur ces points pour continuer à avancer efficacement.
