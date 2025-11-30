# Projeto de Firmware com TensorFlow Lite Micro e Controle de LEDs

Este repositório contém um firmware modular que integra **TensorFlow Lite for Microcontrollers (TFLM)**, controle de hardware via registradores gerados, e um exemplo funcional de teste de LEDs. O projeto é estruturado para execução em plataformas embarcadas com suporte a LiteX ou SoCs similares.

---

## 📁 Estrutura do Repositório

```
.
├── firmware/                 # Código fonte do firmware
│   ├── linker.ld            # Script do linker
│   ├── main.cc              # Arquivo principal
│   ├── Makefile             # Makefile para build
│   └── tflm/                # TensorFlow Lite for Microcontrollers
│       ├── examples/        # Exemplos do TFLM
│       │   └── hello_world/ # Exemplo Hello World
│       │       ├── hello_world_test.cc
│       │       └── models/  # Modelos do exemplo
│       ├── signal/          # Biblioteca de processamento de sinal
│       ├── tensorflow/      # Código fonte do TFLM
│       └── third_party/     # Dependências de terceiros
├── ip/                      # Diretrizes de IP (possivelmente para FPGA)
│   └── colorlight_i5.py
├── models/                  # Modelos personalizados
│   ├── model.cc             # Modelo em C++ (array de bytes)
│   ├── model.keras          # Modelo Keras original
│   ├── model_no_quant.tflite # Modelo TFLite não quantizado
│   └── model.tflite         # Modelo TFLite quantizado
└── README.md
```

---

## 🧠 Sobre o Firmware

O firmware combina:

* **Inicialização simples do sistema** via UART
* **Teste visual de LEDs** com padrão de "respiração"
* **Estrutura preparada** para integração com modelos TFLM
* **Fallback seguro** caso o registrador de LEDs não exista

A lógica principal está em `main.cc`, incluindo delay por ciclos e controle de múltiplos LEDs.

---

## 🔧 Compilação e Build

Na pasta `firmware/`, utilize o comando:

```bash
make
```

Certifique-se de que:

* O **toolchain RISC-V** está instalado e configurado
* O ambiente contém os caminhos corretos para cabeçalhos de LiteX, se usados

Para limpar o build:

```bash
make clean
```

---

## 🚦 Execução e Uso Detalhado

### 🔌 Preparação do Ambiente

1. Certifique-se de possuir:

   * Toolchain RISC‑V instalado (`riscv64-unknown-elf-gcc`, `objcopy`, etc.)
   * Python e LiteX instalados caso utilize SoC LiteX
   * Acesso serial (`litex_term` ou `minicom`)

2. Conecte sua placa via USB.

---

### 🏗️ Compilação do Firmware

Dentro da pasta `firmware/` execute:

```bash
make
```

Isso irá:

* Compilar o código-fonte
* Linkar o firmware com o script `linker.ld`
* Gerar `firmware.bin` ou `firmware.elf`

Para recompilar após mudanças:

```bash
make clean && make
```

---

### 📤 Upload para a Placa

Se estiver usando LiteX:

```bash
litex_term /dev/ttyUSB0 --kernel firmware.bin
```

Ou, caso utilize bootloader específico do hardware, adapte conforme a ferramenta disponível.

---

### ▶️ Execução do Firmware

Após carregar:

1. O UART inicializa
2. O padrão de **respiração** dos LEDs é executado
3. O firmware entra no loop principal, onde futuras funcionalidades podem ser adicionadas

---

### 🔧 Personalização

Você pode modificar:

* Número de LEDs ajustando `NUM_LEDS`
* Velocidade do efeito ajustando `DELAY_CYCLES`
* Adicionar lógica de IA integrando modelos em `models/model.cc`
* Estender drivers no diretório `tflm/`

## 👤 Créditos

* **Desenvolvimento do Firmware:** Tallys Cesar Gurgel Batista
* **TensorFlow Lite Micro:** Google
* **Infraestrutura LiteX/IP:** Enjoy Digital / comunidade LiteX
* **Suporte e Ajustes:** ChatGPT (OpenAI)

## 📄 Licença

Este projeto está licenciado sob a **MIT License**.

Você é livre para:

* Usar
* Copiar
* Modificar
* Distribuir
* Incorporar em produtos comerciais

Desde que mantenha o aviso de copyright.

```text
MIT License

Copyright (c) 2025 Tallys Cesar Gurgel Batista

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

Após compilar, faça o upload para a sua placa (exemplo com LiteX):

```bash
litex_term /dev/ttyUSB0 --kernel firmware.bin
```

Ao iniciar, o firmware:

1. Inicializa o UART
2. Executa o efeito "breathing" nos LEDs
3. Entra no loop principal, pronto para expansão de lógica

---

## 💡 Código Principal (`main.cc`)

```cpp
#include <generated/csr.h>
#include <uart.h>
#include <irq.h>

// Configurações
static constexpr uint32_t DELAY_CYCLES = 80000;
stati...

```
