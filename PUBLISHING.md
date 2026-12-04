# Publicação no M5Burner

*Português* · [English](#publishing-to-m5burner)

Este guia cobre como publicar o **MeshCore Unit C6L** no M5Burner. Tudo o que dá
para preparar já está no repositório:

| Item | Onde |
|---|---|
| Binário por modo (formato aceito pelo site) | `firmware_repeater/m5stack_unit_c6l_repeater.bin`, `firmware_companion_radio_usb/…`, `firmware_companion_radio/…`, `firmware_room_server/…` |
| Capa | [`docs/c6l-cover.png`](c6l-cover.png) (640x480) |
| Checksums | [`SHA256SUMS.txt`](../SHA256SUMS.txt) |
| Release com binários | <https://github.com/cassiofiorin/C6L-Meshcore/releases/tag/c6l-v1.19.0> |
| Manifesto (catálogo antigo/desktop) | [`m5burner.json`](../m5burner.json) |

> **Mudança importante:** o M5Burner **desktop** será descontinuado em
> **1º de janeiro de 2027** e o caminho oficial passou a ser o site
> <https://burner.m5stack.com>, que grava o firmware pelo navegador
> (WebSerial, Chrome/Edge). O upload de firmware próprio também é feito pelo
> site, na área **Developer**. A documentação da M5Stack
> ([Publish Firmware](https://docs.m5stack.com/en/uiflow/m5burner/publish)) ainda
> descreve o app desktop — os campos são os mesmos.

---

## Caminho A — site burner.m5stack.com (recomendado)

Requisitos: conta M5Stack (a mesma do fórum/loja), navegador **Chrome ou Edge**
(WebSerial) e os arquivos abaixo em mãos.

### Passo a passo

1. Abra <https://burner.m5stack.com> e faça login (botão no canto superior
   direito). O site usa a conta da comunidade M5Stack.
2. Clique no seu **avatar** (canto superior direito) → **My homepage**. Isso abre
   a área de desenvolvedor em `/developer`, com a seção **Your uploaded
   firmware**.
3. Clique em **Upload firmware** (ou vá direto a
   `/developer/firmware/upload`).
4. Preencha o formulário — são dados do *projeto* e da *versão*:

   | Campo | O que colocar |
   |---|---|
   | **Name** | `MeshCore Unit C6L` |
   | **Description** | texto EN ou PT abaixo (o site aceita texto longo) |
   | **Categories** | escolha as que existirem: `Repeater`, `LoRa`, `Mesh`, `Communication`, `Firmware` |
   | **Device models** | `M5Stack Unit C6L` se estiver na lista. Se não estiver, escolha o modelo ESP32-C6 mais próximo (ex.: *ESP32-C6 DevKit*) e diga no texto que a placa é a Unit C6L — a lista é curada pela M5Stack |
   | **Version** | `1.19.0` |
   | **Version description** | resumo da versão (ex.: "MeshCore v1.19.0 for the M5Stack Unit C6L — fixed hardware variant, 64x48 OLED UI") |
   | **Source URL** | `https://github.com/cassiofiorin/C6L-Meshcore` |
   | **Firmware (.bin)** | `firmware_repeater/m5stack_unit_c6l_repeater.bin` — **um único `.bin`**, o "tudo junto" que se grava em `0x0` |
   | **Cover** | `docs/c6l-cover.png` |
   | **Visibility** | público (se houver a opção) |

5. Clique em **Submit**. A versão entra na **fila de revisão** da M5Stack
   (`pending`). Enquanto estiver pendente ela **não** aparece na busca pública;
   você pode **Withdraw pending release** para voltar a rascunho privado sem
   perder o arquivo.
6. Depois da aprovação (`published`), a entrada aparece na busca/lista do
   Burner. O botão **Share** gera um **Share Code**: a página pública fica em
   `https://burner.m5stack.com/share/firmware/XXXXXX`, e os compartilhamentos
   ficam listados em `/developer/shares`.

### Description pronta (EN)

```
MeshCore v1.19.0 for the M5Stack Unit C6L (ESP32-C6 + SX1262).

Hardware definitions fixed against the official Meshtastic variant: PI4IOE5V6408
expander (button, LNA_EN, ANT_SW, LoRa NRST), I2C on 10/8, TCXO 3.0V, NeoPixel
on GPIO2, SSD1306 64x48 SPI display sharing SPI2 with the radio.

Features: USB-CDC console, 64x48 UI with horizontal scrolling for long names,
A/B OTA partition switch with the BOOT button (hold ~0.5s at power-up).

Modes: Repeater, Companion Radio USB, Companion Radio BLE, Room Server.
Toolchain: PlatformIO / Arduino-ESP32, Meshtastic-compatible pinout.
Source, patch and checksums: https://github.com/cassiofiorin/C6L-Meshcore
```

### Description pronta (PT-BR)

```
MeshCore v1.19.0 para o M5Stack Unit C6L (ESP32-C6 + SX1262).

Pinagem e init do expansor PI4IOE5V6408 corrigidos com base na variante
Meshtastic oficial: botão, LNA_EN, ANT_SW e reset do LoRa pelo expansor, I2C em
10/8, TCXO 3.0V, NeoPixel no GPIO2 e OLED SSD1306 64x48 no SPI2 compartilhado
com o rádio.

Inclui console USB-CDC, interface 64x48 com rolagem horizontal dos nomes longos
e troca de partição OTA A/B pelo botão BOOT.

Modos: Repeater, Companion USB, Companion BLE e Room Server.
Fonte, patch e checksums: https://github.com/cassiofiorin/C6L-Meshcore
```

### Publicar os quatro modos

Cada entrada do Burner aceita **um binário por versão**. Duas opções:

- **Opção 1 (recomendada):** publique **só o repeater** como
  `MeshCore Unit C6L` — é o uso do aparelho — e cite no texto que os outros
  modos estão na release do GitHub.
- **Opção 2:** quatro entradas separadas, uma por modo (repita o upload com o
  `.bin` correspondente):

  | Name | Arquivo |
  |---|---|
  | `MeshCore Unit C6L Repeater` | `firmware_repeater/m5stack_unit_c6l_repeater.bin` |
  | `MeshCore Unit C6L Companion USB` | `firmware_companion_radio_usb/m5stack_unit_c6l_companion_radio_usb.bin` |
  | `MeshCore Unit C6L Companion BLE` | `firmware_companion_radio/m5stack_unit_c6l_companion_radio_ble.bin` |
  | `MeshCore Unit C6L Room Server` | `firmware_room_server/m5stack_unit_c6l_room_server.bin` |

#### Version Description pronta para as outras 3 entradas (EN)

```
MeshCore v1.19.0 companion build for the M5Stack Unit C6L (ESP32-C6 + SX1262).

- Native USB-CDC console, so the host sees the device on the USB port.
- SSD1306 64x48 SPI display sharing SPI2 with the radio; shows link state,
  battery and incoming message alerts.
- Corrected C6L hardware variant (PI4IOE5V6408 expander, I2C 10/8, TCXO 3.0 V,
  NeoPixel on GPIO 2).
- Same radio configuration workflow as the rest of MeshCore; keeps the identity
  and prefs already stored on the device when upgrading.

Sources and license: https://github.com/cassiofiorin/C6L-Meshcore
```

Para o **Companion BLE**, troque a segunda linha por “Native USB-CDC console
plus BLE (NimBLE) for the phone app”; para o **Room Server**, por “Headless room
server build — no display, USB-CDC console only”. O restante serve para os três.

### Atualizar para a próxima versão (ex.: 1.19.0)

1. Gere os binários (`pio run -e … -t mergebin`) e crie a release
   `c6l-v1.19.0` no GitHub.
2. Na sua página `/developer`, abra a entrada do firmware → **Upload a new
   version** (ou `/developer/firmware/<id>/new-version`): mude a **Version** e o
   **changelog**, suba o `.bin` novo.
3. Envie para revisão. Quem já instalou passa a ver a versão nova no Burner; o
   histórico fica em **View all versions**.

---

## Caminho B — catálogo antigo (PR no M5Stack-Firmware)

O repositório <https://github.com/m5stack/M5Stack-Firmware> alimentava a lista do
app desktop antigo. Com o site novo, o catálogo é o próprio
`burner.m5stack.com` e esse PR só faz sentido enquanto o app desktop existir
(até 01/01/2027). Se quiser manter a compatibilidade:

1. Faça um **fork** de `m5stack/M5Stack-Firmware`.
2. Crie `meshcore_unit_c6l/` com o `m5burner.json` daquela entrada e uma
   subpasta `firmware/` com `bootloader_0x0.bin`, `partitions_0x8000.bin` e
   `firmware_0x10000.bin` do modo escolhido.
3. Abra um **Pull Request** descrevendo hardware, modo e o link do repositório.

Depende de revisão humana da M5Stack e pode demorar.

---

## Caminho C — API (não recomendado)

O [`m5-burner-js`](https://github.com/konsumer/m5-burner-js) fala com a API
**antiga** do M5Burner:

```bash
npx -y m5-burner login voce@email.com SUA_SENHA
npx -y m5-burner publish-firmware payload.json --token <token>
```

Com o site novo, a API usada em `/api/*` exige sessão autenticada e o fluxo
passou a ter revisão; o caminho A faz o mesmo trabalho sem depender de API
interna. Se for usar, guarde a senha só no prompt (ela fica no histórico do
shell).

---

## Depois de publicar

- O **Device model** `Unit C6L` já existe no catálogo (a entrada foi publicada
  com ele selecionado), então não é preciso pedir inclusão.
- Guarde o **Share Code** (`https://burner.m5stack.com/share/firmware/XXXXXX`):
  é o link curto para divulgar. O nosso é `T9VPWL`.
- **Editar a descrição de uma entrada publicada volta para a revisão.** O Save
  cria uma *project revision* (`projectRevisionStatus: PENDING`); enquanto ela
  não for aprovada, a página pública continua mostrando o texto antigo — o que
  parece "o salvamento foi ignorado", mas não foi. Verificado em 01/12/2026 na
  entrada `T9VPWL`: `firmwareId 2126801183509884930`,
  `projectRevisionId 2127901182217990145`, status `PENDING`. Escreva a versão
  definitiva antes do Submit e confira `projectRevisionStatus` na lista de
  projetos, não a página pública.
- A gravação pelo site usa WebSerial: o pacote `.bin` é o merged (endereço
  `0x0`), o mesmo que o `flash.sh` grava.
- O firmware é MIT; a página do projeto no Burner deve apontar para o
  repositório, que tem `CREDITS.md` e `license.txt`.

## Checklist

- [x] Binários dos 4 modos gerados e conferidos
- [x] Capa 640x480
- [x] `SHA256SUMS.txt`
- [x] Release pública com binários e patch
- [x] README/CREDITS com descrição, fontes e licença
- [x] Login em <https://burner.m5stack.com>
- [x] **Upload firmware** (Repeater) → preencher → **Submit**
- [x] Aprovado — Share Code **`T9VPWL`** → <https://burner.m5stack.com/share/firmware/T9VPWL>
- [ ] As outras 3 entradas (Companion USB, Companion BLE, Room Server), uma por modo

---

# Publishing to M5Burner

*[Português](#publicação-no-m5burner)* · English

This guide covers how to publish **MeshCore Unit C6L** to M5Burner. Everything
that can be prepared is already in the repository:

| Item | Where |
|---|---|
| Per-mode binary (format accepted by the site) | `firmware_repeater/m5stack_unit_c6l_repeater.bin`, `firmware_companion_radio_usb/…`, `firmware_companion_radio/…`, `firmware_room_server/…` |
| Cover | [`docs/c6l-cover.png`](c6l-cover.png) (640x480) |
| Checksums | [`SHA256SUMS.txt`](../SHA256SUMS.txt) |
| Release with binaries | <https://github.com/cassiofiorin/C6L-Meshcore/releases/tag/c6l-v1.19.0> |
| Manifest (old/desktop catalogue) | [`m5burner.json`](../m5burner.json) |

> **Important change:** the **desktop** M5Burner is being discontinued on
> **January 1, 2027** and the official path is now the site
> <https://burner.m5stack.com>, which flashes from the browser (WebSerial,
> Chrome/Edge). Uploading your own firmware also happens on the site, in the
> **Developer** area. The M5Stack docs
> ([Publish Firmware](https://docs.m5stack.com/en/uiflow/m5burner/publish)) still
> describe the desktop app — the fields are the same.

## Path A — burner.m5stack.com (recommended)

Requirements: an M5Stack account (the same as the forum/store), a **Chrome or
Edge** browser (WebSerial) and the files below.

### Step by step

1. Open <https://burner.m5stack.com> and log in (button in the top right). The
   site uses the M5Stack community account.
2. Click your **avatar** (top right) → **My homepage**. This opens the developer
   area at `/developer`, with the **Your uploaded firmware** section.
3. Click **Upload firmware** (or go straight to `/developer/firmware/upload`).
4. Fill in the form — it is project *and* version data:

   | Field | Value |
   |---|---|
   | **Name** | `MeshCore Unit C6L` |
   | **Description** | the EN/PT text below (long text is accepted) |
   | **Categories** | the ones that exist: `Repeater`, `LoRa`, `Mesh`, `Communication`, `Firmware` |
   | **Device models** | `M5Stack Unit C6L` if listed. If not, pick the closest ESP32-C6 model (e.g. *ESP32-C6 DevKit*) and say in the text that the board is the Unit C6L — the list is curated by M5Stack |
   | **Version** | `1.19.0` |
   | **Version description** | short changelog (e.g. "MeshCore v1.19.0 for the M5Stack Unit C6L — fixed hardware variant, 64x48 OLED UI") |
   | **Source URL** | `https://github.com/cassiofiorin/C6L-Meshcore` |
   | **Firmware (.bin)** | `firmware_repeater/m5stack_unit_c6l_repeater.bin` — a **single `.bin`**, the "all together" image written at `0x0` |
   | **Cover** | `docs/c6l-cover.png` |
   | **Visibility** | public (if offered) |

5. Click **Submit**. The version enters M5Stack's **review queue** (`pending`).
   While pending it does **not** appear in public search; you can use **Withdraw
   pending release** to go back to a private draft without losing the file.
6. Once approved (`published`), the entry shows up in the Burner search/list. The
   **Share** button produces a **Share Code**: the public page is
   `https://burner.m5stack.com/share/firmware/XXXXXX`, and your shares are listed
   at `/developer/shares`.

Use the ready-made **Description (EN)** block from the Portuguese section above —
it is the same text.

### Publishing the four modes

Each Burner entry takes **one binary per version**. Two options:

- **Option 1 (recommended):** publish **only the repeater** as
  `MeshCore Unit C6L` — that is the device's role — and mention in the text that
  the other modes are in the GitHub release.
- **Option 2:** four separate entries, one per mode (repeat the upload with the
  matching `.bin`):

  | Name | File |
  |---|---|
  | `MeshCore Unit C6L Repeater` | `firmware_repeater/m5stack_unit_c6l_repeater.bin` |
  | `MeshCore Unit C6L Companion USB` | `firmware_companion_radio_usb/m5stack_unit_c6l_companion_radio_usb.bin` |
  | `MeshCore Unit C6L Companion BLE` | `firmware_companion_radio/m5stack_unit_c6l_companion_radio_ble.bin` |
  | `MeshCore Unit C6L Room Server` | `firmware_room_server/m5stack_unit_c6l_room_server.bin` |

Ready-to-paste **Version Description** blocks for the companion and room-server
entries are in the Portuguese section above (the text is in English, one variant
per mode).

### Updating to the next version (e.g. 1.19.0)

1. Build the binaries (`pio run -e … -t mergebin`) and create the `c6l-v1.19.0`
   release on GitHub.
2. On your `/developer` page, open the firmware entry → **Upload a new version**
   (or `/developer/firmware/<id>/new-version`): change **Version** and the
   **changelog**, upload the new `.bin`.
3. Submit for review. Users who already installed it see the new version in the
   Burner; the history is under **View all versions**.

## Path B — old catalogue (PR to M5Stack-Firmware)

The <https://github.com/m5stack/M5Stack-Firmware> repository fed the old desktop
app list. With the new site the catalogue is `burner.m5stack.com` itself, so this
PR only makes sense while the desktop app exists (until 2027-01-01). If you want
to keep compatibility:

1. **Fork** `m5stack/M5Stack-Firmware`.
2. Create `meshcore_unit_c6l/` with that entry's `m5burner.json` and a
   `firmware/` subfolder holding `bootloader_0x0.bin`, `partitions_0x8000.bin`
   and `firmware_0x10000.bin` for the chosen mode.
3. Open a **Pull Request** describing hardware, mode and the repository link.

It depends on M5Stack's human review and may take a while.

## Path C — API (not recommended)

[`m5-burner-js`](https://github.com/konsumer/m5-burner-js) talks to the **old**
M5Burner API:

```bash
npx -y m5-burner login you@email.com YOUR_PASSWORD
npx -y m5-burner publish-firmware payload.json --token <token>
```

With the new site, `/api/*` requires an authenticated session and the flow now
includes review; Path A does the same job without relying on an internal API. If
you do use it, type the password only at the prompt (it stays in the shell
history otherwise).

## After publishing

- The **Device model** `Unit C6L` already exists in the catalogue (the entry was
  published with it selected), so no request to M5Stack is needed.
- Keep the **Share Code** (`https://burner.m5stack.com/share/firmware/XXXXXX`):
  it is the short link to share. Ours is `T9VPWL`.
- **Editing the description of a published entry sends it back to review.** Save
  creates a *project revision* (`projectRevisionStatus: PENDING`); until it is
  approved, the public page keeps showing the old text — which looks like "the
  save was ignored", but it was not. Verified 2026-12-01 on entry `T9VPWL`:
  `firmwareId 2126801183509884930`, `projectRevisionId 2127901182217990145`,
  status `PENDING`. Write the final version before pressing Submit, and check
  `projectRevisionStatus` in the project list rather than the public page.
- Flashing from the site uses WebSerial: the `.bin` is the merged image (address
  `0x0`), the same one `flash.sh` writes.
- The firmware is MIT; the project page on the Burner should point to the
  repository, which carries `CREDITS.md` and `license.txt`.

## Checklist

- [x] Binaries for the 4 modes built and checked
- [x] 640x480 cover
- [x] `SHA256SUMS.txt`
- [x] Public release with binaries and patch
- [x] README/CREDITS with description, sources and license
- [x] Logged in at <https://burner.m5stack.com>
- [x] **Upload firmware** (Repeater) → fill the form → **Submit**
- [x] Approved — Share Code **`T9VPWL`** → <https://burner.m5stack.com/share/firmware/T9VPWL>
- [ ] The other 3 entries (Companion USB, Companion BLE, Room Server), one per mode
