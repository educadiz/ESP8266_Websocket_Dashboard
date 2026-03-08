# ESP8266 WebSocket Motor Dashboard

Dashboard web em tempo real para controle de um LED (simulação de acionamento de um motor via relê) utilizando **ESP8266**, **WebSocket** e **Arduino IDE**.

O ESP8266 hospeda uma página web com interface gráfica que permite **ligar e desligar um motor remotamente**.
A comunicação entre a página e o microcontrolador ocorre através de **WebSocket**, permitindo atualização instantânea do estado do dispositivo.
Websocket mosttrou-se mais eficiente em rede local com menor latência e melhor estabilidade. O usuário pode acessar o dashboard através do navegador web.

---

## 📷 Interface

O dashboard apresenta:

* Status do motor
* Engrenagem animada quando o motor está ativo
* Tempo de conexão da sessão
* Botões para ligar e desligar o motor

A interface roda diretamente no ESP8266, sem necessidade de servidor externo.

---

## ⚙️ Tecnologias utilizadas

* ESP8266
* Arduino IDE
* WebSocket
* HTML
* CSS
* JavaScript
* ESP8266WebServer

---

## 📡 Arquitetura do sistema

```
Navegador
     │
     │ WebSocket
     ▼
ESP8266 Web Server
     │
     ▼
GPIO (controle do motor)
```

O ESP8266 executa:

* **Servidor HTTP (porta 80)** → entrega o dashboard
* **Servidor WebSocket (porta 81)** → comunicação em tempo real

---

## 🔧 Hardware

Placa compatível:

* NodeMCU ESP8266
* Wemos D1 Mini
* ESP8266 genérico

### Conexões

| Função       | GPIO |
| ------------ | ---- |
| Motor / Relé | D0   |
| LED WiFi     | D4   |

O LED onboard pisca quando o dispositivo está conectado ao WiFi.

---

## 📚 Bibliotecas necessárias

Instalar na Arduino IDE:

```
ESP8266WiFi
ESP8266WebServer
WebSocketsServer
```

A biblioteca **WebSocketsServer** pode ser encontrada em:

https://github.com/Links2004/arduinoWebSockets

---

## 🛠 Configuração

No código altere os dados da rede WiFi:

```cpp
const char* ssid = "SEU_WIFI";
const char* password = "SUA_SENHA";
```

Configuração de IP local:

```cpp
IPAddress local_IP(192,168,4,50);
IPAddress gateway(192,168,4,1);
IPAddress subnet(255,255,255,0);
```

---

## 🚀 Como executar

1. Abra o código na **Arduino IDE**
2. Selecione a placa **NodeMCU 1.0 (ESP8266)**
3. Compile e envie para o ESP
4. Abra o **Monitor Serial (115200 baud)**

Após conectar ao WiFi, o ESP exibirá o IP:

```
WiFi conectado
SSID: SUA_REDE
IP Local: 192.168.x.x
```

---

## 🌐 Acessando o dashboard

Abra o navegador e acesse:

```
http://IP_DO_ESP
```

Exemplo:

```
http://192.168.4.50
```

---

## 🔄 Funcionamento

1. O navegador acessa a página hospedada no ESP8266
2. A página abre uma conexão **WebSocket**
3. Quando o usuário pressiona um botão:

   * A página envia `ON` ou `OFF`
4. O ESP8266 recebe a mensagem e controla o pino do motor
5. O estado é transmitido para todos os clientes conectados

---

## 📈 Funcionalidades

✔ Dashboard embarcado
✔ Comunicação em tempo real
✔ Controle remoto do motor
✔ Interface responsiva simples
✔ Indicador visual de atividade

---

## 💡 Possíveis melhorias

* Controle via MQTT
* Integração com Home Assistant
* Interface com autenticação
* Monitoramento de sensores
* OTA update
* Dashboard com gráficos

---

## 📜 Licença

Projeto aberto para fins educacionais e experimentação com ESP8266.
