# MeshCore para o M5Stack Unit C6L

**MeshCore v1.18.0** compilado e ajustado para o **M5Stack Unit C6L**
(ESP32-C6 + SX1262 868/915 MHz), com **display OLED 0,66" 64x48**, botão, buzzer
e LED RGB funcionando.

Este repositório é um fork do [MeshCore](https://github.com/meshcore-dev/MeshCore)
no commit [`75b04ef`](https://github.com/meshcore-dev/MeshCore/commit/75b04ef06def54b348400cb1b138afb6749ffd4f)
(`main`, 14/11/2026, que ainda declara `FIRMWARE_VERSION "v1.18.0"`), com a
variante `variants/m5stack_unit_c6l` **reescrita** para bater com o hardware
real da placa.

O hardware de referência usado foi o da variante **Meshtastic** mais recente
para a mesma placa
([`variants/esp32c6/m5stack_unitc6l`](https://github.com/m5stack/meshtastic-firmware/tree/e5a2ce54e74f6cfaec8e44c43764fa062b1b862b/variants/esp32c6/m5stack_unitc6l)),
que é a fonte mais confiável de pinagem e do expansor I2C desta unit.

> **Status:** compilado e **validado em hardware real** (repeater, gravado por
> cima do MeshCore 1.11.0 sem erase — identidade, chaves e configuração de rádio
> preservadas). Detalhes na seção [Verificado em hardware](#verificado-em-hardware).

---

## Conteúdo

| Modo | Binário | Display |
|---|---|---|
| **Repeater** (uso principal) | `firmware_repeater/` | sim, com rolagem |
| Companion Radio USB | `firmware_companion_radio_usb/` | sim |
| Companion Radio BLE | `firmware_companion_radio/` | sim |
| Room Server | `firmware_room_server/` | headless |

Cada pasta tem o pacote no formato do M5Burner:

```
firmware_repeater/
├── bootloader_0x0.bin         # bootloader  (gravar em 0x0)
├── partitions_0x8000.bin      # tabela     (gravar em 0x8000)
├── firmware_0x10000.bin       # aplicação  (gravar em 0x10000)
└── m5stack_unit_c6l_repeater.bin  # tudo junto (gravar em 0x0 ↔ merged)
```

E há também o `m5burner.json` na raiz, no formato aceito pelo catálogo
[M5Stack-Firmware](https://github.com/m5stack/M5Stack-Firmware).

---

## 1. O que foi corrigido em relação à variante C6L do upstream

A variante `variants/m5stack_unit_c6l` que já existia no MeshCore estava com o
hardware "chutado" (provável merge de outra placa). Este porte corrige:

| Item | Upstream (errado) | Este firmware (igual ao Meshtastic) |
|---|---|---|
| I2C (expansor PI4IO) | SDA 16 / SCL 17 | **SDA 10 / SCL 8** |
| TCXO do SX1262 | 1.8 V | **3.0 V** |
| LED de TX | `P_LORA_TX_LED=15` (conflita com o RST do OLED) | **NeoPixel WS2812C no GPIO2** |
| `SX126X_RXEN` | GPIO 5 (conflita com o Grove/GPS TX) | **removido** (o RF switch é o P6 do PI4IO) |
| Botão | não existia | **PI4IO P0** (mesma leitura do Meshtastic) |
| RF switch / LNA / reset do LoRa | não existiam | **PI4IO P6 (ANT_SW), P5 (LNA_EN), P7 (NRST)** |
| OLED | não existia | **SSD1306 64x48 SPI** (CS 6, DC 18, RST 15) |
| Buzzer | existia (GPIO 11) | mantido (GPIO 11) |
| Console | `Serial` na UART0 (mudo no USB) | **USB-CDC nativo** (`ARDUINO_USB_MODE` + `ARDUINO_USB_CDC_ON_BOOT`) |

Duas correções de build que não são de hardware:

- **Console no USB-CDC**: o build herdava `Serial` na UART0, que não vai a lugar
  nenhum nesta unit (a USB-Serial/JTAG é o único console acessível). Sem isso o
  aparelho funcionava, mas a porta USB ficava **muda**.
- **`build_src_filter`**: `companion/` e `repeater/` ficam fora do filtro base,
  senão a UI do companion é compilada dentro do repeater (e vice-versa).

## 2. Hardware do Unit C6L

```
ESP32-C6
├── SPI2 (compartilhado): SCK 20, MISO 22, MOSI 21
├── SX1262: NSS 23, DIO1 7, BUSY 19, RESET via PI4IO P7
├── OLED SSD1306 64x48: CS 6, DC 18, RST 15 (mesmo SPI2)
├── I2C: SDA 10, SCL 8
│    └── PI4IOE5V6408 @ 0x43
│         ├── P0 = botão BOOT (ativo baixo)
│         ├── P5 = LNA_EN
│         ├── P6 = ANT_SW (RF switch)
│         └── P7 = NRST (reset do SX1262)
├── GPIO2  = NeoPixel WS2812C (TX)
├── GPIO11 = buzzer
└── Grove  = GPIO4 / GPIO5
```

O OLED e o SX1262 dividem o mesmo barramento SPI. O driver do display **não**
chama `SPI.begin()`; ele espera o `radio_init()` inicializar o barramento
(`lazyInit()`), senão rádio e display brigam pelo SPI no boot.

### Rolagem no display de 64x48

Com `textSize 1` cabem ~10 caracteres por linha (64 px / 6 px). O nome do nó e a
linha de versão (`v1.18.0 (15 Oct 2026)`) não cabem, então passam por um
**marquee horizontal**: fica parado ~1,2 s, rola 1 px a cada 80 ms até mostrar o
fim, para ~1,2 s e recomeça. As linhas curtas ficam fixas. O quadro roda a 80 ms
e a tela apaga depois de 20 s (qualquer clique no botão religa e reinicia a
rolagem).

```
CWB-CENTENARIO…   <- nome (rola)
923.125           <- freq (MHz)
SF8 BW62.5        <- SF e BW (kHz)
CR8 USB           <- CR e bateria ("USB" quando não há leitura de ADC)
v1.18.0 (15 Oc…   <- versão + data (rola)
```

## 3. Instalação

### Opção A — M5Burner (recomendado)

1. Abra o **M5Burner** (desktop ou <https://burner.m5stack.com>) e conecte o
   C6L por USB-C.
2. Escolha o firmware **MeshCore Unit C6L**, a versão **1.18.0** e o modo
   (Repeater / Companion USB / Companion BLE / Room Server).
3. **Vindo do Meshtastic ou de outro firmware:** ligue a opção de apagar a
   flash (`Erase`), porque o layout de partições e o lixo de NVS/SPIFFS são
   diferentes.
4. **Vindo de um MeshCore anterior (1.11.x / 1.14.x):** **não** apague nada. O
   pacote grava em `0x0` e não toca no SPIFFS (`0x3D0000`), então identidade,
   chaves e preferências continuam valendo.

### Opção B — esptool (linha de comando)

```bash
# Linux/macOS
./tools/flash.sh /dev/ttyACM0 repeater      # ou companion-usb | companion-ble | room-server

# Windows
tools\flash.bat COM5 repeater
```

Ou manualmente, gravando o binário "tudo junto" sempre em `0x0`:

```bash
esptool.py --chip esp32c6 -p /dev/ttyACM0 -b 460800 \
  write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB \
  0x0 firmware_repeater/m5stack_unit_c6l_repeater.bin
```

Observações:

- `m5stack_unit_c6l_<modo>.bin` já inclui bootloader (`0x0`), tabela de
  partições (`0x8000`), `boot_app0` (`0xE000`) e aplicação (`0x10000`). É o
  arquivo para gravar **em `0x0`**.
- Se o esptool não sincronizar: desconecte, rode o comando e reconecte o USB
  durante o "Connecting...". O C6 usa o USB-Serial/JTAG nativo do ESP32-C6,
  então o reset é automático.
- Para voltar ao Meshtastic depois, use o <https://flasher.meshtastic.org/> (e
  apague a flash, já que o layout é outro).

Partições (`min_spiffs.csv`, 4 MB):

```
0x0000  bootloader
0x8000  tabela de partições
0xE000  boot_app0 (seleciona ota_0)
0x10000 app0     (1,92 MB)  <- firmware
0x1F0000 app1    (1,92 MB)  <- OTA A/B
0x3D0000 spiffs  (128 KB)   <- identidade, chaves, prefs
0x3F0000 coredump
```

### Atualização OTA A/B (botão)

O firmware tem duas partições de aplicação (`app0`/`app1`) e o **botão BOOT**
(PI4IO P0) funciona como seletor:

- Segure o botão por ~0,5 s **durante o boot** (ao ligar/plugar o USB):
  - 2 bipes ascendentes (1000/1500 Hz) → trocou para a outra partição e reinicia;
  - 3 bipes curtos (200 Hz) → a outra partição não tem firmware válido.
- Para atualizar de verdade, grave o pacote "tudo junto" em `0x0` (mais simples e
  seguro; o `boot_app0` volta a apontar para `app0`).

## 4. Configurando o repeater

O repeater não tem BLE: a configuração é pelo console USB (115200 8N1) ou por
admin remoto via mesh (senha de admin). Use `screen`, `minicom`, PuTTY,
`arduino-cli monitor` etc.

```
ver                        # versão + data de build
board                      # deve responder: M5Stack Unit C6L
set name C6L Repeater
set radio 923.125,62.5,8,8 # freq,bw,sf,cr (reboot para aplicar)
set tx 22                  # potência em dBm
password SUA_SENHA         # troque o default "password"
set repeat on              # repassa pacotes (default on)
powersaving on             # light sleep quando ocioso
advert                     # envia advertisement agora
stats-core / stats-radio   # diagnóstico
```

O nome da rede (freq/BW/SF/CR) precisa ser **idêntico** ao do resto da sua mesh
MeshCore. O default do firmware é 869.618 MHz / BW 62.5 / SF8 / CR5 (Europa);
ajuste conforme a sua região.

> Abrir a porta USB-CDC **reseta** o ESP32-C6 (`rst:0x15 USB_UART_HPSYS`): é
> normal, o log de boot e o `Repeater ID` reaparecem a cada conexão e o
> `uptime_secs` reinicia.

## Verificado em hardware

Gravado em um C6L que rodava MeshCore **1.11.0**, por cima, **sem erase**:

| Verificação | Resultado |
|---|---|
| `ver` | `v1.18.0 (Build: 15 Oct 2026)` |
| `Repeater ID` | `444C58D4...3E611233` — **o mesmo do 1.11.0** (identidade preservada) |
| `get name` | `CWB-CENTENARIO-444C` (preservado do `/com_prefs` antigo) |
| `get radio` | `> 923.125,62.5,8,8` (freq/SF/CR preservados) |
| `stats-radio` | rádio inicializado, `last_rssi`/`last_snr` já com pacotes recebidos |
| Console USB | responde comandos |
| Display | acende e mostra as 5 linhas com rolagem |
| Rede | um Heltec V4 como companion logou pela mesh no C6L e operou normalmente |

## 5. Como recompilar

```bash
python3 -m venv .venv
.venv/bin/pip install platformio

export PLATFORMIO_CORE_DIR="$PWD/.pio-core"      # opcional: evita gravar em ~/.platformio
export PLATFORMIO_SETTING_ENABLE_TELEMETRY=no

.venv/bin/pio run -e m5stack_unit_c6l_repeater
.venv/bin/pio run -e m5stack_unit_c6l_companion_radio_usb
.venv/bin/pio run -e m5stack_unit_c6l_companion_radio_ble
.venv/bin/pio run -e m5stack_unit_c6l_room_server

# binário "tudo junto" (merged):
.venv/bin/pio run -e m5stack_unit_c6l_repeater -t mergebin
```

Saída: `.pio/build/<env>/firmware.bin`, `bootloader.bin`, `partitions.bin` e
`firmware-merged.bin`. O `merge-bin.py` foi ajustado para escapar caminhos com
espaço no nome.

Aplicar as mudanças deste repositório em um clone limpo do MeshCore:

```bash
git clone https://github.com/meshcore-dev/MeshCore.git
cd MeshCore && git checkout 75b04ef06def54b348400cb1b138afb6749ffd4f
git apply ../patches/meshcore-unit-c6l-v1.18.0.patch
```

## 6. Estrutura do repositório

```
variants/m5stack_unit_c6l/
├── M5StackUnitC6LBoard.h     # board: PI4IO, botão, buzzer, OTA A/B
├── target.h / target.cpp     # SPI compartilhado, rádio, display
├── platformio.ini            # envs: repeater, companion usb/ble, room server
├── repeater/UITask.{h,cpp}   # UI 64x48 do repeater (com rolagem)
└── companion/UITask.{h,cpp}  # UI 64x48 do companion
src/helpers/ui/SSD1306SPIDisplay.{h,cpp}   # driver do OLED no SPI compartilhado
firmware_*/                   # binários por modo, no formato do M5Burner
patches/                      # diff completo sobre o MeshCore 75b04ef
tools/                        # scripts de gravação
```

## 7. Limitações conhecidas

- **Sem GPS**: o Grove (GPIO4/5) fica livre; `GPS_RX/TX=4/5` está definido apenas
  para compatibilidade, não há módulo GPS na placa.
- **4 MB de 16 MB**: a tabela `min_spiffs` usa só os primeiros 4 MB dos 16 MB do
  C6L. Sobra espaço não utilizado — de propósito, para manter OTA A/B.
- **Bateria**: `stats-core` reporta `battery_mv: 0` porque a placa não tem
  divisor de bateria ligado a um ADC acessível ao firmware.
- **Display 64x48**: UI enxuta (5 linhas, sem menus), auto-off de 20 s; o botão
  religa.
- **WiFi OTA desligado** (`DISABLE_WIFI_OTA=1`): atualização só por USB.
- A variante companion BLE usa ~50% da RAM; o repeater, ~9%.

## 8. Créditos, fontes e licença

Veja **[CREDITS.md](CREDITS.md)** para o detalhamento do que veio de cada fonte.
Resumo:

- [MeshCore](https://github.com/meshcore-dev/MeshCore) — firmware base, **MIT**
  (© 2025 Scott Powell / rippleradios.com).
- [meshtastic-firmware](https://github.com/m5stack/meshtastic-firmware) —
  variante `m5stack_unitc6l`, usada como **referência factual** de pinagem e
  registradores do PI4IO (GPL-3.0; nenhum código foi copiado, apenas valores de
  hardware — ver a discussão em `CREDITS.md`).
- [TheRealHaoLiu/MeshCore-M5Burner-UnitC6L](https://github.com/TheRealHaoLiu/MeshCore-M5Burner-UnitC6L)
  — primeiro porte do C6L (**MIT**), base do `M5StackUnitC6LBoard`, do driver do
  display e do formato do pacote M5Burner.
- [Documentação do M5Stack Unit C6L](https://docs.m5stack.com/en/unit/Unit_C6L)
  e o PR [meshcore-dev/MeshCore#3100](https://github.com/meshcore-dev/MeshCore/pull/3100)
  (origem da variante que foi corrigida aqui).

Licença deste repositório: **MIT**, a mesma do MeshCore — veja
[license.txt](license.txt).

---

## English summary

Firmware port of **MeshCore v1.18.0** to the **M5Stack Unit C6L** (ESP32-C6 +
SX1262). The variant that ships upstream has wrong hardware definitions (I2C on
16/17, no PI4IO expander, no RF switch/LNA control, wrong TCXO, no OLED, no
USB-CDC console). This fork fixes all of that using the pinout and PI4IO
register sequence from the latest official Meshtastic variant for the same
board, adds an SSD1306 64x48 SPI driver and a compact UI with horizontal
marquee, and ships prebuilt binaries in the M5Burner layout (repeater,
companion USB, companion BLE, room server). Verified on real hardware,
upgrading from MeshCore 1.11.0 without erasing (identity, keys and radio config
preserved). Licensed MIT, same as MeshCore.
