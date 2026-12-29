# Carcasa de Pupi para placa universal

La carcasa mide **90 × 80 × 44 mm**, con ambas mitades cerradas y sin contar la perilla. La placa de 70 × 50 mm se monta en horizontal. Los bordes quedan sujetos por cuatro presillas y los postes de cierre dejan libre el paso de la placa. La batería va en el fondo, en un compartimento separado de las soldaduras por una pieza rígida. Vista de frente, el USB de programación queda a la izquierda y el USB de carga y el interruptor, a la derecha.

![Montaje de la pantalla, encoder, placa universal y batería](vista.png)

[Vista 3D giratoria](vista-3d-pupi.html)

## Piezas y tornillos

| Imprime | Cantidad | Montaje |
|---|---:|---|
| [Frontal](frontal.stl) | 1 | Cuatro autorroscantes para plástico Ø2,5 × 8 mm, con cabeza de Ø5,3 mm o menos. Cierran contra los postes de la base. |
| [Base](base.stl) | 1 | Contiene los apoyos de la placa, la bandeja y las aberturas laterales. |
| [Presilla para placa](presilla-pcb.stl) | 4 | Un autorroscante Ø2,5 × 8 mm por presilla. El extremo largo mira hacia dentro y pisa el borde de la placa. |
| [Separador de la LiPo](separador-lipo.stl) | 1 | Dos autorroscantes Ø2 × 5 mm, con cabeza de hasta 1,2 mm de altura, sobre los postes a ambos lados de la celda. |

Cuatro autorroscantes Ø2 × 4 mm sujetan la pantalla a los postes del frontal, tomando como referencia un PCB de 1,6 mm. El casquillo roscado del encoder atraviesa el frontal y se fija con su arandela y tuerca por fuera. La perilla se coloca después de apretar la tuerca. El orificio de Volver admite un pulsador de panel de Ø7,2 mm. Si se reutiliza un pulsador suelto, hace falta fijarlo a una plaquita o a un soporte y añadir un actuador que atraviese el frontal.

El vidrio de referencia queda a **3,05 mm de la cara exterior**. El PCB de la TFT apoya en los postes a 6,8 mm. Usa hilos soldados de perfil bajo hacia el lateral, o una tira acodada si el conector cabe con su pareja. El tornillo de la TFT más próximo al ESP32 deja solo 0,8 mm de margen en la envolvente nominal.

Las piezas salen orientadas para impresión. Prueba a escala 100 % y revisa los puentes de los puertos laterales en el laminador. El modelo ya se comprobó con las envolventes de referencia. El ajuste de los módulos, los conectores y el juego de la impresión se confirma presentando las piezas físicas.

## Cotas que debes verificar antes de imprimir

| Elemento | Referencia del modelo | Comprobación física |
|---|---|---|
| Placa universal | 70 × 50 × 1,6 mm. Reserva de 2,5 mm para terminales y cableado bajo la placa. | Mide ancho, largo y espesor. Deja unos 3 mm sin soldaduras junto a los dos bordes largos, en las zonas de las presillas. Recorta los terminales y enruta los cables gruesos por la cara superior o los costados. |
| TFT | PCB de 56 × 34 mm, cuatro centros de 50 × 28 mm, ventana de 36,2 × 29,2 mm. | Mide la distancia entre centros y el desfase entre el PCB y el área iluminada. Comprueba la altura del vidrio y la salida del cable. |
| Encoder | Casquillo en paso de Ø7,4 mm con 1,8 mm de espesor de panel en la zona de fijación. PCB de 20 × 26 mm orientado con el conector hacia abajo. | Mide diámetro y largo útil de la rosca, espacio para la tuerca y altura del conector con el cable puesto. |
| LiPo | Una celda de hasta 50 × 36 × 8 mm, más la salida del cable. | Comprueba el tamaño con la funda. La barrera debe cerrar sin comprimir la celda. |
| USB e interruptor | USB en huecos de 14,5 × 8 mm. Ranura del interruptor de 9 × 3,8 mm. | Presenta los enchufes completos y prueba su profundidad. La ranura del deslizador se dimensionó por referencia. Fija el cuerpo detrás con sus pestañas o un soporte aislante que se adapte al interruptor real. |

El paso entre los postes de las presillas mide **50,4 mm** en el CAD. Si tu placa queda justa por la tolerancia de impresión, subir `clamp_edge_offset` de 3,5 a 4,0 mm da un paso nominal de 51,4 mm y conserva 1,4 mm de mordida. El cargador tiene 0,1 mm de holgura lateral en la posición original. Montarlo 0,7 mm hacia el centro da 0,8 mm respecto a la pared derecha. Presenta el enchufe antes de fijar la placa del cargador.

## Regeneración

Ajusta las cotas en `Dimensions` de `modelo.py`. Con NumPy y Manifold3D 4, ejecuta `python3 modelo.py`. Se comprueban las interferencias, se regeneran los STL y se actualizan las mallas de la vista 3D. Ejecuta `python3 render_montaje.py` con Pillow para regenerar la imagen estática.
