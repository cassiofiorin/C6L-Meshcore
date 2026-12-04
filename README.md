# MeshCore para o M5Stack Unit C6L

*Português* · [English](#meshcore-for-the-m5stack-unit-c6l)

[![Unit C6L checks](https://github.com/cassiofiorin/C6L-Meshcore/actions/workflows/c6l-checks.yml/badge.svg)](https://github.com/cassiofiorin/C6L-Meshcore/actions/workflows/c6l-checks.yml)
[![M5Burner](https://img.shields.io/badge/M5Burner-MeshCore%20Unit%20C6L-009688)](https://burner.m5stack.com/share/firmware/T9VPWL)

**MeshCore v1.19.0** compilado e ajustado para o **M5Stack Unit C6L**
(ESP32-C6 + SX1262 868/915 MHz), com **display OLED 0,66" 64x48**, botão, buzzer
e LED RGB funcionando.

Este repositório é um fork do [MeshCore](https://github.com/meshcore-dev/MeshCore)
na tag [`repeater-v1.19.0`](https://github.com/meshcore-dev/MeshCore/releases)
(commit `a2921870`, 03/12/2026 — é exatamente onde o `main` do upstream está),
com a variante `variants/m5stack_unit_c6l` **reescrita** para bater com o
hardware real da placa.

O hardware de referência usado foi o da variante **Meshtastic** mais recente
para a mesma placa
([`variants/esp32c6/m5stack_unitc6l`](https://github.com/m5stack/meshtastic-firmware/tree/e5a2ce54e74f6cfaec8e44c43764fa062b1b862b/variants/esp32c6/m5stack_unitc6l)),
que é a fonte mais confiável de pinagem e do expansor I2C desta unit.

![MeshCore Unit C6L](docs/c6l-cover.png)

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
[M5Stack-Firmware](https://github.com/m5stack/M5Stack-Firmware). O passo a passo
para publicar no M5Burner está em **[PUBLISHING.md](PUBLISHING.md)**.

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
linha de versão (`v1.19.0 (3 Dec 2026)`) não cabem, então passam por um
**marquee horizontal**: fica parado ~1,2 s, rola 1 px a cada 80 ms até mostrar o
fim, para ~1,2 s e recomeça. As linhas curtas ficam fixas. O quadro roda a 80 ms
e a tela apaga depois de 20 s (qualquer clique no botão religa e reinicia a
rolagem).

```
CWB-CENTENARIO…   <- nome (rola)
923.125           <- freq (MHz)
SF8 BW62.5        <- SF e BW (kHz)
CR8 USB           <- CR e bateria ("USB" quando não há leitura de ADC)
v1.19.0 (3 De…   <- versão + data (rola)
```

## 3. Instalação

### Opção A — M5Burner (recomendado)

Entrada publicada: **[MeshCore Unit C6L](https://burner.m5stack.com/share/firmware/T9VPWL)**
(no M5Burner, share code `T9VPWL`). Hoje essa entrada contém o modo
**Repeater**; os outros três modos ainda estão nas pastas `firmware_*/` e no
release até cada entrada ser aprovada — para eles use a Opção B.

1. Abra o **M5Burner** (desktop ou <https://burner.m5stack.com>) e conecte o
   C6L por USB-C.
2. Escolha o firmware **MeshCore Unit C6L**, a versão **1.19.0** e o modo
   (Repeater / Companion USB / Companion BLE / Room Server). Se a loja ainda
   mostrar 1.18.0, é porque a nova versão está na fila de aprovação — use a
   Opção B (esptool) para essas roles.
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
| `ver` | `v1.19.0 (Build: 3 Dec 2026)` |
| `Repeater ID` | `444C58D4...3E611233` — **o mesmo do 1.11.0** (identidade preservada) |
| `get name` | `CWB-CENTENARIO-444C` (preservado do `/com_prefs` antigo) |
| `get radio` | `> 923.125,62.5,8,8` (freq/SF/CR preservados) |
| `stats-radio` | rádio inicializado, `last_rssi`/`last_snr` já com pacotes recebidos |
| Console USB | responde comandos |
| Display | acende e mostra as 5 linhas com rolagem |
| Dados no SPIFFS | `0x3D0000` lido antes e depois da gravação: **SHA-256 idêntico** (chave, nome, contatos e prefs intactos) |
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

Clone este repositório e compile direto:

```bash
git clone https://github.com/cassiofiorin/C6L-Meshcore.git
cd C6L-Meshcore
pio run -e M5Stack_Unit_C6L_repeater
```

## 6. Estrutura do repositório

```
variants/m5stack_unit_c6l/
├── UnitC6LBoard.h            # board: PI4IO, botão, buzzer, OTA A/B
├── target.h / target.cpp     # SPI compartilhado, rádio, display
├── platformio.ini            # envs: repeater, companion usb/ble, room server
└── repeater/UITask.{h,cpp}   # UI 64x48 do repeater (cinco linhas, com rolagem)
src/helpers/ui/SSD1306SPIDisplay.{h,cpp}   # driver do OLED no SPI compartilhado
src/helpers/ui/Marquee.{h,cpp}             # aritmética da rolagem (com testes)
firmware_*/                   # binários por modo, no formato do M5Burner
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
- **Build não é reproduzível bit a bit**: o caminho absoluto do workspace e a
  data entram no binário, então recompilar gera outro SHA-256 (funcionalmente
  igual). Os binários da release são os que foram gravados no aparelho.
- **Procedência dos binários**: as quatro imagens da release `c6l-v1.19.0` (e a
  entrada `T9VPWL` do M5Burner) saíram do código de **`40f0d3d`** (28/nov), que
  continua sendo o código da `main` — todos os commits seguintes mexeram só em
  CI e documentação. Os quatro `merged.bin` trazem a tabela `min_spiffs`, o app
  em `0x10000` e terminam antes de `0x3D0000`, então nenhum deles escreve na
  região de identidade/prefs.
- **`main` × PRs**: as melhorias de código (pinos nomeados do PI4IO, remoção do
  `spi_initialized` global, `Marquee` isolado com testes, `startFrame()`
  respeitando a cor de fundo) estão nos branches dos PRs #3994/#3995 e no branch
  empilhado do display, ainda **não** reconciliadas aqui. Os binários acima são
  anteriores a elas; quando os PRs entrarem, as imagens são regeradas.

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
  — primeiro porte do C6L (**MIT**), base do `UnitC6LBoard`, do driver do
  display e do formato do pacote M5Burner.
- [Documentação do M5Stack Unit C6L](https://docs.m5stack.com/en/unit/Unit_C6L)
  e o PR [meshcore-dev/MeshCore#3100](https://github.com/meshcore-dev/MeshCore/pull/3100)
  (origem da variante que foi corrigida aqui).

Licença deste repositório: **MIT**, a mesma do MeshCore — veja
[license.txt](license.txt).

---

## 9. Contribuições enviadas para o upstream

Estas correções não ficam presas neste fork. Três mudanças foram preparadas
para o [meshcore-dev/MeshCore](https://github.com/meshcore-dev/MeshCore) (base
`dev`, rebaseada em 04/12/2026 sobre a tag `repeater-v1.19.0`), a partir do branch [`cassiofiorin/MeshCore`](https://github.com/cassiofiorin/MeshCore):

| PR | O que faz | Branch |
| --- | --- | --- |
| [#3994](https://github.com/meshcore-dev/MeshCore/pull/3994) | corrige o hardware do Unit C6L na variante oficial: I2C 10/8, NeoPixel GPIO2, TCXO 3,0 V, sem `SX126X_RXEN`, expansor PI4IO (botão, RF switch, LNA, reset), console USB-CDC, flash de 16 MB declarada (mantendo o layout de 4 MB) e os defines mortos de GPS removidos; nomes para os pinos do PI4IO em vez de máscaras cruas | `fix/c6l-hardware` |
| [#3995](https://github.com/meshcore-dev/MeshCore/pull/3995) | faz rolar as linhas que não cabem no display (aritmética do marquee isolada em `src/helpers/ui/Marquee.{h,cpp}` com 10 testes no env `native`) e liga a tela pelo `MainBoard::isButtonPressed()` | `feat/small-display-ui` |
| *(a abrir)* | driver SSD1306 em SPI (`src/helpers/ui/SSD1306SPIDisplay`) e o env de display do C6L | `feat/c6l-display` |

O PR do display é empilhado sobre #3994 e só deve ser aberto depois que ele
entrar: sozinho ele não tem valor para as outras placas.

Há **sete PRs abertos** mexendo nessa variante (#1875, #1884, #1885, #3089,
#3100, #3157 e #3994), sobrepostos entre si. Em 01/12/2026 deixei
[um comentário de consolidação no #3994](https://github.com/meshcore-dev/MeshCore/pull/3994#issuecomment-7326965950)
com o que cada um faz de fato, a armadilha do `default_16MB.csv` (perde a
identidade do nó) e a proposta de absorver #3089/#3157/#3099.

Os binários deste repositório são compilados **a partir da tag
`repeater-v1.19.0`** (o mesmo ponto em que o `main` do upstream está), com os
três branches acima mais a UI de cinco linhas da variante — ou seja, o código
daqui e o dos PRs é o mesmo. Se os PRs forem aceitos, a variante oficial passa
a produzir exatamente este resultado.

---

# MeshCore for the M5Stack Unit C6L

*[Português](#meshcore-para-o-m5stack-unit-c6l)* · English

**MeshCore v1.19.0** built and tuned for the **M5Stack Unit C6L**
(ESP32-C6 + SX1262 868/915 MHz), with the **0.66" 64x48 OLED** display, button,
buzzer and RGB LED all working.

This repository is a fork of [MeshCore](https://github.com/meshcore-dev/MeshCore)
at commit [`75b04ef`](https://github.com/meshcore-dev/MeshCore/commit/75b04ef06def54b348400cb1b138afb6749ffd4f)
(`repeater-v1.19.0` tag, commit `a2921870`, 3 Dec 2026 — exactly where upstream
`main` points), with the
`variants/m5stack_unit_c6l` variant **rewritten** to match the board's real
hardware.

The hardware reference used was the most recent **Meshtastic** variant for the
same board
([`variants/esp32c6/m5stack_unitc6l`](https://github.com/m5stack/meshtastic-firmware/tree/e5a2ce54e74f6cfaec8e44c43764fa062b1b862b/variants/esp32c6/m5stack_unitc6l)),
which is the most reliable source of the pinout and of the I2C expander on this
unit.

![MeshCore Unit C6L](docs/c6l-cover.png)

> **Status:** built and **verified on real hardware** (repeater, flashed over
> MeshCore 1.11.0 without erasing — identity, keys and radio configuration
> preserved). Details in the [Verified on hardware](#verified-on-hardware)
> section.

---

## Contents

| Mode | Binary | Display |
|---|---|---|
| **Repeater** (main use) | `firmware_repeater/` | yes, with marquee |
| Companion Radio USB | `firmware_companion_radio_usb/` | yes |
| Companion Radio BLE | `firmware_companion_radio/` | yes |
| Room Server | `firmware_room_server/` | headless |

Each folder holds the package in the M5Burner format:

```
firmware_repeater/
├── bootloader_0x0.bin         # bootloader       (write at 0x0)
├── partitions_0x8000.bin      # partition table  (write at 0x8000)
├── firmware_0x10000.bin       # application      (write at 0x10000)
└── m5stack_unit_c6l_repeater.bin  # all together (write at 0x0 ↔ merged)
```

There is also `m5burner.json` at the root, in the format accepted by the
[M5Stack-Firmware](https://github.com/m5stack/M5Stack-Firmware) catalogue. The
step-by-step for publishing to M5Burner is in **[PUBLISHING.md](PUBLISHING.md)**.

---

## 1. What was fixed relative to the upstream C6L variant

The `variants/m5stack_unit_c6l` variant that already existed in MeshCore had
guessed hardware (probably a merge from another board). This port fixes:

| Item | Upstream (wrong) | This firmware (same as Meshtastic) |
|---|---|---|
| I2C (PI4IO expander) | SDA 16 / SCL 17 | **SDA 10 / SCL 8** |
| SX1262 TCXO | 1.8 V | **3.0 V** |
| TX LED | `P_LORA_TX_LED=15` (collides with the OLED RST) | **WS2812C NeoPixel on GPIO2** |
| `SX126X_RXEN` | GPIO 5 (collides with Grove/GPS TX) | **removed** (the RF switch is PI4IO P6) |
| Button | did not exist | **PI4IO P0** (same read as Meshtastic) |
| RF switch / LNA / LoRa reset | did not exist | **PI4IO P6 (ANT_SW), P5 (LNA_EN), P7 (NRST)** |
| OLED | did not exist | **SSD1306 64x48 SPI** (CS 6, DC 18, RST 15) |
| Buzzer | existed (GPIO 11) | kept (GPIO 11) |
| Console | `Serial` on UART0 (silent on USB) | **native USB-CDC** (`ARDUINO_USB_MODE` + `ARDUINO_USB_CDC_ON_BOOT`) |

Two build fixes that are not hardware:

- **USB-CDC console**: the build inherited `Serial` on UART0, which leads nowhere
  on this unit (the USB-Serial/JTAG is the only reachable console). Without it
  the device worked, but the USB port stayed **silent**.
- **`build_src_filter`**: `companion/` and `repeater/` are kept out of the base
  filter, otherwise the companion UI is compiled into the repeater (and vice
  versa).

## 2. Unit C6L hardware

```
ESP32-C6
├── SPI2 (shared): SCK 20, MISO 22, MOSI 21
├── SX1262: NSS 23, DIO1 7, BUSY 19, RESET through PI4IO P7
├── OLED SSD1306 64x48: CS 6, DC 18, RST 15 (same SPI2)
├── I2C: SDA 10, SCL 8
│    └── PI4IOE5V6408 @ 0x43
│         ├── P0 = BOOT button (active low)
│         ├── P5 = LNA_EN
│         ├── P6 = ANT_SW (RF switch)
│         └── P7 = NRST (SX1262 reset)
├── GPIO2  = WS2812C NeoPixel (TX)
├── GPIO11 = buzzer
└── Grove  = GPIO4 / GPIO5
```

The OLED and the SX1262 share the same SPI bus. The display driver does **not**
call `SPI.begin()`; it waits for `radio_init()` to initialise the bus
(`lazyInit()`), otherwise radio and display fight over SPI at boot.

### Marquee on the 64x48 display

At `textSize 1` about 10 characters fit per line (64 px / 6 px). The node name
and the version line (`v1.19.0 (3 Dec 2026)`) do not fit, so they go through a
**horizontal marquee**: hold for ~1.2 s, scroll 1 px every 80 ms until the end is
shown, hold for ~1.2 s and start over. Short lines stay fixed. The frame runs at
80 ms and the screen turns off after 20 s (any button press turns it back on and
restarts the scrolling).

```
CWB-CENTENARIO…   <- name (scrolls)
923.125           <- freq (MHz)
SF8 BW62.5        <- SF and BW (kHz)
CR8 USB           <- CR and battery ("USB" when there is no ADC reading)
v1.19.0 (3 De…   <- version + date (scrolls)
```

## 3. Installation

### Option A — M5Burner (recommended)

Published entry: **[MeshCore Unit C6L](https://burner.m5stack.com/share/firmware/T9VPWL)**
in M5Burner (share code `T9VPWL`). That entry currently carries the **Repeater**
mode; the other three modes still live in the `firmware_*/` folders and in the
release until each entry is approved — use Option B for those.

1. Open **M5Burner** (desktop or <https://burner.m5stack.com>) and connect the
   C6L over USB-C.
2. Choose the **MeshCore Unit C6L** firmware, version **1.19.0** and the mode
   (Repeater / Companion USB / Companion BLE / Room Server). If the store still
   shows 1.18.0, the new version is in the approval queue — use Option B
   (esptool) for those roles.
3. **Coming from Meshtastic or another firmware:** enable the flash erase option
   (`Erase`), because the partition layout and the NVS/SPIFFS leftovers are
   different.
4. **Coming from an earlier MeshCore (1.11.x / 1.14.x):** do **not** erase
   anything. The package writes at `0x0` and does not touch SPIFFS (`0x3D0000`),
   so identity, keys and preferences keep working.

### Option B — esptool (command line)

```bash
# Linux/macOS
./tools/flash.sh /dev/ttyACM0 repeater      # or companion-usb | companion-ble | room-server

# Windows
tools\flash.bat COM5 repeater
```

Or manually, always writing the "all together" binary at `0x0`:

```bash
esptool.py --chip esp32c6 -p /dev/ttyACM0 -b 460800 \
  write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB \
  0x0 firmware_repeater/m5stack_unit_c6l_repeater.bin
```

Notes:

- `m5stack_unit_c6l_<mode>.bin` already includes the bootloader (`0x0`),
  partition table (`0x8000`), `boot_app0` (`0xE000`) and application (`0x10000`).
  It is the file to write **at `0x0`**.
- If esptool does not sync: unplug, run the command and reconnect the USB during
  "Connecting...". The C6 uses the ESP32-C6's native USB-Serial/JTAG, so the
  reset is automatic.
- To go back to Meshtastic later, use <https://flasher.meshtastic.org/> (and
  erase the flash, since the layout is different).

Partitions (`min_spiffs.csv`, 4 MB):

```
0x0000  bootloader
0x8000  partition table
0xE000  boot_app0 (selects ota_0)
0x10000 app0     (1.92 MB)  <- firmware
0x1F0000 app1    (1.92 MB)  <- OTA A/B
0x3D0000 spiffs  (128 KB)   <- identity, keys, prefs
0x3F0000 coredump
```

### OTA A/B update (button)

The firmware has two application partitions (`app0`/`app1`) and the **BOOT
button** (PI4IO P0) works as a selector:

- Hold the button for ~0.5 s **during boot** (when powering on/plugging USB):
  - 2 rising beeps (1000/1500 Hz) → switched to the other partition and reboots;
  - 3 short beeps (200 Hz) → the other partition has no valid firmware.
- To really update, write the "all together" package at `0x0` (simplest and
  safest; `boot_app0` points back to `app0`).

## 4. Configuring the repeater

The repeater has no BLE: configuration is over the USB console (115200 8N1) or
by remote admin over the mesh (admin password). Use `screen`, `minicom`, PuTTY,
`arduino-cli monitor`, etc.

```
ver                        # version + build date
board                      # should answer: M5Stack Unit C6L
set name C6L Repeater
set radio 923.125,62.5,8,8 # freq,bw,sf,cr (reboot to apply)
set tx 22                  # power in dBm
password YOUR_PASSWORD     # change the default "password"
set repeat on              # forwards packets (default on)
powersaving on             # light sleep when idle
advert                     # send an advertisement now
stats-core / stats-radio   # diagnostics
```

The network name (freq/BW/SF/CR) must be **identical** to the rest of your
MeshCore mesh. The firmware default is 869.618 MHz / BW 62.5 / SF8 / CR5
(Europe); adjust for your region.

> Opening the USB-CDC port **resets** the ESP32-C6 (`rst:0x15 USB_UART_HPSYS`):
> that is normal, the boot log and the `Repeater ID` reappear on every connection
> and `uptime_secs` restarts.

## Verified on hardware

Flashed onto a C6L running MeshCore **1.11.0**, on top, **without erasing**:

| Check | Result |
|---|---|
| `ver` | `v1.19.0 (Build: 3 Dec 2026)` |
| `Repeater ID` | `444C58D4...3E611233` — **the same as 1.11.0** (identity preserved) |
| `get name` | `CWB-CENTENARIO-444C` (preserved from the old `/com_prefs`) |
| `get radio` | `> 923.125,62.5,8,8` (freq/SF/CR preserved) |
| `stats-radio` | radio initialised, `last_rssi`/`last_snr` already with received packets |
| USB console | answers commands |
| Display | turns on and shows the 5 lines with scrolling |
| SPIFFS data | `0x3D0000` read before and after flashing: **identical SHA-256** (key, name, contacts and prefs intact) |
| Network | a Heltec V4 as a companion logged into the C6L over the mesh and operated normally |

## 5. How to rebuild

```bash
python3 -m venv .venv
.venv/bin/pip install platformio

export PLATFORMIO_CORE_DIR="$PWD/.pio-core"      # optional: keeps PlatformIO out of ~/.platformio
export PLATFORMIO_SETTING_ENABLE_TELEMETRY=no

.venv/bin/pio run -e m5stack_unit_c6l_repeater
.venv/bin/pio run -e m5stack_unit_c6l_companion_radio_usb
.venv/bin/pio run -e m5stack_unit_c6l_companion_radio_ble
.venv/bin/pio run -e m5stack_unit_c6l_room_server

# "all together" binary (merged):
.venv/bin/pio run -e m5stack_unit_c6l_repeater -t mergebin
```

Output: `.pio/build/<env>/firmware.bin`, `bootloader.bin`, `partitions.bin` and
`firmware-merged.bin`. `merge-bin.py` was adjusted to escape paths with spaces in
their name.

Clone this repository and build from it:

```bash
git clone https://github.com/cassiofiorin/C6L-Meshcore.git
cd C6L-Meshcore
pio run -e M5Stack_Unit_C6L_repeater
```

## 6. Repository structure

```
variants/m5stack_unit_c6l/
├── UnitC6LBoard.h            # board: PI4IO, button, buzzer, OTA A/B
├── target.h / target.cpp     # shared SPI, radio, display
├── platformio.ini            # envs: repeater, companion usb/ble, room server
└── repeater/UITask.{h,cpp}   # 64x48 repeater UI (five lines, with marquee)
src/helpers/ui/SSD1306SPIDisplay.{h,cpp}   # OLED driver on the shared SPI
src/helpers/ui/Marquee.{h,cpp}             # scroll arithmetic (unit tested)
firmware_*/                   # per-mode binaries, in the M5Burner format
tools/                        # flashing scripts
```

## 7. Known limitations

- **No GPS**: the Grove (GPIO4/5) is free; `GPS_RX/TX=4/5` is defined only for
  compatibility, there is no GPS module on the board.
- **4 MB of 16 MB**: the `min_spiffs` table uses only the first 4 MB of the
  C6L's 16 MB. Space is left unused — on purpose, to keep OTA A/B.
- **Battery**: `stats-core` reports `battery_mv: 0` because the board has no
  battery divider connected to an ADC reachable by the firmware.
- **64x48 display**: lean UI (5 lines, no menus), 20 s auto-off; the button turns
  it back on.
- **WiFi OTA off** (`DISABLE_WIFI_OTA=1`): updates only over USB.
- The companion BLE variant uses ~50% of the RAM; the repeater, ~9%.
- **The build is not bit-for-bit reproducible**: the absolute workspace path and
  the date go into the binary, so rebuilding produces another SHA-256
  (functionally identical). The release binaries are the ones flashed onto the
  device.
- **Where the binaries come from**: the four images in the `c6l-v1.19.0` release
  (and the `T9VPWL` M5Burner entry) were built from the code at **`40f0d3d`**
  (Nov 28), which is still the code on `main` — every commit since then touched
  only CI and documentation. All four `merged.bin` carry the `min_spiffs` table,
  the app at `0x10000`, and stop before `0x3D0000`, so none of them writes to the
  identity/prefs region.
- **`main` vs the PRs**: the code improvements (named PI4IO pins, no global
  `spi_initialized`, `Marquee` split out with tests, `startFrame()` honouring the
  background colour) live on the #3994/#3995 branches and the stacked display
  branch, **not** here yet. The images above predate them; once the PRs land, the
  images get rebuilt.

## 8. Credits, sources and license

See **[CREDITS.md](CREDITS.md)** for the breakdown of what came from each source.
Summary:

- [MeshCore](https://github.com/meshcore-dev/MeshCore) — base firmware, **MIT**
  (© 2025 Scott Powell / rippleradios.com).
- [meshtastic-firmware](https://github.com/m5stack/meshtastic-firmware) — the
  `m5stack_unitc6l` variant, used as a **factual reference** for the pinout and
  the PI4IO registers (GPL-3.0; no code was copied, only hardware values — see
  the discussion in `CREDITS.md`).
- [TheRealHaoLiu/MeshCore-M5Burner-UnitC6L](https://github.com/TheRealHaoLiu/MeshCore-M5Burner-UnitC6L)
  — first C6L port (**MIT**), basis of `UnitC6LBoard`, of the display
  driver and of the M5Burner package format.
- [M5Stack Unit C6L documentation](https://docs.m5stack.com/en/unit/Unit_C6L)
  and PR [meshcore-dev/MeshCore#3100](https://github.com/meshcore-dev/MeshCore/pull/3100)
  (origin of the variant fixed here).

License of this repository: **MIT**, the same as MeshCore — see
[license.txt](license.txt).

## 9. Upstream contributions

These fixes are not trapped in this fork. Three changes are queued for
[meshcore-dev/MeshCore](https://github.com/meshcore-dev/MeshCore) (base `dev`),
from the [`cassiofiorin/MeshCore`](https://github.com/cassiofiorin/MeshCore) fork:

| PR | What it does | Branch |
| --- | --- | --- |
| [#3994](https://github.com/meshcore-dev/MeshCore/pull/3994) | fixes the Unit C6L hardware in the official variant: I2C 10/8, NeoPixel GPIO2, 3.0 V TCXO, no `SX126X_RXEN`, the PI4IO expander (button, RF switch, LNA, reset), the USB-CDC console, the 16 MB flash declared (keeping the 4 MB layout) and the dead GPS defines removed; names the PI4IO pins instead of raw bit masks | `fix/c6l-hardware` |
| [#3995](https://github.com/meshcore-dev/MeshCore/pull/3995) | scrolls status lines that do not fit the display (marquee math split into `src/helpers/ui/Marquee.{h,cpp}` with 10 tests in the `native` env) and wakes the screen through `MainBoard::isButtonPressed()` | `feat/small-display-ui` |
| *(to be opened)* | the SPI SSD1306 driver (`src/helpers/ui/SSD1306SPIDisplay`) plus the C6L display build env | `feat/c6l-display` |

The display PR is stacked on #3994 and should only be opened once that one
lands: on its own it is of no use to other boards.

**Seven PRs** currently touch this variant (#1875, #1884, #1885, #3089, #3100,
#3157 and #3994), overlapping each other. On 2026-12-01 I left
[a consolidation comment on #3994](https://github.com/meshcore-dev/MeshCore/pull/3994#issuecomment-7326965950)
with what each one actually changes, the `default_16MB.csv` trap (it loses the
node's identity) and a proposal to absorb #3089/#3157/#3099.

The binaries in this repository are built **from the `repeater-v1.19.0` tag**
(the same point upstream `main` is at), with the three branches above plus the
variant's five-line UI — so the code here and the code in the PRs is the same.
If the PRs land, the official variant will produce exactly this result.
