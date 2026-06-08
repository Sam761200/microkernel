# Architecture

## Vue d'ensemble

Le projet demarre comme un noyau x86 32 bits freestanding charge par GRUB. Le flux d'execution actuel est volontairement minimal :

1. GRUB detecte le header Multiboot dans le binaire.
2. Le point d'entree assembleur `start` est execute.
3. La pile est initialisee a l'adresse `0x90000`.
4. Le code assembleur appelle `kernel_main`.
5. Le noyau C initialise le terminal puis reste dans une boucle infinie.

## Fichiers principaux

- `src/boot.asm` : header Multiboot, point d'entree bas niveau et appel vers le C.
- `src/kernel.c` : point d'entree principal du noyau.
- `src/linker.ld` : placement memoire du binaire ELF32.
- `iso/boot/grub/grub.cfg` : entree GRUB chargeant le noyau.

## Limites actuelles

Le code ne fournit pas encore les composants attendus d'un microkernel complet : pas d'IPC, pas de scheduler, pas de gestion memoire avancee, pas d'espace utilisateur et pas de gestion des interruptions.
