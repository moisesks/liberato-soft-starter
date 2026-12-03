# Soft Starter com STM32F103

Projeto final da disciplina de **Eletrônica de Potência 2** (5º semestre) do curso Técnico em Eletrônica da Fundação Liberato, 2020. Trabalho feito em dupla com Filipe.

Soft starter monofásico controlado por tiristor, com microcontrolador STM32F103C8T6 (Blue Pill) e display LCD. Funções demonstradas nos testes com motor e com lâmpada:

- rampa de subida e de descida;
- patamar inicial e economia de energia;
- detecção de passagem por zero;
- proteção de sobrecorrente;
- freio CC.

## Estrutura

| Pasta | Conteúdo |
|---|---|
| `firmware/` | Projeto STM32CubeIDE. Código principal em `Core/Src/main.c`, driver do LCD em `Core/Src/lcd.c`, configuração dos periféricos em `TrabSoftStarter.ioc`. |
| `circuito/` | Esquemático no Proteus (`ckt soft.pdsprj`) e em PDF. |

## Histórico

As datas dos commits são as datas originais dos arquivos:

| Data | Versão |
|---|---|
| 01/11/2020 | Primeira versão do firmware (controle da lâmpada por PWM) |
| 29/11/2020 | Versão soft starter |
| 13/12/2020 | Versão final do firmware e circuito |

## Como compilar

Abrir a pasta `firmware` no STM32CubeIDE (File → Import → Existing Projects into Workspace) e compilar.
