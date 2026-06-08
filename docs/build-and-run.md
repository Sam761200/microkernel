# Build et execution

## Prerequis

- `nasm`
- `gcc` avec support `-m32`
- `grub-mkrescue`
- `qemu-system-i386`

## Compiler le noyau

```bash
make
```

Cette commande produit `my_microkernel.bin`.

## Generer l'ISO

```bash
make iso
```

Cette commande copie `my_microkernel.bin` dans `iso/boot/` puis genere `my_microkernel.iso`.

## Lancer dans QEMU

```bash
make run
```

## Nettoyer

```bash
make clean
```

## Note

Les cibles `iso` et `run` utilisent `grub-mkrescue` et `qemu-system-i386`.
