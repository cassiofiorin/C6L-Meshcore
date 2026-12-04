# Validation protocol — the two P0 items of meshcore-cardputer

This document organises the on-device test of the two open P0 items in
[arthubhub/meshcore-cardputer](https://github.com/arthubhub/meshcore-cardputer):

| Item | Issue | What was fixed |
| --- | --- | --- |
| **P0#1** | VALIDATION-11 | A full contact list used to refuse a new contact; the oldest non-favourite now moves to the archive, with a warning at 90% and 100%. |
| **P0#2** | MESSAGING-12 / VALIDATION-13 | A busy mesh used to push friends out of the list; every node heard now goes to the archive (`/nodes`), and a node that talks again comes back to the contacts. |

Both fixes are in PR #15 (`task1-MESSAGING-12-VALIDATION-13`) and in release v1.0.0.
Both items sit in "In progress" only for lack of a real-device test — which is what
this protocol covers.

## Device state (read over serial on 2026-12-04)

Nothing was written; everything below came from `esptool` and a dump read.

| Field | Value |
| --- | --- |
| Chip | ESP32-S3 (quad), 8 MB flash, 3.3 V |
| MAC | `d8:85:ac:a5:a3:30` |
| SD card | present; the current MeshCore keeps its data in `/meshcore_custom/` (`prefs`, `history/chan`, `history/direct`, `keyboard_main.txt`, `keyboard_alt.txt`, `font.vlw`) |

Partition table in use (multi-slot scheme, the kind M5Launcher creates):

| Partition | Offset | Size | Content |
| --- | --- | --- | --- |
| `app0` | `0x10000` | 1,344 KB | Arduino image (built 2026-08-07, IDF 5.5.4) |
| `meshco` | `0x1E0000` | 1,408 KB | MeshCore firmware of **MultiMote/meshcore-cardputer-adv** |
| `font` | `0x340000` | 2,240 KB | data |
| `meshta` | `0x570000` | 2,432 KB | Meshtastic 2.8.0.47db0e3 (built 2026-09-16) |
| `spiffs` | `0x170000` | 448 KB | local data |

Evidence that `meshco` is the MultiMote build and **not** the firmware under test: strings
in that slot carry `for Cardputer ADV`, `Cardputer-ADV`, `MeshCore-`,
`/meshcore_custom/prefs`, `/meshcore_custom/history/{chan,direct}`,
`/meshcore_custom/font.vlw` and `/meshcore_custom/keyboard_{main,alt}.txt`.

So the firmware this protocol exercises is **not** on the device yet. The project's own
tables (`variant/partitions_cpadv_dual.csv`, `variant/partitions_cpadv_8mb.csv`) do not
match the device either — flashing the `dual` image would rewrite the whole layout.

## Before starting

1. **Back up the SD card** (the current MeshCore identity and contacts live there).
2. Note the node's public key (`get name` / identity screen) to compare afterwards.
3. Install the project's firmware **through M5Launcher**, using the `standalone` image
   (`cardputer_adv_standalone`, 8 MB): it is meant to coexist with the launcher and does
   not rewrite the table. The `dual` image is for a direct write at `0x0` (the project
   README says "Not for M5Launcher").
4. On the first boot, confirm the diagnostics (`BOARD`, `Cap LoRa-1262 detected`,
   `PI4IOE ... P0 HIGH (ok)`, `SX1262 OK`) — if one fails, stop here.

## Phase 0 — bench (no mesh required)

- [ ] **PA-01** Firmware boots, screen shows a readable UI (not inverted, not shifted).
- [ ] **PA-02** `Cap LoRa-1262 detected` and `PI4IOE ... -> P0 HIGH (ok)` in the log.
- [ ] **PA-03** `RADIO  SX1262 OK: ...` with the Brazilian preset frequency.
- [ ] **PA-04** `TCA8418 keyboard ready`; typing the node name with an accent works (Alt+e → é, again → è/ê).
- [ ] **PA-05** Reboot: `settings loaded`, name and preset preserved.

## Phase 1 — full contact list (P0#1, VALIDATION-11)

Needs 90–100 contacts. On a busy mesh the list fills in days; the repeater on the pole
(3 km away, 4 m up) is what guarantees the traffic.

- [ ] **PA-06** Past 90 contacts: one "Contacts almost full" warning and the title becomes `Contacts 9x/100`.
- [ ] **PA-07** At 100: "Contact list full". A new contact takes the slot of the **oldest non-favourite**.
      Expected log: `contact list full: <name> (oldest, not a favourite) moves to the archive for a new contact`.
- [ ] **PA-08** **The bug case:** a friend not in the list advertises and then writes — the message arrives.
- [ ] **PA-09** A favourite is never replaced, even when it is the oldest.
- [ ] **PA-10** A replaced contact's conversation stays in Messages.
- [ ] **PA-11** After a restart the list comes back with the same 100 contacts.

## Phase 2 — node archive (P0#2, MESSAGING-12 / VALIDATION-13)

- [ ] **PA-12** On boot: `node archive: /nodes, 128 buckets of 42, up to 5376 nodes; writes from a task on core 0`.
- [ ] **PA-13** After a few minutes on the air, `nodes` → `archive ? nodes, N waiting, W writes, A added, 0 dropped, 0 failed`.
- [ ] **PA-14** A router that advertises does not show up in Contacts (it is in the archive), but its name stays in the packet log and on a message's route.
- [ ] **PA-15** **The bug case:** a friend who left the list writes — the message arrives, the ACK goes out and it is back in Contacts.
      Log: `<name> back from the archive into the contacts (n/100)`.
- [ ] **PA-16** Write into a conversation whose contact left the list: the message goes out (the contact comes back).
- [ ] **PA-17** `reboot`, then `nodes`: everything in place, `0 failed`.
- [ ] **PA-18** During an advert burst the `BEAT` line keeps `gap` under 200 ms.
- [ ] **PA-19** `nodes fill 300 2` → `0 dropped`; `nodes wipe` clears the archive and real nodes come back as they advertise.

## What to send

For each box: the result (ok / failed + screenshot), plus the full log since boot,
including the `nodes`, `archive` and `BEAT` lines. With that, P0#1 closes on Phase 0 +
Phase 1 alone, and P0#2 on Phase 2.
