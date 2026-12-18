# **SUMATORIA**

### **Un juego arcade de puzzles sobre llegar a cero**

#### **Por Joaquín Labanda**

#### [**CC-BY-NC-SA**](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.en) **2026**



##### OBJETIVOS Y FILOSOFÍA DE DISEÑO

* Reglas inmediatamente simples de entender.
* Profundidad estratégica, viabilidad competitiva al jugar por puntuación.
* Filosofía arcade en el sentido más puro. El jugador promedio (sin experiencia) debería durar \~3min antes de perder, y a la vez tener una experiencia divertida, interesante y significativa.
* Requerimientos mínimos:

  * Windows 98/XP/Vista/7/8/10/11
  * Procesador Pentium (mononúcleo, 32KB L1 cache, 512KB L2 cache) a 66Mhz o mejor
  * 32KB de almacenamiento libre
  * 16MB de RAM
  * Resolución 640x480, tarjeta gráfica con soporte para OpenGL 2.0 o superior
* La obsolescencia es una ilusión



##### TODO

* ~~Piezas que caigan automáticamente~~
* ~~Rotación de piezas (y consecuentes cambios en la detección de colisión)~~
* ~~Curva de dificultad~~
* ~~Mejor detección de suma/resta~~
* ~~Combos~~
* ~~Texto, pantallas de título y game over~~
* ~~Animación de operación~~
* ~~Efectos de sonido~~
* ~~Música~~
* ~~Animación de explosión + efecto de sonido al eliminar un bloque~~
* ~~Cambiar detección de colisión en las rotaciones~~
* ~~Que puedan ocurrir dos operaciones en simultáneo~~
* ~~Mejorar randomización + piece preview~~
* ~~Opciones de control~~
* ~~Guardado de puntuación~~
* ~~Cambiar GetMessage por PeekMessage (de otro modo, se puede stallear el juego machacando cualquier input o moviendo el mouse)~~
* ~~Solucionar bug por el cual no cargan los gráficos en PCs más viejas~~
* ~~Soporte para mando~~

  * ~~Captura de input del mando~~
  * ~~Opciones de control~~
  * ~~Key repeat~~
* ~~Que se use Enter para confirmar en los menúes, en vez de espacio~~
* ~~Opciones de idioma~~

  * ~~Inglés~~
  * ~~Español~~
* ~~Mejorar animación de operación para que no sea tan confusa y medio que rompa todo~~
* ~~Agregar soporte para hasta 4 operaciones simultáneas~~
* Solucionar input lag en PC de la Casita

  * Probar 3 versiones anteriores y ver cuándo apareció el problema
* Opciones de audio

  * Números más legibles de volumen
  * Flechas a los costados de los números, que indiquen como subir y bajar el volumen
  * Opciones para activar y desactivar la música y los efectos directamente
  * Portear la música a formato .xm y el engine de música a libxm
* Opciones de video

  * Vsync
  * Tamaño de la ventana (y consecuentemente, resolución)
* Que se guarden los cambios a las opciones
* Retoques gráficos

  * ~~Fondo piola~~
  * Render batching
  * Pantalla de título más bonita
  * Explosiones hechas de código random
* Tutorial (salteable) al inicio de cada partida
* Números que salen disparados indicando el multiplicador de combos
* Comprobar que el sistema de puntuación esté funcionando bien (todo da la cantidad de puntos que debería)
* Multijugador



###### RETOQUES FINALES PRE-RELEASE

* Reducir el tamaño del búfer de audio a 16ms
* Reducir el espacio de color a 8bit palletized
* Cambiar block\_t de un *struct* a un *uint8\_t*, que indica el tipo de bloque (0, 1, 2, 3, -, borde izq, esquina izq, borde bajo, esquina der, borde der, bloque vacío, nada)

  * El algoritmo de renderizado pasaría a usar ese *uint8\_t* como índice en una lookup table de punteros a metasprites (en la versión gráfica) o chars (en la versión de texto).
  * De este modo, se puede separar más la lógica de renderizado de la lógica del juego, a la vez que se reduce el consumo de memoria (esto es lo menos importante, sería una reducción de menos de 1KB de todas formas).
* Analizar el ejecutable con Cutter para encontrar las principales fuentes de bloat. Otras cosas que posiblemente ayuden:

  * \-nostdlib
  * \-nostdlib++
  * Redefinir funciones de la librería estándar de C como macros a funciones de Windows
  * Redefinir funciones de la librería estándar de C como macros a syscalls
  * Reducir tamaño de lodepng
  * Eliminar lodepng por completo y buscar una solución para los gráficos que no involucre PNGs
* Rediseño visual completo por L



###### RETOQUES POST-RELEASE

* Build para Android
* Build de 32 bits
* Opciones de idioma

  * Francés
  * Portugués
  * Alemán
* Opciones de audio

  * Tamaño del búfer
  * Sample rate
* Build para Linux
* Build para línea de comandos de Windows
* Build para línea de comandos de Linux



##### OPTIMIZACIÓN DE TAMAÑO

*(Los números a continuación son aproximados y sujetos a cambio)*



Presupuesto de tamaño para sprites	 	4KB

Presupuesto de tamaño para música		12KB

Presupuesto de tamaño para código		16KB

\----------------------------------------------------

Presupuesto de tamaño total 			32KB



* Spritesheet 				agrega 	8KB
* Animación de explosión 			agrega 	2KB
* Lodepng 				agrega 	100KB (gran parte debe ser la librería estándar de C, probar sacando eso primero)
* Opciones de control 			agrega 	1KB
* Archivo de recursos sumatoria.rc 	agrega 	4KB
* Chequeo de inputs de mando		agrega  1KB
* Unificar inputs de mando y teclado	agrega	28KB
* Fondo animado			agrega  1KB
* Varios idiomas		 	agregan 2KB
* ~~-DLODEPNG\_NO\_COMPILE\_ZLIB 		quita 	8KB~~ (la imagen no carga sin esto)
* Cambiar la rotación por flippeo 	quita	1KB
* \-DLODEPNG\_NO\_COMPILE\_ENCODER 		quita 	17KB
* \-DLODEPNG\_NO\_COMPILE\_ERROR\_TEXT 	quita 	7KB



##### OPTIMIZACIÓN DE RAM

*(Los números a continuación son aproximados y sujetos a cambio)*



Presupuesto de RAM para código 			32KB

Presupuesto de RAM para gráficos		8MB

Presupuesto de RAM para efectos de sonido	1MB

Presupuesto de RAM para música			1MB

RAM usada por Windows para crear una ventana	1MB

\--------------------------------------------------------

Presupuesto de RAM total			11.032MB



* Música en Sointu 			agrega 	80MB (se van sumando progresivamente durante el runtime)
* Gráficos 				agrega 	13MB



~~TERMINADO PARA EL 28/11 O ANTES~~

