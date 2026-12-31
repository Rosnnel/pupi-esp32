# Diseño de la carcasa de Pupi para placa universal

Para utilizar la mascota electrónica Pupi se requiere observar la pantalla, girar la perilla y accionar los pulsadores una vez se ha cerrado la carcasa. Por esta razón, además de establecer el espacio que ocupan los componentes en el interior, se debe determinar la posición que van a tener con respecto a la cara exterior de la pieza frontal.

La pantalla y el codificador rotatorio, denominado también *encoder*, se fijan al frontal. En la base se sujeta la placa universal de 70 × 50 mm mediante cuatro presillas. Al unir las dos piezas se obtiene un conjunto de 90 × 80 × 44 mm, sin incluir la perilla.

En la figura se puede observar la ubicación de la batería debajo de la placa y la pieza que la separa de las soldaduras. Al observar el conjunto de frente, la abertura del conector USB de programación se encuentra a la izquierda y las del puerto de carga y el interruptor se encuentran a la derecha.

![Montaje de la pantalla, encoder, placa universal y batería](vista.png)

Al descargar y abrir la [vista tridimensional](vista-3d-pupi.html) en el navegador se puede girar el conjunto para observar las aberturas laterales.

## Piezas y tornillos

| Pieza | Cantidad | Montaje |
|---|---:|---|
| [Frontal](frontal.stl) | 1 | Cuatro autorroscantes para plástico Ø2,5 × 8 mm, con cabeza de Ø5,3 mm o menos. Cierran contra los postes de la base. |
| [Base](base.stl) | 1 | Contiene los apoyos de la placa, la bandeja y las aberturas laterales. |
| [Presilla para placa](presilla-pcb.stl) | 4 | Un autorroscante Ø2,5 × 8 mm por presilla. El extremo largo mira hacia dentro y pisa el borde de la placa. |
| [Separador de la LiPo](separador-lipo.stl) | 1 | Dos autorroscantes Ø2 × 5 mm, con cabeza de hasta 1,2 mm de altura, sobre los postes a ambos lados de la celda. |

Cuatro autorroscantes Ø2 × 4 mm sujetan la pantalla a los postes del frontal, tomando como referencia un PCB de 1,6 mm. El casquillo roscado del encoder atraviesa el frontal y se fija con su arandela y tuerca por fuera. La perilla se coloca después de apretar la tuerca. El orificio de Volver admite un pulsador de panel de Ø7,2 mm. Si se reutiliza un pulsador suelto, hace falta fijarlo a una plaquita o a un soporte y añadir un actuador que atraviese el frontal.

El vidrio de referencia queda a **3,05 mm de la cara exterior**. El PCB de la TFT apoya en los postes a 6,8 mm. Para conservar este espacio se pueden utilizar conductores soldados que salgan hacia el lateral o una tira acodada si se dispone de espacio suficiente para los dos conectores. El tornillo de la TFT más próximo al ESP32 deja solo 0,8 mm de margen en la envolvente nominal.

Los archivos conservan la orientación de impresión. Antes de imprimir se debe revisar en el laminador la formación de los puentes sobre las aberturas laterales, manteniendo la escala al 100 %. La comprobación realizada en el modelo corresponde a las dimensiones de referencia. El ajuste final depende de las dimensiones de los componentes disponibles y de las tolerancias del proceso de impresión.

## Dimensiones que se deben verificar antes de la impresión

| Elemento | Referencia del modelo | Comprobación física |
|---|---|---|
| Placa universal | 70 × 50 × 1,6 mm. Reserva de 2,5 mm para terminales y cableado bajo la placa. | Medir ancho, largo y espesor. Dejar unos 3 mm sin soldaduras junto a los dos bordes largos, en las zonas de las presillas. Recortar los terminales y pasar los cables gruesos por la cara superior o los costados. |
| TFT | PCB de 56 × 34 mm, cuatro centros de 50 × 28 mm, ventana de 36,2 × 29,2 mm. | Medir la distancia entre centros y el desfase entre el PCB y el área iluminada. Comprobar la altura del vidrio y la salida del cable. |
| Encoder | Casquillo en paso de Ø7,4 mm con 1,8 mm de espesor de panel en la zona de fijación. PCB de 20 × 26 mm orientado con el conector hacia abajo. | Medir diámetro y largo útil de la rosca, espacio para la tuerca y altura del conector con el cable puesto. |
| LiPo | Una celda de hasta 50 × 36 × 8 mm, más la salida del cable. | Comprobar el tamaño con la funda. La barrera debe cerrar sin comprimir la celda. |
| USB e interruptor | USB en huecos de 14,5 × 8 mm. Ranura del interruptor de 9 × 3,8 mm. | Presentar los conectores completos y comprobar su profundidad. La ranura del deslizador se dimensionó por referencia. Fijar el cuerpo detrás con sus pestañas o un soporte aislante que se adapte al interruptor real. |

La separación entre los postes de las presillas es de 50,4 mm. Si el ancho de la placa o la tolerancia del proceso de impresión impiden el montaje, al cambiar `clamp_edge_offset` de 3,5 a 4,0 mm se obtiene una separación nominal de 51,4 mm y se conserva un apoyo de 1,4 mm. Para el cargador, el desplazamiento de 0,7 mm hacia el centro permite aumentar la holgura lateral del modelo de 0,1 a 0,8 mm. Antes de ajustar los tornillos se debe comprobar que los conectores se puedan insertar sin desplazar la placa.

## Generación de las piezas

Las dimensiones se encuentran en la clase `Dimensions` de [modelo.py](modelo.py). La ejecución de `python3 modelo.py` desde esta carpeta requiere NumPy y Manifold3D 4, comprueba las interferencias del modelo y actualiza los archivos STL y las mallas de la vista tridimensional. Para generar nuevamente la imagen del montaje se debe ejecutar `python3 render_montaje.py` con Pillow instalado.

[Descripción del sistema](../README.md) · [Condiciones de uso](../LICENSE)
