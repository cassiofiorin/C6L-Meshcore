#!/usr/bin/env bash
# Grava o MeshCore v1.18.0 no M5Stack Unit C6L (ESP32-C6).
#
# Uso:
#   ./tools/flash.sh <porta> [modo] [--erase]
#
#   porta : /dev/ttyACM0, /dev/ttyUSB0, COM5 ...
#   modo  : repeater (padrão) | companion-usb | companion-ble | room-server
#   --erase : apaga a flash inteira antes (obrigatório vindo do Meshtastic)
#
# Exemplos:
#   ./tools/flash.sh /dev/ttyACM0
#   ./tools/flash.sh /dev/ttyACM0 companion-ble
#   ./tools/flash.sh /dev/ttyACM0 repeater --erase

set -euo pipefail

PORT="${1:-}"
MODE="${2:-repeater}"
ERASE=0
for arg in "$@"; do
  [ "$arg" = "--erase" ] && ERASE=1
done

if [ -z "$PORT" ]; then
  sed -n '2,20p' "$0"
  exit 1
fi

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

case "$MODE" in
  repeater|repeater-merged)   BIN="$ROOT/firmware_repeater/m5stack_unit_c6l_repeater.bin" ;;
  companion-usb|usb)          BIN="$ROOT/firmware_companion_radio_usb/m5stack_unit_c6l_companion_radio_usb.bin" ;;
  companion-ble|ble|companion) BIN="$ROOT/firmware_companion_radio/m5stack_unit_c6l_companion_radio_ble.bin" ;;
  room-server|room)           BIN="$ROOT/firmware_room_server/m5stack_unit_c6l_room_server.bin" ;;
  *) echo "modo inválido: $MODE (use repeater | companion-usb | companion-ble | room-server)" >&2; exit 1 ;;
esac

[ -f "$BIN" ] || { echo "binário não encontrado: $BIN" >&2; exit 1; }

if command -v esptool.py >/dev/null 2>&1; then
  ESPTOOL=(esptool.py)
elif command -v esptool >/dev/null 2>&1; then
  ESPTOOL=(esptool)
elif python3 -c 'import esptool' >/dev/null 2>&1; then
  ESPTOOL=(python3 -m esptool)
else
  echo "esptool não encontrado. Instale com: python3 -m pip install --user esptool" >&2
  exit 1
fi

echo "modo   : $MODE"
echo "porta  : $PORT"
echo "binário: $BIN ($(stat -c%s "$BIN" 2>/dev/null || stat -f%z "$BIN") bytes)"

if [ "$ERASE" = "1" ]; then
  echo "--- erase_flash ---"
  "${ESPTOOL[@]}" --chip esp32c6 -p "$PORT" -b 460800 \
    --before default_reset --after hard_reset erase_flash
fi

echo "--- write_flash 0x0 ---"
"${ESPTOOL[@]}" --chip esp32c6 -p "$PORT" -b 460800 \
  --before default_reset --after hard_reset \
  write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB \
  0x0 "$BIN"

echo
echo "Pronto. Abra o console (115200 8N1) e confira: ver / board / get radio"
echo "Lembrete: abrir a porta USB-CDC reseta o ESP32-C6 (é normal)."
