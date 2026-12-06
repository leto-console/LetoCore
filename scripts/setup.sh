#!/bin/bash

echo "[LetoCore] Собираем проект..."
set -e

(
    cd "$(dirname "${BASH_SOURCE}")" || exit 1

    case "$(uname -s)" in
        Darwin) ./preset_setup.sh LetoCore macos-debug ;;
        *)      ./preset_setup.sh LetoCore linux-debug ;;
    esac

    ./preset_setup.sh LetoCore stm32f411xe-debug
)
