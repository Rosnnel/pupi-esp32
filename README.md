# Pupi · Mascota de bolsillo con ESP32

Pupi combina una pantalla ST7735, un encoder giratorio y un modelo de estado que evoluciona con el tiempo. Comer, jugar, dormir, limpiar y dar cariño modifican cinco necesidades. La expresión de la mascota depende de la combinación de esos valores.

![Despiece de Pupi con pantalla, encoder, placa y piezas de la carcasa](carcasa/vista.png)

## Dos formas de probarlo

**Lógica sin hardware.** Con Make y un compilador C++14, ejecuta

```sh
make test
```

El resultado esperado es `PASS PetModel`. La [prueba de escritorio](tests/pet.cpp) compila el modelo del firmware con sustitutos mínimos de Arduino y de dos constantes de color. Usa tiempos explícitos y valores aleatorios deterministas. Comprueba los umbrales temporales, las cinco acciones, la saturación entre 0 y 100, el cambio de ánimo y el paso de los minutos.

**Firmware completo.** Con PlatformIO Core disponible, ejecuta

```sh
pio run -e esp32dev
```

La primera compilación puede descargar las dependencias de [platformio.ini](platformio.ini). El entorno fija Espressif32 7.0.1, Adafruit GFX 1.12.6 y ST7735/ST7789 1.11.0. La compilación comprobada generó `.pio/build/esp32dev/firmware.bin` y reportó 22.520 bytes de RAM y 295.685 bytes de flash. El comando solo compila.

## Diseño del firmware

| Componente | Responsabilidad |
|---|---|
| [PetModel](src/PetModel.cpp) | Cada 10 s actualiza las necesidades. Cada 700 ms puede avanzar la animación. Calcula el ánimo por prioridades. |
| [AppController](src/AppController.cpp) | Convierte el giro y las pulsaciones en navegación, mensajes y acciones. |
| [PetView](src/PetView.cpp) | Dibuja la mascota, los indicadores y el menú en la TFT. |
| [Config](include/Config.h) | Agrupa los GPIO, tiempos, colores y la selección de entrada. |

Una prueba útil para entender el modelo es jugar varias veces seguidas. Aunque aumente la felicidad, el gasto de energía y de alimento puede terminar cambiando la expresión a `Sick`. Esa prioridad está definida en `updateMood()`.

## Interfaz y mecánica

La configuración de referencia usa SPI de hardware para la pantalla, con CS en GPIO 5, DC en 2 y RST en 4. El encoder usa 32 y 33, selección en 27 y volver en 25. Al desactivar `USE_ROTARY_ENCODER`, la navegación usa los botones 15, 27 y 26. Contrasta la asignación con el modelo de placa que tengas.

La [carcasa](carcasa/README.md) mide 90 × 80 × 44 mm sin la perilla. Incluye cuatro modelos STL, generadores de geometría y una [vista 3D](carcasa/vista-3d-pupi.html) que puedes abrir en el navegador tras clonar. La prueba del modelo y la compilación cubren software. El ajuste de las piezas, la respuesta de los controles y la pantalla se validan en el prototipo físico.

## Procedencia y atribución

Esta edición usa mensajes de demostración, fija las versiones de las dependencias principales y añade una prueba de escritorio. El material de la carcasa se concentra en el diseño mecánico.

Diseño de Rosnnel Moncada. [Licencia de estudio individual](LICENSE). La docencia institucional que requiere autorización y los usos comerciales se contratan por separado. Las bibliotecas de Adafruit y las herramientas externas conservan sus respectivas licencias.
