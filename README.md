# Sistema IoT Distribuido de Monitoreo Ambiental y Actuación Híbrida

**Curso:** Implementación de Internet de las Cosas (TC1004B) — Grupo 502  
**Institución:** Tecnológico de Monterrey, Campus Estado de México  
**Equipo 7:**
* Andrés Julián Santiago Téliz (`A01798235`)
* Ángel Leobardo Ortega Mercado (`A01805677`)

---

## Descripción del Proyecto

Este proyecto implementa una arquitectura de Internet de las Cosas (IoT) distribuida de extremo a extremo en cuatro capas desacopladas, diseñada para el monitoreo continuo de variables ambientales y de suelo en entornos domésticos, visualización remota en tiempo real, almacenamiento histórico relacional y actuación física determinista con bloqueo maestro de seguridad.

Toda la infraestructura opera dentro de una subred inalámbrica local Wi-Fi de 2.4 GHz (hotspot), eliminando la dependencia de servidores externos y garantizando latencia mínima entre nodos.

---

## Arquitectura del Sistema

```text
[CAPA 1: ADQUISICIÓN - NODO SENSOR ESP32]
 ├── Sensor DHT11 (Temperatura y Humedad Ambiental)
 ├── Sensor de Humedad de Suelo (GPIO 35)
 ├── Fotorresistor LDR (Luminosidad)
 └── Sensor Capacitivo Touch (GPIO 15)
        │  (Wi-Fi 2.4 GHz / Protocolo MQTT - Puerto 1883)
        ▼
[CAPA 2: MENSAJERÍA - BROKER MQTT]
 └── Contenedor Mosquitto Local (Puerto 1883 / Tópicos: TC1004B/EQ7/#)
        │  (Suscripción MQTT / Flujo de Eventos)
        ▼
[CAPA 3: PROCESAMIENTO, PERSISTENCIA Y VISUALIZACIÓN - PC HOST DOCKER]
 ├── Contenedor Node-RED (Puerto 1880)
 │    ├── Nodos mqtt-in + json ──► Dashboard Web (4 Gauges + 1 Text en /ui)
 │    └── Nodos join (5) + function ──► Nodo MSSQL-PLUS ──► [Contenedor SQL Server 2022: tc1004b.dbo.sensores_consolidados]
        │  (Red Local Wi-Fi / Suscripción MQTT Puerto 1883)
        ▼
[CAPA 4: ACTUACIÓN HÍBRIDA - NODO ARDUINO UNO Q]
 ├── MPU Qualcomm Dragonwing (Debian Linux / Python 3.13 - leds.py)
 │    └── Evalúa regla prioritaria de Touch y umbrales ambientales
 │         │  (Puente Interno UART / MessagePack-RPC: Bridge.notify)
 └── MCU STM32U585 (Firmware C++ / Arduino_RouterBridge - leds.ino)
      └── Controla pines digitales D2, D3, D4 y D5 ──► [4 Actuadores LED físicos]
```

---

## Hardware y Pinout

### Nodo 1: Adquisición (ESP32 DevKit)
| Variable / Función | Sensor | Pin ESP32 | Tópico MQTT |
| :--- | :--- | :--- | :--- |
| Temperatura ambiental | DHT11 | Digital (GPIO) | `TC1004B/EQ7/temp` |
| Humedad relativa ambiental | DHT11 | Digital (GPIO) | `TC1004B/EQ7/humAmbiente` |
| Humedad del sustrato / suelo | Sensor de humedad de suelo | `GPIO 35` (ADC) | `TC1004B/EQ7/humSuelo` |
| Luminosidad ambiental | Fotorresistor (LDR) | Analógico (ADC) |
