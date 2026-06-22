# Architecture

## Vue d'ensemble

Le projet demarre comme un noyau x86 32 bits freestanding charge par GRUB. Le flux d'execution actuel est volontairement minimal :

1. GRUB detecte le header Multiboot dans le binaire.
2. Le point d'entree assembleur `start` est execute.
3. La pile est initialisee a l'adresse `0x90000`.
4. Le code assembleur transmet le magic et le pointeur Multiboot a `kernel_main`.
5. Le noyau C initialise le terminal VGA.
6. Le noyau lit les informations memoire fournies par Multiboot.
7. Le noyau initialise un allocateur physique simple par pages de 4 KiB.
8. Le noyau charge une IDT avec les handlers d'exceptions CPU et les IRQ materielles.
9. Le noyau active un paging initial avec identity map.
10. Le noyau initialise une heap simple pour les allocations de taille variable.
11. Le PIC est remappe et le timer PIT est configure.
12. Les interruptions sont activees avec `sti`.
13. Le noyau attend les ticks timer et les affiche periodiquement.

## Fichiers principaux

- `src/boot.asm` : header Multiboot, point d'entree bas niveau et appel vers le C.
- `src/kernel.c` : point d'entree principal du noyau.
- `src/idt.c` : construction et chargement de l'IDT.
- `src/idt.h` : interface d'initialisation de l'IDT.
- `src/isr.asm` : stubs assembleur des exceptions CPU.
- `src/irq.asm` : stubs assembleur des IRQ materielles.
- `src/memory.c` : lecture des informations memoire Multiboot et allocateur physique simple.
- `src/memory.h` : interface d'initialisation memoire.
- `src/paging.c` : paging initial avec identity map.
- `src/paging.h` : interface d'initialisation du paging.
- `src/heap.c` : heap noyau simple basee sur l'allocateur physique.
- `src/heap.h` : interface d'allocation dynamique du noyau.
- `src/pic.c` : remappage du PIC et envoi d'EOI.
- `src/pit.c` : configuration du timer systeme.
- `src/irq.c` : handler C des interruptions materielles.
- `src/linker.ld` : placement memoire du binaire ELF32.
- `iso/boot/grub/grub.cfg` : entree GRUB chargeant le noyau.

## Limites actuelles

Le code ne fournit pas encore les composants attendus d'un microkernel complet : pas d'IPC, pas de scheduler, pas de memoire virtuelle avancee et pas d'espace utilisateur.
