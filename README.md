# Esp32
Trilha Prática ESP32 — Etapa 0 (Baseline ESP32-S3-CAM):
Repositório de desenvolvimento da Trilha Prática ESP32 utilizando o framework ESP-IDF (v6.1), com foco em arquitetura modular orientada a componentes, previsibilidade de falhas, análise de memória e documentação reproduzível.

##Objetivo
##Estabelecer o ambiente base de desenvolvimento, validação de hardware e padrão de versionamento antes do início dos projetos funcionais (Projetos 1 a 7). Nesta Etapa 0, o firmware valida a identificação do alvo, configuração de Flash/PSRAM, criação de componentes desacoplados (components/baseline_info) e parametrização via Kconfig.

## Hardware
### Plataforma Principal
Placa:ESP32-S3-CAM (N16R8); ESP32-S3 (QFN56) (revisão v0.2), Dual-Core Xtensa LX7 (até 240 MHz), Wi-Fi + Bluetooth 5 (LE)
Memória Flash:16 MB SPI Flash
Memória PSRAM:8 MB Embedded Octal PSRAM
PortaTTL: Conversor USB-Serial CH340
Porta OTG: Interface USB nativa do ESP32-S3 reservada para debug JTAG/OpenOCD

### Bancada Disponível para a Trilha
2x Sensores de temperatura digitais CJMCU-75 (controlador LM75, interface I2C)
1x Módulo Bluetooth HC-05 (Bluetooth Classic SPP, interface UART)
1x Display OLED 0,96" V2.1
1x Módulo de entrada HW-084
1x Fonte de alimentação para protoboard HW-131 (saídas 3,3 V e 5 V)
1x Protoboard 640 pontos, jumpers e kit de componentes discretos (resistores, capacitores, LEDs)

### Estrutura do Repositório
~/Esp32/
├── CMakeLists.txt              # Definição do projeto ESP-IDF (trilha_esp32)
├── sdkconfig.defaults          # Target esp32s3, Flash 16 MB, Octal PSRAM 80 MHz
├── README.md                   # Documentação principal do projeto
├── main/
│   ├── CMakeLists.txt          # Declara dependência de baseline_info
│   └── app_main.c              # Ponto de entrada enxuto da aplicação
├── components/
│   └── baseline_info/
│       ├── CMakeLists.txt      # Dependências privadas: esp_system, esp_psram, heap, log
│       ├── Kconfig             # Opções configuráveis do componente em menuconfig
│       ├── include/
│       │   └── baseline_info.h # Interface pública (baseline_info_print)
│       └── src/
│           └── baseline_info.c # Coleta e log de versão, reset reason, heap e PSRAM
└── docs/
    ├── architecture.md         # Detalhamento arquitetural por etapa
    └── test_report.md          # Relatório formal de testes e evidências

### Componentes e Concorrência
- components/baseline_info:Encapsula a leitura de diagnósticos do sistema (esp_get_idf_version(), esp_reset_reason(), esp_get_free_heap_size(), esp_psram_get_size() ), evitando lógica de infraestrutura dentro de app_main.c.
- Primitivas FreeRTOS: Nesta etapa preparatória, a execução é síncrona na task principal (app_main) apenas para verificação de boot. Filas (Queue), semáforos (Mutex) e timers de software serão introduzidos a partir do Projeto 1.

## Como compilar

### Pré-requisitos
Sistema Operacional: Linux (desenvolvido em Kali Linux)
Framework: ESP-IDF v6.1.0 configurado no ambiente (get_idf)

### Passos de Build
1. Ativar o ambiente do ESP-IDF v6.1 (get_idf)
2. Clonar o repositório e acessar o diretório
git clone [https://github.com/ricardoagb/Esp32.git](https://github.com/ricardoagb/Esp32.git)
cd Esp32
3. Definir o alvo (caso ainda não exista sdkconfig gerado)
idf.py set-target esp32s3
4. Ajustar opções do componente Baseline Info
idf.py menuconfig
5. Compilar o firmware (idf.py build)

## Como gravar

Conecte o cabo USB-C na porta TTL da placa (CH340, mapeada normalmente em /dev/ttyUSB0 no Linux):
idf.py -p /dev/ttyUSB0 flash monitor
Obs. 1:Para encerrar o monitor serial, utilize o atalho Ctrl + ].  
Obs.2:Caso a porta apresente erro de permissão no Linux, verifique se o usuário pertence ao grupo "dialout" (sudo usermod -aG dialout $USER).
$
## Como usar?
1. Após a gravação, o firmware executa baseline_info_print() automaticamente no boot e imprime no console:
Versão do firmware (CONFIG_BASELINE_FW_VERSION) e versão do ESP-IDF;
Motivo do último reset (reset reason);
Tamanho total da PSRAM detectada e memória heap livre.
//
2. Para testar a alteração de comportamento via Kconfig (Atividade 5 da Etapa 0):
Execute idf.py menuconfig;
Navegue até Baseline Info;
Alterne a opção "Print detailed memory information" (CONFIG_BASELINE_VERBOSE);
Recompile e grave (idf.py -p /dev/ttyUSB0 flash monitor) para confirmar a omissão/exibição das métricas detalhadas de heap interno e PSRAM.

## Testes de aceitação
Critérios definidos na Etapa 0 para liberação do baseline:
ID/Atividade/Critério/Status/Observação.
E0-01:Identificar modelo ESP32-S3 e confirmar 16 MB Flash / 8 MB PSRAM no boot; Confirmado via `esptool` e log de boot (`8192K` PSRAM OK); PASS
E0-02:Imprimir versão do FW, reset reason, free heap e PSRAM via componente; PASS; Código implementado em baseline_info;
E0-03: Medir tensões de 3,3 V e 5 V com multímetro antes de ligar periféricos; PASS;
E0-04: Criar componente modular com API pública chamada pelo app_main; Implementado em components/baseline_info; PASS;
E0-05: Criar opção Kconfig própria e comprovar alteração no firmware; CONFIG_BASELINE_VERBOSE criado; PASS;
E0-06: Executar breakpoint no alvo via USB Serial/JTAG; PASS;

## Resultados
Dados de Hardware Confirmados (esptool / Boot Log)
Chip detectado:ESP32-S3 (QFN56) (revision v0.2)
MAC Address:f0:9e:9e:21:45:c0
Flash / PSRAM:16MB SPI Flash (DIO 80MHz) + 8MB Octal PSRAM (OCT 80MHZ, SPI SRAM memory test OK)

## Próximos passos
1. Completar documentação auxiliar:Preencher docs/architecture.md e docs/test_report.md e criar a tag v0.1.0-etapa0 no Git.
2. Iniciar Projeto 1 (Painel de Controle de Máquina): Implementar máquina de estados (IDLE, RUNNING, ALARM), interrupções de botão, Queue de eventos, leitura ADC e saída PWM/LEDC.
