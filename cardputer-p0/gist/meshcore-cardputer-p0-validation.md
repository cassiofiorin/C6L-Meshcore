<!-- Texto para colar no GitHub. Sugestão: publicar como gist e comentar o link no PR #15
     (arthubhub/meshcore-cardputer), em vez de colar tudo no comentário. -->

## Teste em hardware dos dois P0 (VALIDATION-11 e MESSAGING-12/VALIDATION-13)

Tenho um Cardputer ADV + Cap LoRa-1262 aqui e me ofereço para fechar as duas listas de
validação que estão segurando os P0. Já li o aparelho e organizei o protocolo; o teste
começa pela bancada e continua em campo assim que minha repetidora subir (ela fica a
3 km, num poste de 4 m — é o que garante tráfego real de mesh).

**Aparelho:**

- ESP32-S3, 8 MB de flash, MAC `d8:85:ac:a5:a3:30`, com cartão SD (os dados do MeshCore atual ficam em `/meshcore_custom/`).
- Hoje ele roda outro firmware num esquema multi-slot (`app0` 1.344 KB em `0x10000`, `meshco` 1.408 KB em `0x1E0000`, `font` em `0x340000`, `meshta` em `0x570000` = Meshtastic 2.8.0, `spiffs` 448 KB em `0x170000`) — ou seja, a tabela do aparelho não é nenhuma das duas do projeto, e por isso vou instalar pelo M5Launcher com a imagem `standalone` (8 MB), sem reescrever o layout.
- Antes de gravar: backup do SD, chave pública anotada, e conferência das linhas de boot (`BOARD`, `Cap LoRa-1262 detected`, `PI4IOE ... P0 HIGH (ok)`, `SX1262 OK`, `TCA8418 keyboard ready`).

**Plano:**

1. **Bancada (imediato):** boot, tela, Cap 1262, PI4IOE, clavier, nome com acento, reboot com `settings loaded`.
2. **P0#1 — lista cheia (VALIDATION-11):** com 90–100 contatos, conferir o aviso de 90%, o título `Contacts 9x/100`, a troca do mais antigo não favorito (`contact list full: <nome> (oldest, not a favourite) moves to the archive for a new contact`), o favorito preservado, a conversa do contato substituído e a lista igual depois do reboot.
3. **P0#2 — archive de nós (MESSAGING-12 / VALIDATION-13):** a linha `node archive: /nodes, 128 buckets of 42, up to 5376 nodes`, a contagem por `nodes` com `0 dropped / 0 failed`, o roteador fora de Contacts mas presente no log e na rota, o amigo que volta do archive (`<nome> back from the archive into the contacts (n/100)`), a escrita numa conversa cujo contato saiu, o `nodes` depois de `reboot`, o `gap` do `BEAT` abaixo de 200 ms e o `nodes fill 300 2` / `nodes wipe`.

**O que eu devolvo:** um relatório por item (ok / falhou + print) com o log completo
desde o boot, incluindo `nodes`, `archive` e `BEAT`. Se algo falhar, mando o log do
ponto exato da falha.

O protocolo completo, com as 19 caixas e o estado do aparelho, está em
`cassiofiorin/C6L-Meshcore`, pasta `cardputer-p0/` (PT e EN).
