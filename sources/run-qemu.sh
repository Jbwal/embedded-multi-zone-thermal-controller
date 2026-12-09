#!/usr/bin/env bash

if [ -x "$0" ]; then
    echo "Bonjour $USER"
    echo "---- Pour quitter le programme, appuyez sur Ctrl+A puis X (et pas Ctrl+X, seulement X après :) ) ----"
    echo -e "\n"
else
    echo "Attention : ce script n'a pas le droit +x (il a probablement été lancé avec 'bash $0')."
    echo "Veuillez éxécuter la commande : sudo chmod +x run-qemu.sh pour le rendre exécutable."
    exit 1;
fi


# si on a pas d'argument, on suppose que l'elf qu'on prend est celui de base
if [ "$#" -lt 1 ]; then
    echo "Aucun argument fourni. Utilisation de l'image ELF par défaut : test/bsp_test.elf"
    IMAGE_NAME="${1:-${IMAGE_NAME:-test/bsp_test.elf}}"
else
    if [[ "$1" == "-h" || "$1" == "--help" ]]; then
        echo "Pour utiliser le script, il faut passer en argument le chemin vers l'image ELF à exécuter. : ./run-qemu.sh <chemin_vers_image.elf>"
        echo "Si vous voulez utiliser l'image ELF par défaut, vous pouvez simplement exécuter le script sans arguments : ./run-qemu.sh"
        echo "\n"
        
        exit 0
    fi

    if [[ -f "$1" ]]; then # si l'elf passé existe, on l'utilise, sinon on claque une erreur
        IMAGE_NAME="$1"
    else
        echo "Erreur : L'elf '$1' n'existe pas."
        exit 1
    fi
    IMAGE_NAME="$1"
fi

echo "Lancement de l'émulateur QEMU avec les paramètres suivants :"
echo "  Carte : mps2-an385 (cortex-m3)"
echo "  Image   : $IMAGE_NAME"
echo "  Ports   : UART0=4444, UART1=4445, UDP=8080"
echo -e "\n"

# je vérifie que l'image elf existe bien
if [ ! -f "$IMAGE_NAME" ]; then
    echo "Erreur : L'image '$IMAGE_NAME' n'existe pas." >&2
    exit 1
fi

# checking rapide des outils recquis
for cmd in qemu-system-arm ss; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "Erreur : '$cmd' est introuvable dans le PATH." >&2
        exit 1
    fi
done

# Vérification qu'aucun listener n'occupe déjà les ports TCP 4444 ou 4445
if ss -tln "( sport = :4444 or sport = :4445 )" | awk 'NR>1 {exit 0} END {exit 1}'; then
    echo "Erreur : Un processus utilise déjà le port TCP 4444 ou 4445." >&2
    echo "Vérifiez avec : pgrep -af qemu-system-arm" >&2
    exit 1
fi

# sinon, je lance qemu avec les paramètres spécifiés
exec qemu-system-arm -M mps2-an385 -cpu cortex-m3 -kernel "$IMAGE_NAME" \
  -serial tcp::4444,server,nowait \
  -serial tcp::4445,server,nowait \
  -serial mon:stdio \
  -nic user,model=lan9118,hostfwd=udp::8080-:8080 \
  -display none