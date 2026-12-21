# MiniRover 6 ruedas

Prototipo de vehículo robótico de seis ruedas controlado por Bluetooth mediante dos placas Arduino comunicadas por I2C (arquitectura maestro-esclavo), programado en Arduino IDE.

<p align="center">
  <img src="./assets/minirover.jpg" alt="Prototipo MiniRover de seis ruedas" width="560">
</p>

## Demostración y documentación

- **Video en TikTok:** [Ver demostración](https://www.tiktok.com/@cyber_penguin777/video/7567701671804013831)
- **Video en Instagram:** [Ver reel](https://www.instagram.com/reel/DQhWza9EQMe/)
- **Presentación del proyecto:** [Ver en Canva](https://canva.link/pwyz9hr7hmvp4el)

## Mi participación

En este proyecto me encargué de la parte electrónica: conexión de etapas de potencia, alimentación, bus I2C y programación de ambos microcontroladores en Arduino IDE.

## Diagrama de armado

El shield L293D está diseñado para montarse directamente encima del **Arduino UNO**, encajando sus pines sobre todos los encabezados de la placa; por eso en el diagrama el UNO queda oculto debajo del L293D.

![Diagrama de armado del MiniRover](./assets/armado.jpg)

## Arquitectura maestro-esclavo (I2C)

| Placa | Rol | Controlador | Motores que maneja | Pines / dirección |
| :--- | :--- | :--- | :--- | :--- |
| Arduino Nano | Maestro | L9110 (doble puente H) | 2 delanteros (`Motor A` y `Motor B`) | `A_IN1 = 9`, `A_IN2 = 10`, `B_IN1 = 5`, `B_IN2 = 6` |
| Arduino UNO | Esclavo | Shield L293D (`AFMotor.h`) | 4 medios y traseros (`motor1` a `motor4`) | Dirección I2C `8` |

La comunicación entre el módulo Bluetooth **HC-06** y el Arduino Nano corre por puerto serial a `9600` baudios. El Nano ejecuta el movimiento de las ruedas delanteras y reenvía el comando correspondiente por I2C al UNO para sincronizar las otras cuatro ruedas.

### Tabla de comandos

| Carácter (Bluetooth) | Mensaje I2C al UNO | Acción |
| :---: | :--- | :--- |
| `F` | `adelante` | Las seis ruedas avanzan |
| `B` | `atras` | Las seis ruedas retroceden |
| `L` | `izquierda` | Giro sobre su eje a la izquierda |
| `R` | `derecha` | Giro sobre su eje a la derecha |
| `S` | `detener` | Detiene todos los motores |

## Estructura del repositorio

```text
minirover/
├── NANO/
│   └── NANO.ino        # Código maestro (Bluetooth HC-06 + I2C + L9110)
├── UNO/
│   └── UNO.ino         # Código esclavo (I2C dirección 8 + shield L293D)
└── assets/
    ├── minirover.jpg   # Foto del prototipo armado
    └── armado.jpg      # Diagrama de conexiones
```

## Cómo cargar el código

1. Abre **Arduino IDE**.
2. Para la placa **Arduino UNO**, instala la biblioteca `Adafruit Motor Shield library` (`AFMotor.h`) desde el gestor de bibliotecas y carga `UNO/UNO.ino`.
3. Para la placa **Arduino Nano**, carga `NANO/NANO.ino` (solo requiere `Wire.h`, incluida en el entorno).
4. Empareja el módulo **HC-06** con tu teléfono o terminal Bluetooth a `9600` baudios y envía los caracteres `F`, `B`, `L`, `R` o `S`.
