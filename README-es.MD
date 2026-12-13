# Sistema de Monitoreo de Temperatura

*(Read this in [English](README.md))*

Sistema embebido de bajo costo para la monitorización, registro remoto de temperatura, con visualización local (LCD), transmisión inalámbrica por RF 433 MHz y publicación de datos en una página web mediante ESP8266.

## Descripción

Este proyecto implementa una red de nodos sensores que mide la temperatura usando sensores digitales DS18B20. Los datos se envían por radiofrecuencia a un nodo central (receptor), que los muestra en una pantalla LCD 16x2 y los publica en un servidor web embebido accesible desde cualquier dispositivo conectado a la red. El objetivo es mejorar el cuidado de cultivos en viveros, reduciendo el riesgo de pérdidas por condiciones climáticas extremas.

## Características principales

- Lectura de temperatura con sensores DS18B20 (protocolo 1-Wire).
- Transmisión inalámbrica simplex a 433 MHz (módulos FS1000A / XY-MK-5V).
- Visualización local en LCD 16x2 con interfaz I2C.
- Servidor web embebido en ESP8266 para consulta remota de datos.
- Soporte para múltiples nodos (direccionamiento por bits).
- Arquitectura de tres etapas: medición local, centralización inalámbrica y publicación en la nube.

## Hardware utilizado

| Componente | Función |
|------------|---------|
| Arduino Mega 2560 | Microcontrolador principal del nodo sensor |
| ESP8266 (ESP-12E / NodeMCU) | Nodo central con WiFi y servidor web |
| Sensor DS18B20 | Medición digital de temperatura |
| Módulos RF 433 MHz (FS1000A / XY-MK-5V) | Enlace inalámbrico simplex |
| LCD 16x2 con módulo I2C | Visualización local |

## Arquitectura del sistema

![Descripción de la arquitectura](docs/temperature-monitor-iot.drawio.svg)

### Etapas del sistema

1. **Medición local:** captura de temperatura y visualización en LCD.
2. **Centralización inalámbrica:** envío de datos por RF a un nodo central con mayor cobertura.
3. **Publicación en la nube:** el ESP8266 expone los datos en una página web accesible desde cualquier dispositivo con conexión a Internet.

### Algoritmo de Transmisión y Prevención de Colisiones

En el diseño del firmware del nodo transmisor, se implementó un algoritmo de espera aleatoria basado en una **distribución exponencial negativa** (función `ran_expo` en el código) para calcular el intervalo de tiempo entre cada transmisión de datos.

Esta técnica, inspirada en simulaciones de redes Mesh y protocolos de acceso múltiple como ALOHA, es fundamental en sistemas de telecomunicaciones. Dado que los módulos de radiofrecuencia a 433 MHz operan en un solo canal (simplex), si dos o más nodos intentan transmitir exactamente al mismo tiempo, los paquetes de datos colisionan y se pierden. 

Al utilizar la distribución exponencial, se garantiza que los tiempos de transmisión de cada nodo sean aleatorios y asíncronos, minimizando drásticamente la probabilidad de colisión en el aire y asegurando que el nodo receptor (ESP8266) pueda decodificar los datos de manera fiable.

## Dependencias y Librerías

Para compilar este proyecto, es necesario instalar las siguientes librerías desde el Gestor de Librerías de Arduino IDE o desde el repositorio del autor:

**Para el Nodo Transmisor (Arduino Mega):**
- `LiquidCrystal_I2C` (Frank de Brabander)
- `OneWire` (Paul Stoffregen)
- `RCSwitch` (Sui Xin)

**Para el Nodo Receptor (ESP8266):**
- `LiquidCrystal_I2C` (Frank de Brabander)
- `RCSwitch` (Sui Xin)
- `ESP8266WiFi` (Incluida en el core del ESP8266)
- `ESP8266WebServer` (Incluida en el core del ESP8266)

## Estructura del repositorio

```text
.
├── README.md
├── README-es.md
├── docs/
│   └── temperature-monitor-iot.drawio.svg
└── firmware/
    ├── transmitter_node/
    │   └── transmitter_node.ino
    └── receiver_node/
        └── receiver_node.ino