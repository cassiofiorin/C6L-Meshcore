# Créditos, fontes e licenças

Este projeto é um **fork do MeshCore**, com a variante `m5stack_unit_c6l`
reescrita. A tabela abaixo diz exatamente **o que foi considerado de cada
fonte** e **qual é a licença** de cada uma.

| Fonte | O que foi usado | Licença | Código copiado? |
|---|---|---|---|
| [meshcore-dev/MeshCore](https://github.com/meshcore-dev/MeshCore) `75b04ef` | Todo o firmware, a arquitetura de variantes (`target.cpp`, `MainBoard`, `UITask`), o `merge-bin.py` e o `examples/simple_repeater`/`examples/companion_radio` | **MIT** (`license.txt`, © 2025 Scott Powell / rippleradios.com) | Sim — é a base do repositório |
| [m5stack/meshtastic-firmware](https://github.com/m5stack/meshtastic-firmware/tree/e5a2ce54e74f6cfaec8e44c43764fa062b1b862b/variants/esp32c6/m5stack_unitc6l) `e5a2ce54` | **Somente informação de hardware**: mapa de pinos (I2C 10/8, SPI 20/22/21, NSS 23, DIO1 7, BUSY 19, display CS 6 / DC 18 / RST 15, NeoPixel 2, buzzer 11), tensão de TCXO (3,0 V), modo `DIO2_AS_RF_SWITCH` e a **sequência de registradores do PI4IOE5V6408** (endereço `0x43`, registradores `0x01`–`0x13`, pull-ups em P0/P1, `P5`=LNA_EN, `P6`=ANT_SW, `P7`=NRST) | GPL-3.0 | **Não** — os valores foram reescritos em código próprio (`M5StackUnitC6LBoard.h`). Ver nota abaixo |
| [TheRealHaoLiu/MeshCore-M5Burner-UnitC6L](https://github.com/TheRealHaoLiu/MeshCore-M5Burner-UnitC6L) e o fork [`main-m5stack-unit-c6l`](https://github.com/TheRealHaoLiu/MeshCore/tree/main-m5stack-unit-c6l) `a806b219` | Primeiro porte funcional do C6L para MeshCore: `M5StackUnitC6LBoard.h` (expansor PI4IO, botão, `checkOTASwitch`, buzzer), driver `SSD1306SPIDisplay` com `lazyInit()` e a divisão do `SPI2` com o rádio, layout do pacote M5Burner (`bootloader_0x0.bin`, `partitions_0x8000.bin`, `firmware_0x10000.bin`, merged) e a estrutura do `m5burner.json` | **MIT** (`license.txt`) | Sim, como base — atualizado para a API do MeshCore 1.18 |
| [PR meshcore-dev/MeshCore#3100](https://github.com/meshcore-dev/MeshCore/pull/3100) | Origem da variante `m5stack_unit_c6l` que existia no upstream e que foi corrigida aqui (foi ela que trouxe os erros de I2C, TCXO e ausência de PI4IO) | MIT | Sim — é a variante que este fork substitui |
| [Documentação do M5Stack Unit C6L](https://docs.m5stack.com/en/unit/Unit_C6L) | Características da placa: ESP32-C6, 16 MB de flash, SX1262 868/915, OLED 0,66" 64x48 SSD1306 SPI, botão, buzzer, LED RGB, Grove | documentação pública | Não |
| [Documentação do M5Burner](https://docs.m5stack.com/en/uiflow/m5burner/publish) | Formato de publicação (nome, versão, descrição, device, GitHub, firmware) | documentação pública | Não |
| [m5stack/M5Stack-Firmware](https://github.com/m5stack/M5Stack-Firmware) | Formato do `m5burner.json` e layout `firmware/` esperado pelo catálogo | — | Formato apenas |

## Nota sobre a GPL-3.0 do Meshtastic

O Meshtastic é GPL-3.0. O que foi aproveitado dele aqui são **fatos de
hardware** — quais pinos o ESP32-C6 do C6L usa, quais bits do expansor PI4IO
ligam o LNA, a antena e o reset do rádio, e a tensão do TCXO. Isso vem da
documentação da placa e da engenharia reversa do produto, não é expressão
criativa de software; ainda assim, o código desta variante foi **escrito de
novo** para a API do MeshCore e não contém trechos do Meshtastic. Se você for
reaproveitar este repositório em um produto fechado, a parte MIT (MeshCore +
este fork) é compatível; a GPL do Meshtastic só passaria a valer se código
dele fosse de fato incorporado.

## Licença deste repositório

MIT, a mesma do MeshCore. Veja [license.txt](license.txt). Os arquivos novos
(`variants/m5stack_unit_c6l/*`, `src/helpers/ui/SSD1306SPIDisplay.*`) são
© 2026 Cassio Fiorin, sob a mesma licença MIT.

## Agradecimentos

- **Scott Powell / rippleradios.com** e a comunidade MeshCore, pelo firmware e
  pela documentação.
- **TheRealHaoLiu**, pelo primeiro porte do C6L, que serviu de ponto de partida.
- **M5Stack**, pelo hardware e pelo suporte a variantes via M5Burner.
- Aos mantenedores do Meshtastic, pela variante de referência do C6L.
