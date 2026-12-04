# Protocolo de validação — dois P0 do meshcore-cardputer

Este documento organiza o teste em hardware dos dois itens P0 abertos no
[arthubhub/meshcore-cardputer](https://github.com/arthubhub/meshcore-cardputer):

| Item | Issue | O que foi corrigido |
| --- | --- | --- |
| **P0#1** | VALIDATION-11 | Lista de contatos cheia recusava um contato novo; agora o mais antigo não favorito sai para o archive e um aviso aparece em 90% e 100%. |
| **P0#2** | MESSAGING-12 / VALIDATION-13 | Mesh movimentada empurrava amigos para fora da lista; agora todo nó ouvido vai para o archive (`/nodes`), e quem volta a falar volta para os contatos. |

As duas correções estão no PR #15 (`task1-MESSAGING-12-VALIDATION-13`) e na release
v1.0.0. Os dois itens estão parados em "In progress" apenas por falta de teste em
aparelho real — é exatamente o que este protocolo cobre.

## Estado do aparelho (lido do serial em 2026-12-04)

Nada foi gravado; as informações abaixo vieram de `esptool` e da leitura do dump.

| Campo | Valor |
| --- | --- |
| Chip | ESP32-S3 (quad), 8 MB de flash, 3,3 V |
| MAC | `d8:85:ac:a5:a3:30` |
| Cartão SD | presente; os dados do MeshCore ficam em `/meshcore_custom/` (`prefs`, `history/chan`, `history/direct`, `keyboard_main.txt`, `keyboard_alt.txt`, `font.vlw`) |

Tabela de partições em uso (esquema multi-slot, do tipo que o M5Launcher cria):

| Partição | Offset | Tamanho | Conteúdo |
| --- | --- | --- | --- |
| `app0` | `0x10000` | 1.344 KB | image Arduino (build de 07/08/2026, IDF 5.5.4) |
| `meshco` | `0x1E0000` | 1.408 KB | firmware MeshCore do projeto **MultiMote/meshcore-cardputer-adv** |
| `font` | `0x340000` | 2.240 KB | dados |
| `meshta` | `0x570000` | 2.432 KB | Meshtastic 2.8.0.47db0e3 (build de 16/09/2026) |
| `spiffs` | `0x170000` | 448 KB | dados locais |

Evidência de que o `meshco` é o MultiMote e **não** o firmware do arthubhub: as strings
daquele slot trazem `for Cardputer ADV`, `Cardputer-ADV`, `MeshCore-`,
`/meshcore_custom/prefs`, `/meshcore_custom/history/{chan,direct}`,
`/meshcore_custom/font.vlw` e `/meshcore_custom/keyboard_{main,alt}.txt`.

Ou seja: **o firmware testado aqui ainda não está no aparelho**. As tabelas do projeto
(`variant/partitions_cpadv_dual.csv` e `variant/partitions_cpadv_8mb.csv`) também não
batem com a do aparelho — instalar a imagem `dual` reescreveria o layout inteiro.

## Antes de começar

1. **Backup do cartão SD** (a identidade e os contatos do MeshCore atual vivem nele).
2. Anotar a chave pública do nó (`get name` / tela de identidade) para comparar depois.
3. Instalar o firmware do projeto **pelo M5Launcher**, usando a imagem `standalone`
   (`cardputer_adv_standalone`, 8 MB): ela é feita para conviver com o launcher e não
   reescreve a tabela. A imagem `dual` é para gravação direta em `0x0` (o próprio
   README do projeto diz "Not for M5Launcher").
4. Confirmar no primeiro boot as linhas de diagnóstico (`BOARD`, `Cap LoRa-1262 detected`,
   `PI4IOE ... P0 HIGH (ok)`, `SX1262 OK`) — se alguma falhar, o teste para aqui.

## Fase 0 — bancada (não depende da mesh)

- [ ] **PA-01** O firmware sobe, a tela mostra a interface legível (sem inversão nem deslocamento).
- [ ] **PA-02** `Cap LoRa-1262 detected` e a linha `PI4IOE ... -> P0 HIGH (ok)` no log.
- [ ] **PA-03** `RADIO  SX1262 OK: ...` com a frequência do preset brasileiro.
- [ ] **PA-04** `TCA8418 keyboard ready`; digitar o nome do nó com acento funciona (Alt+e → é, repetir → è/ê).
- [ ] **PA-05** Reiniciar e confirmar `settings loaded`, nome e preset preservados.

## Fase 1 — lista de contatos cheia (P0#1, VALIDATION-11)

Precisa de 90–100 contatos. Num mesh movimentado a lista enche em dias; a repetidora no
poste (3 km, 4 m de altura) é o que garante o tráfego.

- [ ] **PA-06** Passando de 90 contatos: um aviso "Contacts almost full" (uma única vez) e o título vira `Contacts 9x/100`.
- [ ] **PA-07** Em 100: "Contact list full". Um contato novo passa a ocupar o lugar do **mais antigo não favorito**.
      Log esperado: `contact list full: <nome> (oldest, not a favourite) moves to the archive for a new contact`.
- [ ] **PA-08** **O caso do bug:** um amigo que não estava na lista se anuncia e depois escreve — a mensagem chega.
- [ ] **PA-09** Um favorito nunca é substituído, mesmo sendo o mais antigo.
- [ ] **PA-10** A conversa de um contato substituído continua em Messages.
- [ ] **PA-11** Depois de reiniciar, a lista volta com os mesmos 100 contatos.

## Fase 2 — archive de nós (P0#2, MESSAGING-12 / VALIDATION-13)

- [ ] **PA-12** No boot: `node archive: /nodes, 128 buckets of 42, up to 5376 nodes; writes from a task on core 0`.
- [ ] **PA-13** Depois de alguns minutos de rede, `nodes` → `archive ? nodes, N waiting, W writes, A added, 0 dropped, 0 failed`.
- [ ] **PA-14** Um roteador que se anuncia não aparece em Contacts (fica no archive), mas o nome continua no log de pacotes e no trajeto de uma mensagem.
- [ ] **PA-15** **O caso do bug:** um amigo que saiu da lista escreve — a mensagem chega, o ACK sai e ele volta para Contacts.
      Log: `<nome> back from the archive into the contacts (n/100)`.
- [ ] **PA-16** Escrever numa conversa cujo contato saiu da lista: a mensagem vai (o contato volta).
- [ ] **PA-17** `reboot` e depois `nodes`: tudo no lugar, `0 failed`.
- [ ] **PA-18** Numa rajada de anúncios, a linha `BEAT` mantém `gap` abaixo de 200 ms.
- [ ] **PA-19** `nodes fill 300 2` → `0 dropped`; `nodes wipe` limpa o archive e os nós reais voltam quando se anunciam.

## O que enviar

Para cada caixa: o resultado (ok / falhou + print), e o log completo desde o boot,
incluindo as linhas `nodes`, `archive` e `BEAT`. Com isso o P0#1 fecha só com a
Fase 0 + Fase 1, e o P0#2 com a Fase 2.
