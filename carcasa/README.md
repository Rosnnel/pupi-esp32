# Carcasa de Pupi para placa universal

La carcasa de Pupi es un conjunto de piezas para impresión en 3D que permite montar la pantalla, los controles, la placa del ESP32 y la batería de la mascota electrónica. El diseño se realizó para una placa universal de 70 × 50 mm. Al unir el frontal y la base se obtiene una envolvente de 90 × 80 × 44 mm, sin incluir la perilla.

La pantalla y el codificador rotatorio se fijan al frontal. En la base se sujeta la placa mediante cuatro presillas y debajo de ella se ubica la batería. La figura muestra la pieza que separa la celda de las soldaduras y permite identificar la posición de los conectores con respecto a la placa.

![Montaje de la pantalla, encoder, placa universal y batería](vista.png)

Vista desde el frente, la abertura del conector USB de programación se encuentra a la izquierda y las del puerto de carga y el interruptor se encuentran a la derecha. Al descargar y abrir la [vista tridimensional](vista-3d-pupi.html) en el navegador se puede girar el conjunto para observar las caras laterales.

## Piezas y elementos de fijación

| Pieza | Cantidad | Montaje |
|---|---:|---|
| [Frontal](frontal.stl) | 1 | Cuatro autorroscantes para plástico Ø2,5 × 8 mm, con cabeza de Ø5,3 mm o menos. Cierran contra los postes de la base. |
| [Base](base.stl) | 1 | Contiene los apoyos de la placa, la bandeja y las aberturas laterales. |
| [Presilla para placa](presilla-pcb.stl) | 4 | Un autorroscante Ø2,5 × 8 mm por presilla. El extremo largo mira hacia dentro y pisa el borde de la placa. |
| [Separador de la LiPo](separador-lipo.stl) | 1 | Dos autorroscantes Ø2 × 5 mm, con cabeza de hasta 1,2 mm de altura, sobre los postes a ambos lados de la celda. |

La pantalla se fija a los postes del frontal mediante cuatro tornillos autorroscantes de Ø2 × 4 mm. Para el espesor de referencia de 1,6 mm de la placa de la pantalla, los apoyos se encuentran a 6,8 mm de la cara exterior y el vidrio queda a 3,05 mm de esta misma cara. El tornillo más próximo al ESP32 deja una holgura nominal de 0,8 mm. En la salida del cableado se debe tener en cuenta el espacio que ocupan los terminales y el conector acoplado.

El casquillo roscado del codificador atraviesa el frontal y se sujeta por fuera mediante la arandela y la tuerca. La perilla se coloca después de ajustar la tuerca. El orificio de retorno admite un pulsador de panel de Ø7,2 mm. Si se utiliza un pulsador para montaje en placa se requiere un soporte y un actuador que atraviese el frontal.

## Comprobación de las dimensiones

La tabla relaciona las dimensiones utilizadas en el modelo con las medidas que se deben tomar sobre los componentes disponibles. Los archivos conservan la orientación de impresión. Al revisarlos en el laminador se debe mantener la escala al 100 % y verificar la formación de los puentes sobre las aberturas laterales.

| Elemento | Referencia del modelo | Comprobación física |
|---|---|---|
| Placa universal | 70 × 50 × 1,6 mm. Reserva de 2,5 mm para terminales y cableado bajo la placa. | Medir ancho, largo y espesor. Dejar unos 3 mm sin soldaduras junto a los dos bordes largos, en las zonas de las presillas. Recortar los terminales y pasar los cables gruesos por la cara superior o los costados. |
| TFT | PCB de 56 × 34 mm, cuatro centros de 50 × 28 mm, ventana de 36,2 × 29,2 mm. | Medir la distancia entre centros y el desfase entre el PCB y el área iluminada. Comprobar la altura del vidrio y la salida del cable. |
| Encoder | Casquillo en paso de Ø7,4 mm con 1,8 mm de espesor de panel en la zona de fijación. PCB de 20 × 26 mm orientado con el conector hacia abajo. | Medir diámetro y largo útil de la rosca, espacio para la tuerca y altura del conector con el cable puesto. |
| LiPo | Una celda de hasta 50 × 36 × 8 mm, más la salida del cable. | Comprobar el tamaño con la funda. La barrera debe cerrar sin comprimir la celda. |
| USB e interruptor | USB en huecos de 14,5 × 8 mm. Ranura del interruptor de 9 × 3,8 mm. | Presentar los conectores completos y comprobar su profundidad. La ranura del deslizador se dimensionó por referencia. Fijar el cuerpo detrás con sus pestañas o un soporte aislante que se adapte al interruptor real. |

La separación nominal entre los postes de las presillas es de 50,4 mm. Para aumentarla a 51,4 mm se puede modificar `clamp_edge_offset` de 3,5 a 4,0 mm. Con este cambio se conserva un apoyo de 1,4 mm. Al desplazar el cargador 0,7 mm hacia el centro se aumenta la holgura lateral de 0,1 a 0,8 mm. El ajuste final se comprueba presentando los componentes físicos y verificando que la inserción de los conectores no desplace la placa.

## Generación de las piezas

La clase `Dimensions` de [modelo.py](modelo.py) reúne las dimensiones del conjunto. Con NumPy y Manifold3D 4 instalados, al ejecutar `python3 modelo.py` desde esta carpeta se comprueban las interferencias del modelo y se actualizan los archivos STL y las mallas de la vista tridimensional. Para generar la imagen del montaje se ejecuta `python3 render_montaje.py` con Pillow instalado.

[Descripción del sistema](../README.md) · [Condiciones de uso](../LICENSE)
