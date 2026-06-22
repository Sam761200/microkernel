# Systeme d'exploitation et plan du projet

## Qu'est-ce qu'un systeme d'exploitation ?

Un systeme d'exploitation est le logiciel de base qui controle une machine et fournit un environnement stable aux programmes. Il se place entre le materiel et les applications.

Ses roles principaux sont :

- demarrer la machine jusqu'a un etat utilisable ;
- controler le processeur, la memoire et les peripheriques ;
- isoler les programmes pour eviter qu'ils se corrompent entre eux ;
- fournir des abstractions comme les fichiers, les processus, les terminaux et les appels systeme ;
- gerer les erreurs et les evenements materiels comme les interruptions.

Sur un ordinateur classique, le systeme d'exploitation n'est pas seulement un noyau. Il comprend aussi des pilotes, des services, des bibliotheques, des outils utilisateur et parfois une interface graphique.

## Qu'est-ce qu'un noyau ?

Le noyau est la partie centrale du systeme d'exploitation. Il s'execute avec des privileges eleves et controle directement le materiel.

Dans ce projet, on construit d'abord un noyau minimal. Pour l'instant, il sait etre charge par GRUB, entrer dans du code assembleur, appeler une fonction C, puis rester actif dans une boucle infinie.

## Microkernel, monolithe et objectif reel

Un noyau monolithique place beaucoup de services dans le noyau : pilotes, systeme de fichiers, reseau, gestion memoire et ordonnanceur.

Un microkernel essaie de garder dans le noyau seulement les mecanismes essentiels :

- gestion bas niveau du processeur ;
- interruptions ;
- memoire ;
- ordonnancement minimal ;
- communication inter-processus, appelee IPC.

Les autres services tournent alors separement, souvent en espace utilisateur.

Ce projet porte le nom de microkernel, mais son etat actuel est encore un noyau de demarrage minimal. L'objectif raisonnable est donc de construire progressivement les briques qui pourraient mener vers une architecture microkernel.

## Ce qu'on construit

Le projet construit une base de systeme d'exploitation x86 32 bits chargee avec GRUB via Multiboot.

Les composants actuels sont :

- `src/boot.asm` : point d'entree bas niveau et header Multiboot ;
- `src/kernel.c` : point d'entree C du noyau ;
- `src/linker.ld` : organisation memoire du binaire ;
- `iso/boot/grub/grub.cfg` : configuration GRUB ;
- `Makefile` : compilation du binaire noyau.

A court terme, le but n'est pas de construire un OS complet, mais une base qui demarre, affiche quelque chose, gere ses premiers evenements, puis introduit les concepts de memoire et de taches.

## Plan de construction

### Etape 1 : base de boot stable

Objectif : obtenir un binaire noyau qui compile, se charge avec GRUB et demarre dans QEMU.

Travail a faire :

- fait : aligner les noms entre le Makefile, GRUB, l'ISO et la documentation ;
- fait : automatiser la generation de l'ISO ;
- fait : ajouter une commande de lancement QEMU ;
- fait : nettoyer correctement les artefacts de build.

Critere de validation : `make`, generation ISO et lancement QEMU fonctionnent avec une procedure claire.

### Etape 2 : sortie texte VGA

Objectif : afficher du texte a l'ecran depuis le noyau.

Travail a faire :

- fait : ecrire directement dans la memoire VGA texte a l'adresse `0xB8000` ;
- fait : gerer les lignes, colonnes et retours a la ligne ;
- fait : afficher un message de demarrage visible.

Critere de validation : QEMU affiche un message venant de `kernel_main`.

### Etape 3 : interruptions

Objectif : commencer a reagir aux événements processeur et materiels.

Travail a faire :

- fait : definir une IDT ;
- fait : installer des handlers d'exceptions CPU ;
- fait : preparer les interruptions materielles, le PIC et le timer PIT ;
- fait : afficher une erreur lisible en cas de faute processeur.

Critere de validation : une exception controlee affiche un diagnostic au lieu de planter silencieusement.

### Etape 4 : memoire

Objectif : poser les bases d'une gestion memoire propre.

Travail a faire :

- fait : lire les informations memoire fournies par Multiboot ;
- fait : organiser les zones utilisees par le noyau ;
- fait : ajouter un allocateur simple ;
- fait : preparer le paging initial avec identity map.
- fait : ajouter une heap noyau simple pour les allocations de taille variable.

Critere de validation : le noyau peut reserver de petites zones memoire sans ecraser son propre code ou sa pile.

### Etape 5 : taches et ordonnancement

Objectif : executer plusieurs contextes de maniere controlee.

Travail a faire :

- representer une tache ;
- sauvegarder et restaurer un contexte processeur ;
- ajouter un scheduler minimal ;
- declencher des changements de tache.

Critere de validation : deux taches simples peuvent alterner leur execution.

### Etape 6 : direction microkernel

Objectif : separer progressivement les responsabilites.

Travail a faire :

- definir une primitive IPC ;
- ajouter une notion de service ;
- limiter ce qui reste dans le noyau ;
- documenter les frontieres entre noyau et services.

Critere de validation : une fonctionnalite simple est exposee via un service plutot que directement dans le noyau.

## Principe de progression

Chaque etape doit rester petite et verifiable dans QEMU. Le projet doit privilegier des briques simples, lisibles et documentees avant d'ajouter des mecanismes plus complexes.
