# Roadmap

## Court terme

- Fait : aligner les noms entre le binaire, l'ISO, le README et `grub.cfg`.
- Fait : ajouter des cibles `iso` et `run` au `Makefile`.
- Fait : completer le nettoyage des artefacts de build.
- Fait : implementer l'ecriture texte VGA dans `terminal_write`.

## Moyen terme

- Mettre en place une GDT explicite si necessaire.
- Fait : ajouter une IDT et des handlers d'exceptions CPU.
- Fait : preparer les interruptions materielles, le PIC et le timer PIT.
- Fait : lire les informations memoire fournies par Multiboot.
- Fait : ajouter un allocateur physique simple.
- Fait : preparer un paging initial avec identity map.
- Fait : ajouter une heap noyau simple.
- Etendre la memoire virtuelle au-dela du premier identity map.
- Introduire des tests de boot automatises avec QEMU.

## Long terme

- Ajouter un scheduler minimal.
- Definir un mecanisme d'IPC.
- Separer les services systeme du noyau si l'objectif reste un vrai microkernel.
