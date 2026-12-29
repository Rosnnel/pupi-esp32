# Pupi · Implementación de una mascota electrónica con ESP32

Para representar el comportamiento de una mascota electrónica se requiere conservar información acerca de las acciones realizadas por el usuario y del tiempo transcurrido entre ellas. Por ejemplo, al seleccionar la opción de juego se incrementa el indicador de felicidad, pero también se consumen energía y alimento. Si se realiza varias veces la misma acción, la expresión que se presenta en la pantalla puede cambiar aun cuando el usuario continúe seleccionando la opción de juego.

Para ello, en Pupi se definieron cinco variables asociadas a la alimentación, la energía, la felicidad, la limpieza y el cariño. A partir de sus valores se determina el estado de la mascota. La selección de las acciones se realiza mediante un encoder y los resultados se presentan en una pantalla TFT controlada por el ESP32.

## Organización del programa

El [controlador de la aplicación](src/AppController.cpp) interpreta el giro y las pulsaciones del encoder. Cuando se selecciona una acción, el [modelo](src/PetModel.cpp) actualiza las variables correspondientes y determina la expresión que debe presentar la mascota. La [interfaz gráfica](src/PetView.cpp) utiliza esta información para dibujar los indicadores, el menú y la expresión en la pantalla.

La actualización periódica de las necesidades se realiza cada diez segundos. Por otra parte, la animación puede avanzar cada 700 ms. Al manejar estos intervalos por separado se pueden realizar varios cambios en la representación gráfica durante el tiempo que transcurre entre dos actualizaciones de las necesidades.

## Prueba de funcionamiento

En el [programa de prueba](tests/pet.cpp) el modelo se inicializa en el instante 100 ms. Al consultarlo en 10.099 ms aún no se ha completado el primer intervalo de diez segundos. Al realizar la consulta un milisegundo después se actualizan los indicadores. En la misma prueba se ejecutan las acciones de alimentar, limpiar, acariciar, dormir y jugar, y se comprueba que los valores se mantengan entre 0 y 100.

Para realizar esta comprobación en el computador se requiere Make y un compilador de C++14. El comando `make test` debe finalizar con el mensaje `PASS PetModel`. Para compilar el firmware de la tarjeta se utiliza PlatformIO desde la raíz del repositorio.

```sh
pio run -e esp32dev
```

El archivo [platformio.ini](platformio.ini) especifica las versiones de la plataforma y de las bibliotecas de Adafruit. En la compilación de referencia se utilizaron 22.520 bytes de RAM y 295.685 bytes de memoria flash. La compilación genera el archivo de programación y deja pendiente su carga en el ESP32.

## Distribución de los componentes

La figura muestra la ubicación de la pantalla y el encoder con respecto a la placa y al compartimiento de la batería. Esta distribución permite establecer la posición de las aberturas antes de imprimir las dos partes de la carcasa.

![Distribución de la pantalla, el encoder, la placa y la batería](carcasa/vista.png)

En la [configuración de referencia](include/Config.h) se utiliza el puerto SPI del ESP32 para la ST7735, con CS, DC y RST en los GPIO 5, 2 y 4, respectivamente. El encoder utiliza los GPIO 32 y 33, el pulsador de selección utiliza el 27 y el de retorno el 25. Al deshabilitar `USE_ROTARY_ENCODER` se utilizan los pulsadores asociados a los GPIO 15, 27 y 26.

En la [descripción de la carcasa](carcasa/README.md) se incluyen los archivos STL, las dimensiones y el procedimiento para regenerar las piezas. La [vista tridimensional](carcasa/vista-3d-pupi.html) permite examinar el conjunto desde el navegador después de descargarlo. Las dimensiones de la pantalla, los conectores y la batería se deben verificar sobre los componentes disponibles antes de realizar la impresión.

Las bibliotecas y las herramientas externas conservan sus respectivas licencias.

Diseño y desarrollo de Rosnnel Moncada. La [licencia de estudio individual](LICENSE) permite estudiar y modificar el material en privado. La docencia institucional que requiera autorización se ofrece mediante licencia de pago. El uso comercial se acuerda por separado.
