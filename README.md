# Pupi · Mascota electrónica con ESP32

Pupi es una mascota electrónica de bolsillo desarrollada con el microcontrolador ESP32. El usuario puede alimentarla, jugar con ella, ponerla a dormir, limpiarla y acariciarla mediante un menú que se presenta en una pantalla a color. La expresión de Pupi cambia de acuerdo con las actividades realizadas y el tiempo que transcurre entre ellas.

El diseño comprende el programa del microcontrolador, la interfaz gráfica, el circuito de selección de las actividades y la [carcasa](carcasa/README.md). La separación entre el comportamiento de la mascota y la representación gráfica permite comprobar en el computador cómo responde Pupi a una secuencia de acciones antes de cargar el programa en el ESP32.

## Comportamiento de la mascota

En el [modelo de Pupi](src/PetModel.cpp) se utilizan cinco variables para representar la alimentación, la energía, la felicidad, la limpieza y el cariño. A cada variable se le asignó un valor entre 0 y 100. Una misma actividad puede modificar varias de ellas y el efecto de repetirla depende de los valores que se tenían al comenzar.

Al seleccionar **Jugar**, por ejemplo, la felicidad aumenta en 22 unidades y la energía disminuye en 12. Si antes de jugar se tenían 15 unidades de energía, al finalizar quedan tres. Al seleccionar nuevamente la misma actividad la energía se agota y su indicador permanece en cero. De esta manera la expresión de la mascota puede cambiar aunque el usuario continúe seleccionando la misma opción.

El [controlador](src/AppController.cpp) interpreta el giro del codificador rotatorio o *encoder* y las pulsaciones de los botones. Una vez seleccionada la actividad, el modelo actualiza el estado de Pupi y la [interfaz gráfica](src/PetView.cpp) dibuja la expresión y los indicadores correspondientes. Las necesidades se actualizan periódicamente cada diez segundos. En la pantalla principal la animación puede avanzar cada 700 ms, independientemente de esta actualización.

## Prueba del modelo y compilación para el ESP32

El [programa de prueba](tests/pet.cpp) inicializa el modelo en el instante 100 ms. Al consultarlo en 10.099 ms aún no ha transcurrido el primer intervalo de diez segundos. Un milisegundo después el indicador de alimentación pasa de 82 a 80 y el de energía de 78 a 77. También se verifica la respuesta de la mascota al seleccionar las distintas actividades y al repetir catorce veces la opción de juego.

La prueba se ejecuta con `make test` en un computador con Make y un compilador de C++14. El resultado esperado es `PASS PetModel`. Para compilar el programa que se carga en el ESP32 se utiliza PlatformIO desde la raíz del repositorio.

```sh
pio run -e esp32dev
```

En [platformio.ini](platformio.ini) se indican las versiones de la plataforma y de las bibliotecas de Adafruit. La compilación de referencia requirió 22.520 bytes de RAM y 295.685 bytes de memoria flash. El comando genera el archivo de programación. La carga en la tarjeta se realiza por separado.

## Conexión y montaje

La figura muestra la disposición de la pantalla, el codificador, la placa y la batería. En la [vista tridimensional](carcasa/vista-3d-pupi.html) se pueden examinar también las aberturas de los conectores una vez descargado el archivo.

![Distribución de la pantalla, el encoder, la placa y la batería](carcasa/vista.png)

La pantalla ST7735 se comunica con el ESP32 mediante SPI. En la [configuración de referencia](include/Config.h), los pines GPIO 5, 2 y 4 corresponden a la selección de la pantalla (CS), la identificación de los datos y comandos (DC) y el reinicio del controlador (RST). El codificador utiliza los pines 32 y 33. Los pulsadores de selección y retorno se conectan a los pines 27 y 25. Al deshabilitar `USE_ROTARY_ENCODER` se utilizan los pulsadores asociados a los pines 15, 27 y 26.

En la carpeta de la carcasa se incluyen las piezas en formato STL y las dimensiones que se deben contrastar con las de los componentes disponibles antes de imprimirlas. Las bibliotecas y herramientas externas conservan sus respectivas licencias.

Diseño y desarrollo de Rosnnel Moncada. La [licencia de estudio individual](LICENSE) permite estudiar y modificar el material en privado. La docencia institucional que requiera autorización se ofrece mediante licencia de pago. El uso comercial se acuerda por separado.
