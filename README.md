# 🚙 Vehículo 4x4 — Arduino + Tinkercad

Este proyecto muestra la simulación de un **vehículo 4x4 controlado por Arduino UNO** y diseñado en **Tinkercad**.  
El sistema controla **cuatro motores DC** mediante un **driver L293D**, integrando un **sensor ultrasónico HC-SR04** para evitar colisiones y permitir desplazamientos automáticos controlados por comandos enviados desde el monitor serial o un módulo Bluetooth HC-05.

---

## 🧠 Descripción del proyecto

El vehículo cuenta con **tracción en las cuatro ruedas (4x4)**, controlada en pares mediante un puente H doble L293D.  
Cada par de motores (izquierdo y derecho) está gobernado por señales PWM que permiten regular la velocidad de avance o retroceso.  
El sistema detecta obstáculos usando el sensor ultrasónico, deteniendo el movimiento si un objeto se encuentra dentro del umbral de seguridad definido.

El programa recibe comandos desde el **Monitor Serial** o desde un **módulo Bluetooth (HC-05)** configurado a 9600 bps.  
Los comandos controlan el sentido del movimiento y los parámetros de funcionamiento del vehículo:

**Comandos disponibles**
- `FORWARD` → Avanza  
- `BACK` → Retrocede  
- `LEFT` → Gira a la izquierda  
- `RIGHT` → Gira a la derecha  
- `STOP` → Detiene los motores  
- `SET_SPEED:<0–255>` → Cambia la velocidad PWM  
- `SET_DISTANCE_THRESHOLD:<5–300>` → Define la distancia mínima de seguridad (cm)  
- `SET_STEP_MS:<20–2000>` → Ajusta la duración del movimiento por comando (ms)

> El sistema implementa un **control por pulsos no bloqueantes**, lo que permite ejecutar acciones de duración definida sin detener el resto del programa.

---

## ⚙️ Componentes utilizados

- 1 × Arduino UNO  
- 1 × **Driver L293D**  
- 4 × Motores DC (para tracción 4x4)  
- 1 × **Sensor ultrasónico HC-SR04**  
- (Opcional) 1 × **Módulo Bluetooth HC-05**  
- 1 × Batería de 9V  
- 1 × Protoboard  
- Cables de conexión (jumpers)

---

## 🧩 Archivos del proyecto

- `sketch.ino` → Código principal del vehículo  
- `/images/schema.png` → Imagen del circuito simulado  
- `README.md` → Documentación del proyecto  

---

## 📸 Circuito en Tinkercad

![Circuito en Tinkercad](images/schema.png)

---

## 🚀 Cómo probar el proyecto

1. Descarga este repositorio.  
2. Abre el archivo `sketchup.ino` en el **Arduino IDE**.  
3. Conecta tu **Arduino UNO** al circuito mostrado.  
4. Verifica las conexiones del **L293D**:
   - **Lado izquierdo:** `ENA=5`, `IN1=2`, `IN2=3`  
   - **Lado derecho:** `ENB=6`, `IN3=4`, `IN4=7`
5. Conecta el sensor **HC-SR04**:
   - `TRIG=8`, `ECHO=9`
6. Alimenta el sistema con una batería de **9V**.  
7. Abre el **Monitor Serial (9600 bps)** o empareja el **módulo Bluetooth HC-05**.  
8. Envía los comandos mencionados (`FORWARD`, `BACK`, `LEFT`, `RIGHT`, `STOP`).  
9. El vehículo se moverá por pulsos de tiempo controlado (`stepMs`) y se detendrá automáticamente ante obstáculos dentro de la distancia configurada.

---

## 🎥 Redes sociales

Sigue el desarrollo y las demostraciones de este y otros proyectos:

- 📱 **TikTok:** [code.in.mins](https://www.tiktok.com/@code.in.mins)  
- ▶️ **YouTube:** [code-in-mins](https://youtube.com/@code-in-mins)

---

## 🧾 Licencia

Este proyecto está disponible bajo la licencia **MIT**.  
Puedes usarlo, modificarlo y compartirlo con fines educativos o personales, citando al autor.

---

## 👨‍💻 Autor

Proyecto desarrollado por **Code in mins**  
> Experimentos, simulaciones y prototipos para aprender electrónica y robótica de forma práctica.