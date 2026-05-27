# Braco Robotico (ESP32) — Controle por Web

Projeto para controlar um braço robótico com **3 servos (Base, Horizontal, Vertical e “Dois”/segundo eixo)** usando um **ESP32 em Access Point** e uma **interface web** servida localmente.

## Funcionalidades

- **Servidor web HTTP local** no ESP32 (rota `/` e arquivos estáticos).
- **Controle dos servos via botões/seletores** na página web.
- Movimentação por requisições GET:
  - `/servo_base?value=<graus>`
  - `/servo_horizontal?value=<graus>`
  - `/servo_vertical?value=<graus>`
  - `/dois?value=<graus>` (move “vertical” e “horizontal” com inversão)
- **Wi‑Fi em modo Access Point** (sem depender de roteador externo).
- **mDNS** para resolver o nome do dispositivo na rede.
- **Arquivos estáticos** (HTML/JS) servidos a partir de **SPIFFS**.

## Como funciona (visão geral)

1. O ESP32 sobe como AP Wi‑Fi e inicia o **mDNS**.
2. O **WebServer** passa a responder na porta 80.
3. O navegador acessa `http://braco.local/` ou `http://<IP-do-AP>/`.
4. A página faz requisições GET com o valor selecionado.
5. O firmware recebe `value` e chama `servo.write()`.

## Estrutura do projeto

- `platformio.ini`
  - Configura `esp32doit-devkit-v1` (Arduino framework) e dependência `ESP32Servo`.
- `src/main.cpp`
  - Inicializa componentes: robô, SPIFFS, Wi‑Fi AP e servidor web.
  - Loop principal: `server.handleClient()`.
- `include/servo_web.h`
  - Implementa a lógica do braço, Wi‑Fi AP, SPIFFS e rotas HTTP.
  - Define pinos e funções de handler (`handleRoot`, `base`, `horizontal`, `vertical`, `mexer`).
- `data/index.html`
  - Interface web (HTML + JS) com seletores e botões para enviar graus.
- `data/jquery-3.7.1.min.js`
  - Biblioteca JS usada na página (incluída no HTML).

## Interface web

A interface está em `data/index.html` e roda no navegador como uma página simples.

Controles disponíveis:
- **Servo Base** → chama `/servo_base?value=...`
- **Servo Vertical** → chama `/servo_vertical?value=...`
- **Servo Horizontal** → chama `/servo_horizontal?value=...`
- **Dois** → chama `/dois?value=...` (move vertical e horizontal com inversão)

## Arquitetura (diagrama ASCII)

```text
              Navegador (PC/Celular)
                       |
                       |  HTTP GET /servo_*?value=...
                       v
            +----------------------------+
            |      ESP32 WebServer      |
            |     (porta 80, server.on) |
            +-------------+--------------+
                          |
         +----------------+----------------+
         |                                 |
         v                                 v
 +---------------+                 +----------------+
 | SPIFFS        |                 | Wi-Fi AP + mDNS |
 | index.html   |                 | braco.local     |
 | jquery*.js    |                 +----------------+
 +---------------+
         |
         | serve /index.html e /jquery-...
         v
   Interface web (HTML/JS)

                          |
                          | handler recebe 'value'
                          v
                 +------------------------+
                 | Controle dos Servos   |
                 | servo_base/horizontal |
                 | servo_vertical        |
                 +------------------------+
                          |
                          v
                Saída PWM (ESP32Servo)
```

## Configurar e rodar (PlatformIO)

### 1) Pré-requisitos

- Instalar **PlatformIO IDE** ou PlatformIO CLI.
- Conectar o ESP32 via USB.

### 2) Build

Na pasta do projeto:

- `pio run`

### 3) Upload (flash)

- `pio run --target upload`

### 4) Acessar a interface

Ao iniciar (Serial @ `115200`):
- O ESP32 cria um AP com SSID: **`BRACO_ROBOTICO_ESP32`**
- Senha: **`0123456789`**
- mDNS é iniciado com o nome **`braco`**.

No navegador, acesse:
- `http://braco.local/` (se seu dispositivo resolver mDNS)
- ou `http://<IP-do-AP>:80/` (o IP é impresso no Serial via `WiFi.softAPIP()`).

## Observações

- O projeto implementa os handlers no arquivo `include/servo_web.h` (incluído por `src/main.cpp`).
- Os servos usam PWM a **50 Hz** e os valores são convertidos para inteiro (`toInt()`).
- A rota `/dois` usa a lógica: 
  - `servo_vertical.write(value)`
  - `servo_horizontal.write(180 - value)`

### 👥 Colaboradores

As seguintes pessoas contribuíram para o desenvolvimento deste projeto:

<table> <tr> <td align="center"> <a href="https://github.com/alinembs"> <img src="https://avatars.githubusercontent.com/alinembs" width="100px;" alt="Foto da Aline Mariana no GitHub"/><br> <sub><b>Aline Mariana Barros Silva</b></sub> </a> </td> </tr> </table>