# Pupi · Implementación de una mascota electrónica con ESP32

Para que una mascota electrónica pueda manifestar que tiene hambre o que necesita descansar, es necesario tener en cuenta las actividades que ha realizado y el tiempo transcurrido entre ellas. Por ejemplo, después de jugar varias veces, la mascota puede estar contenta y a la vez encontrarse cansada.

Para representar este comportamiento en Pupi se utilizan cinco indicadores que representan la alimentación, la energía, la felicidad, la limpieza y el cariño. El valor de cada uno de ellos varía entre 0 y 100 y de la combinación de estos valores depende la expresión que se presenta en la pantalla.

Por ejemplo, al seleccionar la opción **Jugar** se incrementa la felicidad en 22 unidades y se disminuye la energía en 12. Si la mascota dispone de 15 unidades de energía, después de jugar le quedan tres. Al repetir la acción se agota la energía y el indicador permanece en cero hasta que se realice una acción que permita recuperarla.

Para realizar estas operaciones se utiliza un microcontrolador ESP32, encargado de ejecutar el programa, leer las acciones del usuario y actualizar la pantalla a color (TFT). Al girar la perilla de un codificador rotatorio o *encoder* se recorren las opciones del menú y con el pulsador de selección se indica la actividad que se desea realizar.

## Organización del programa

El [controlador de la aplicación](src/AppController.cpp) interpreta el giro y las pulsaciones del encoder. Cuando se selecciona una acción, el [modelo](src/PetModel.cpp) actualiza las variables correspondientes y determina la expresión que debe presentar la mascota. La [interfaz gráfica](src/PetView.cpp) utiliza esta información para dibujar los indicadores, el menú y la expresión en la pantalla.

La actualización periódica de las necesidades se realiza cada diez segundos. Por otra parte, la animación puede avanzar cada 700 ms. Al manejar estos intervalos por separado se pueden realizar varios cambios en la representación gráfica durante el tiempo que transcurre entre dos actualizaciones de las necesidades.

## Prueba de funcionamiento

En el [programa de prueba](tests/pet.cpp) el modelo se inicializa en el instante 100 ms. Al consultarlo en 10.099 ms aún no se ha completado el primer intervalo de diez segundos. Al realizar la consulta un milisegundo después se actualizan los indicadores. En ese instante el indicador de alimentación pasa de 82 a 80 y el de energía de 78 a 77. El programa comprueba también las acciones de alimentar, limpiar, acariciar y dormir. Finalmente, al repetir catorce veces la acción de jugar se verifica que los indicadores de energía y alimentación lleguen a cero y que cambie el estado de la mascota.

Para realizar esta comprobación en el computador se requieren Make y un compilador de C++14. El comando `make test` debe finalizar con el mensaje `PASS PetModel`. Para generar el programa que se va a cargar en la tarjeta se utiliza PlatformIO desde la raíz del repositorio.

```sh
pio run -e esp32dev
```

El archivo [platformio.ini](platformio.ini) especifica las versiones de la plataforma y de las bibliotecas de Adafruit. En la compilación de referencia se utilizaron 22.520 bytes de RAM y 295.685 bytes de memoria flash. La compilación genera el archivo de programación y deja pendiente su carga en el ESP32.

## Distribución de los componentes

La figura muestra la ubicación de la pantalla y el encoder con respecto a la placa y al compartimiento de la batería. Esta distribución permite establecer la posición de las aberturas antes de imprimir las dos partes de la carcasa.

![Distribución de la pantalla, el encoder, la placa y la batería](carcasa/vista.png)

El ESP32 envía la información a la pantalla ST7735 mediante una interfaz de comunicación serial (SPI). En la [configuración de referencia](include/Config.h) se utilizan los pines de propósito general (GPIO) 5, 2 y 4 para seleccionar la pantalla (CS), distinguir un dato de un comando (DC) y reiniciar el controlador (RST), respectivamente. El encoder utiliza los GPIO 32 y 33, el pulsador de selección utiliza el 27 y el de retorno el 25. Al deshabilitar `USE_ROTARY_ENCODER` se utilizan los pulsadores asociados a los GPIO 15, 27 y 26.

En la [descripción de la carcasa](carcasa/README.md) se incluyen los archivos STL, las dimensiones y el procedimiento para regenerar las piezas. La [vista tridimensional](carcasa/vista-3d-pupi.html) permite examinar el conjunto desde el navegador después de descargarlo. Las dimensiones de la pantalla, los conectores y la batería se deben verificar sobre los componentes disponibles antes de realizar la impresión.

Las bibliotecas y las herramientas externas conservan sus respectivas licencias.

Diseño y desarrollo de Rosnnel Moncada. La [licencia de estudio individual](LICENSE) permite estudiar y modificar el material en privado. La docencia institucional que requiera autorización se ofrece mediante licencia de pago. El uso comercial se acuerda por separado.
