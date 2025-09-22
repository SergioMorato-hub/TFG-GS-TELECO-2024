# Proyecto TFC – Sistema de Gestión Domótica en Vivienda Unifamiliar

## Descripción General
En este proyecto, el **objetivo principal** es implementar un sistema de gestión domótica en una casa unifamiliar utilizando una **Raspberry Pi** y **dos placas ESP32**.

La **domótica** es el conjunto de tecnologías aplicadas al control y la automatización inteligente de la vivienda, que permite:
- Una gestión eficiente del uso de la energía.  
- Aportar seguridad y confort.  
- Comunicación entre el usuario y el sistema.  

---

## Hardware Utilizado
- **Raspberry Pi**  
- **Placas ESP32 (x2)**  

Las **placas ESP32** son microcontroladores de bajo costo con capacidades WiFi integradas, perfectas para proyectos de IoT.  

---

## Funcionamiento de las Placas ESP32

### Primera Placa ESP32  
- Conectada a varios sensores repartidos por la casa.  
- Sensores utilizados: temperatura, humedad, luz, movimiento, entre otros.  
- Esta placa **recoge la información** de los sensores y la **envía al broker**.  

### Segunda Placa ESP32  
- **Recibe la información del broker**.  
- **Controla actuadores** en la casa: encendido/apagado de luces, ajuste del termostato, etc.  

---

## Broker y Plataforma Principal
El broker es una **Raspberry Pi ejecutando Home Assistant**.  
- **Home Assistant**: plataforma de automatización del hogar de código abierto que se centra en la privacidad y la localización.  
- Recibe la información de los sensores, la procesa y envía las instrucciones correspondientes a los actuadores.  

---

## Flujo de Datos
1. Los datos de las ESP32 se envían al **broker MQTT** en la Raspberry Pi.  
2. Gracias a la programación en **Node-RED**, los datos se almacenan en **InfluxDB** (base de datos).  
3. Finalmente, **Grafana** interpreta estos datos para su **visualización y análisis eficiente**.  

---

## Objetivo Adicional
El proyecto también buscará la **integración más fácil posible en las diferentes localizaciones de la vivienda**:
- Minimizar alteraciones en la estructura existente de la casa durante la instalación de sensores y actuadores.  
- Hacer que el sistema sea **accesible y fácil de usar** para todos los miembros de la familia.  

---

## Nota Final
Este proyecto se desarrolló bajo tiempos y recursos limitados; por ello **existen múltiples aspectos susceptibles de mejora**, especialmente en **seguridad**, **escalabilidad**, **desarrollo del software** y **optimización de recursos**.

---
