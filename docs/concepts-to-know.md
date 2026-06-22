# Concepts a connaitre

Ce document regroupe les concepts importants pour comprendre le noyau actuel et les prochaines etapes du projet.

## Vue d'ensemble

Le projet construit un noyau x86 32 bits minimal. Il ne lance pas encore de programmes utilisateur, mais il sait deja :

- etre charge par GRUB via Multiboot ;
- entrer dans du code assembleur bas niveau ;
- appeler du C freestanding ;
- afficher du texte en VGA ;
- lire les informations memoire donnees par Multiboot ;
- reserver des pages physiques simples ;
- installer une IDT ;
- gerer les exceptions CPU ;
- recevoir une interruption timer via le PIC et le PIT.

Le flux general est :

```text
GRUB
 -> boot.asm
 -> kernel_main()
 -> terminal VGA
 -> memoire Multiboot + allocateur physique
 -> IDT exceptions + IRQ
 -> PIC + PIT
 -> interruptions activees
 -> boucle principale avec hlt
```

## Systeme d'exploitation

Un systeme d'exploitation est le logiciel de base qui controle la machine. Il donne aux programmes un environnement utilisable au lieu de les laisser parler directement au materiel.

Ses responsabilites classiques sont :

- demarrer la machine ;
- gerer le processeur ;
- gerer la memoire ;
- gerer les peripheriques ;
- isoler les programmes ;
- fournir des abstractions comme fichiers, processus, terminaux et appels systeme.

Dans ce projet, on construit d'abord le coeur bas niveau : le noyau.

## Noyau

Le noyau est la partie privilegiee du systeme. Il s'execute avec plus de droits que les programmes normaux et controle directement le materiel.

Dans le projet actuel, le noyau est encore minimal. Il ne fait pas encore tourner de processus, mais il prepare les briques necessaires :

- boot ;
- affichage ;
- interruptions ;
- memoire physique ;
- timer.

## Microkernel

Un microkernel garde dans le noyau seulement les mecanismes essentiels :

- interruptions ;
- gestion memoire de base ;
- ordonnancement minimal ;
- IPC, c'est-a-dire communication entre processus ;
- primitives de securite et d'isolation.

Les autres fonctions, comme les pilotes ou le systeme de fichiers, peuvent tourner comme services separes.

Ce projet n'est pas encore un vrai microkernel. Il construit progressivement les fondations qui pourront mener vers cette architecture.

## Architecture x86 32 bits

Le projet cible l'architecture x86 32 bits, aussi appelee i386 dans certains outils.

Cela implique :

- registres 32 bits comme `eax`, `ebx`, `esp`, `cr0`, `cr3` ;
- adresses sur 32 bits ;
- mode protege prepare par GRUB ;
- interruptions via IDT ;
- pagination possible avec pages de 4 KiB.

Le noyau est compile avec `-m32` pour produire du code 32 bits.

## Freestanding C

Un programme C normal depend souvent d'un systeme d'exploitation et d'une bibliotheque standard.

Un noyau, lui, n'a pas encore d'OS sous lui. Il est donc compile en mode freestanding :

```text
-ffreestanding
-nostdlib
```

Cela signifie :

- pas de `printf` standard ;
- pas de `malloc` standard ;
- pas de fichiers ;
- pas de system calls ;
- pas de runtime C complet.

Le noyau doit fournir lui-meme ses fonctions de base.

## GRUB

GRUB est le bootloader. Son role est de charger le noyau en memoire et de lui passer le controle.

Dans ce projet, GRUB :

- detecte le header Multiboot ;
- charge le binaire noyau ;
- prepare un environnement x86 32 bits ;
- fournit des informations au noyau, comme la carte memoire.

GRUB est configure avec `iso/boot/grub/grub.cfg`.

## Multiboot

Multiboot est une specification qui permet a un bootloader et un noyau de se comprendre.

Le noyau contient un header Multiboot dans `src/boot.asm` :

```text
magic
flags
checksum
```

Le `magic` indique a GRUB que le fichier est bootable comme noyau Multiboot.

Les flags demandent certaines informations. Dans ce projet, le noyau demande notamment les informations memoire.

Au demarrage, GRUB passe aussi :

- `eax` : magic Multiboot de demarrage ;
- `ebx` : adresse de la structure d'informations Multiboot.

Ces valeurs sont transmises a `kernel_main`.

## Assembleur de boot

Le fichier `src/boot.asm` est le premier code du projet execute apres GRUB.

Il fait trois choses importantes :

- desactive les interruptions avec `cli` ;
- initialise une pile simple avec `esp = 0x90000` ;
- appelle `kernel_main` en lui passant les informations Multiboot.

La pile est indispensable : sans pile, les appels de fonction C ne peuvent pas fonctionner correctement.

## Pile

La pile est une zone memoire utilisee pour :

- les appels de fonction ;
- les adresses de retour ;
- certains arguments ;
- certaines variables temporaires.

Dans le projet, la pile est pour l'instant placee a une adresse fixe :

```text
0x90000
```

C'est acceptable pour une base educative, mais plus tard il faudra gerer la pile plus proprement.

## Linker script

Le fichier `src/linker.ld` explique comment placer le noyau en memoire.

Il place le noyau a :

```text
0x100000
```

Cette adresse correspond a 1 MiB, une adresse classique pour charger un noyau x86.

Le linker script definit aussi :

- `__kernel_start` ;
- `__kernel_end`.

Ces symboles permettent au code C de connaitre la plage memoire occupee par le noyau, afin d'eviter de l'ecraser avec l'allocateur.

## ELF

ELF est le format du binaire produit par le build.

Le noyau est un ELF 32 bits. Le linker script controle ses sections :

- `.text` : code executable ;
- `.data` : donnees initialisees ;
- `.bss` : donnees non initialisees.

GRUB sait charger ce binaire grace au header Multiboot.

## VGA texte

Le mode VGA texte permet d'afficher directement des caracteres a l'ecran en ecrivant dans une zone memoire speciale :

```text
0xB8000
```

Chaque cellule de l'ecran contient :

- un caractere ;
- une couleur.

Le terminal du projet gere :

- ecran 80 colonnes par 25 lignes ;
- couleur gris clair sur noir ;
- retour a la ligne ;
- scroll quand l'ecran est plein.

C'est le premier outil de diagnostic du noyau.

## Ports I/O

Sur x86, certains peripheriques sont commandes via des ports I/O.

Le noyau utilise :

- `outb` pour ecrire sur un port ;
- `inb` pour lire depuis un port.

Ces instructions sont de l'assembleur inline GCC. Elles servent notamment a configurer :

- le PIC ;
- le PIT.

## Interruptions

Une interruption est un evenement qui interrompt temporairement le flux normal du CPU.

Il existe deux grandes familles :

- exceptions CPU : erreurs ou evenements internes au processeur ;
- IRQ materielles : evenements venant du materiel.

Exemples :

- division par zero ;
- instruction invalide ;
- faute de protection ;
- timer ;
- clavier.

## IDT

IDT signifie Interrupt Descriptor Table.

C'est une table que le processeur consulte quand une exception ou une interruption arrive.

Dans ce projet :

- les entrees `0-31` sont reservees aux exceptions CPU ;
- les entrees `32-47` sont utilisees pour les IRQ materielles apres remappage du PIC.

Le noyau charge l'IDT avec l'instruction :

```text
lidt
```

## ISR

ISR signifie Interrupt Service Routine.

Une ISR est une routine appelee quand une exception CPU arrive.

Dans le projet, les stubs assembleur de `src/isr.asm` appellent un handler C commun. Ce handler affiche un message lisible puis arrete le noyau.

C'est utile parce qu'une erreur CPU devient visible au lieu de provoquer un plantage silencieux.

## IRQ

IRQ signifie Interrupt Request.

Une IRQ est une interruption envoyee par un peripherique.

Dans le projet :

- `IRQ0` correspond au timer ;
- les autres IRQ sont preparees mais masquees pour l'instant.

Les stubs IRQ sont dans `src/irq.asm`, et le handler C est dans `src/irq.c`.

## PIC 8259

Le PIC est le Programmable Interrupt Controller historique des PC x86.

Il recoit les interruptions materielles et les transmet au CPU.

Par defaut, ses vecteurs peuvent entrer en conflit avec les exceptions CPU. Le noyau le remappe donc :

```text
IRQ0-IRQ15 -> IDT 32-47
```

Apres chaque IRQ, le noyau doit envoyer un EOI.

## EOI

EOI signifie End Of Interrupt.

C'est un signal envoye au PIC pour dire :

```text
L'interruption est traitee, tu peux en envoyer d'autres.
```

Sans EOI, le PIC peut bloquer les interruptions suivantes.

## PIT

PIT signifie Programmable Interval Timer.

Il permet de generer des interruptions regulieres.

Dans ce projet, le PIT est configure a environ :

```text
100 Hz
```

Cela signifie environ 100 interruptions timer par seconde.

Le noyau incremente `timer_ticks` a chaque tick.

## `cli`, `sti` et `hlt`

Ces instructions CPU sont importantes :

- `cli` desactive les interruptions ;
- `sti` active les interruptions ;
- `hlt` met le CPU en attente jusqu'a la prochaine interruption.

Le noyau demarre avec `cli`, installe ses tables et controleurs, puis utilise `sti` quand il est pret.

Dans la boucle principale, `hlt` evite de faire tourner le CPU inutilement.

## Memoire physique

La memoire physique correspond aux vraies adresses RAM vues par le processeur avant la mise en place d'une memoire virtuelle.

Le noyau actuel travaille encore en adresses physiques directes.

Il lit la memory map Multiboot pour savoir quelles zones sont disponibles ou reservees.

## Memory map

La memory map decrit les regions memoire de la machine.

Chaque region indique :

- adresse de debut ;
- taille ;
- type.

Le type le plus important est :

```text
MULTIBOOT_MEMORY_AVAILABLE
```

Cela indique une region que le noyau peut utiliser.

## Pages de 4 KiB

Une page est un bloc memoire de taille fixe.

Sur x86 32 bits, la taille classique est :

```text
4096 octets
```

Le projet utilise cette taille pour son premier allocateur physique.

## Alignement memoire

L'alignement consiste a placer une adresse sur une frontiere precise.

Pour les pages de 4 KiB, une adresse alignee doit etre multiple de 4096.

C'est important parce que le paging x86 fonctionne avec des pages alignees.

## Allocateur physique simple

Le noyau contient un premier allocateur physique.

Il choisit une region libre au-dessus :

- de la fin du noyau ;
- de `0x00100000`.

Puis il alloue page par page en avancant un pointeur.

C'est un bump allocator :

```text
page courante -> page suivante -> page suivante
```

Il ne sait pas encore liberer une page.

## Heap noyau

La heap noyau permet d'allouer des blocs de taille variable, par exemple 32, 64 ou 200 octets, au lieu de reserver directement des pages entieres de 4 KiB.

Dans ce projet, la heap est encore simple :

- elle demande des pages physiques avec `memory_alloc_page` ;
- elle demande au paging de mapper ces pages en identity map ;
- elle alloue ensuite lineairement dans ces pages ;
- elle ne sait pas encore liberer un bloc.

C'est un deuxieme bump allocator, mais au niveau des blocs memoire du noyau.

La difference importante est :

- allocateur physique : donne des pages de 4 KiB ;
- heap noyau : donne des blocs de taille variable au code C du noyau.

## Paging

Le paging permet de traduire des adresses virtuelles vers des adresses physiques.

Le projet contient maintenant un paging initial avec identity map. Cela signifie que, pour les zones mappees :

```text
adresse virtuelle == adresse physique
```

Ce paging sert deja a :

- activer le mecanisme de pagination x86 ;
- garder le noyau executable avec une correspondance simple ;
- mapper les pages ajoutees a la heap noyau.

Plus tard, il servira aussi a :

- isoler le noyau et les programmes ;
- proteger certaines pages ;
- preparer l'espace utilisateur ;
- construire une vraie gestion memoire.

## Scheduler

Le scheduler n'est pas encore implemente.

Son role sera de choisir quelle tache execute le CPU a un moment donne.

Il aura besoin :

- d'un timer ;
- d'une representation des taches ;
- d'une sauvegarde/restauration du contexte CPU.

Le timer PIT actuel prepare deja une partie de cette future logique.

## Processus et espace utilisateur

Le projet n'a pas encore de processus ni d'espace utilisateur.

Un processus est un programme en execution avec son propre contexte.

L'espace utilisateur est un mode moins privilegie que le noyau. Il permet d'isoler les programmes pour eviter qu'ils modifient directement le noyau ou le materiel.

## IPC

IPC signifie Inter-Process Communication.

C'est la communication entre processus ou services.

Dans un vrai microkernel, l'IPC est central : les services systeme communiquent entre eux au lieu d'etre tous integres directement dans le noyau.

Ce sera une etape beaucoup plus tardive du projet.

## Ordre d'apprentissage recommande

Pour comprendre ce projet, il est conseille d'apprendre dans cet ordre :

1. C freestanding et compilation bas niveau.
2. Assembleur x86 minimal.
3. GRUB et Multiboot.
4. Linker script et sections ELF.
5. VGA texte.
6. IDT et exceptions CPU.
7. PIC, PIT et IRQ.
8. Memoire physique et memory map.
9. Allocateur de pages.
10. Paging.
11. Scheduler.
12. Espace utilisateur.
13. IPC et architecture microkernel.

## Ce qu'il faut retenir

Le noyau actuel est une base pedagogique. Il ne cherche pas encore a etre complet, mais il construit les fondations dans le bon ordre :

```text
demarrer -> afficher -> diagnostiquer -> recevoir le timer -> comprendre la memoire -> allouer des pages
```

La suite naturelle est le paging, puis les premieres briques de taches et d'isolation.
