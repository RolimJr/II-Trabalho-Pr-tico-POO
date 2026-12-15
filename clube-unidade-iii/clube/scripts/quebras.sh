#!/usr/bin/env bash
# Bloco D: faz as tres quebras de proposito, numa COPIA temporaria do projeto,
# e mostra a mensagem real de cada uma. O projeto original nao e alterado.
# Uso (de qualquer pasta): bash scripts/quebras.sh
set -u
RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
P="$TMP/p"

nova_copia() {
    rm -rf "$P" && mkdir "$P"
    (cd "$RAIZ" && cp -r CMakeLists.txt include src terminal gui "$P/")
}
construir() {
    (cd "$P" && cmake -S . -B b >/dev/null 2>&1 && cmake --build b 2>&1) | sed "s#$P/##g"
}

echo "##### QUEBRA 1: AUTOMOC desligado #####"
nova_copia
sed -i 's/set(CMAKE_AUTOMOC ON)/set(CMAKE_AUTOMOC OFF)/' "$P/CMakeLists.txt"
construir | grep -E "undefined reference|error:|ld returned" | head -6

echo
echo "##### QUEBRA 2: JanelaClube com a interface Relatavel antes de QWidget #####"
nova_copia
sed -i 's/public QWidget, public Relatavel/public Relatavel, public QWidget/' "$P/gui/janela_clube.hpp"
construir | grep -E "error" | head -6

echo
echo "##### QUEBRA 3: classe que deriva de QWidget e de QLabel #####"
nova_copia
cat > "$P/gui/quebra_dupla.hpp" <<'EOT'
#pragma once
#include <QLabel>
#include <QWidget>

class JanelaDupla : public QWidget, public QLabel {
    Q_OBJECT
};
EOT
sed -i 's#gui/janela_clube.hpp)#gui/janela_clube.hpp gui/quebra_dupla.hpp)#' "$P/CMakeLists.txt"
construir | grep -E "moc|Warning|warning|error" | head -8
