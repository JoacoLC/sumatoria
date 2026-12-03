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
* ~~Stack que crece cada 15 niveles~~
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
* Optimizar tiempos de carga de la música. Hay dos maneras:

  * Aprender a usar su\_render de sointu con multithreading
  * Usar su\_run\_vm (ost.asm, línea 196) con multithreading
  * Portear la música a formato .xm y el engine de música a libxm
* Optimización de RAM (probablemente mejore al mismo tiempo que los tiempos de carga de la música, aunque cambiar el modo de color a 8bit palettized tampoco vendría mal)
* Soporte para mando
* Tutorial
* Indicador de cuántos puntos hiciste debajo del contador de puntuación
* Números que salen disparados indicando el multiplicador de combos
* Comprobar que el sistema de puntuación esté funcionando bien (todo da la cantidad de puntos que debería)
* Opciones de video

  * Vsync
  * Resolución
  * Pantalla completa
* Opciones de audio

  * Números más legibles de volumen
  * Tamaño de buffer
  * Sample rate
* Opciones de idioma

  * Inglés
  * Español
  * Francés
  * Portugués
  * Alemán
* Pantalla de título más bonita
* Fondo piola
* Solucionar bug por el cual no cargan los gráficos en PCs más viejas (hay que cargar a cada cacho de 32x32 de la spritesheet como una textura distinta)
* Optimizar input lag en PC de la Casita
* Render batching
* Optimización de tamaño
* Resolución adaptativa (basada en la resolución de la computadora) y mipmaps
* Multijugador



###### RELEASE 1.0



* Build de 32 bits



###### RELEASE 1.1



* Build para Android



###### RELEASE 1.2



* Build para Linux



##### OPTIMIZACIÓN DE TAMAÑO



Presupuesto de tamaño para sprites	 	8KB

Presupuesto de tamaño para música		8KB

Presupuesto de tamaño para código		16KB

\----------------------------------------------------

Presupuesto de tamaño total 			32KB



*(Los números a continuación son aproximados)*

* Spritesheet 				agrega 	8KB
* Animación de explosión 			agrega 	2KB
* Lodepng 				agrega 	100KB (gran parte debe ser la librería estándar de C, probar sacando eso primero)
* Opciones de control 			agrega 	1KB
* Archivo de recursos sumatoria.rc 	agrega 	4KB
* ~~-DLODEPNG\_NO\_COMPILE\_ZLIB 		quita 	8KB~~ (la imagen no carga sin esto)
* Cambiar la rotación por flippeo 	quita	1KB
* \-DLODEPNG\_NO\_COMPILE\_ENCODER 		quita 	17KB
* \-DLODEPNG\_NO\_COMPILE\_ERROR\_TEXT 	quita 	7KB



##### OPTIMIZACIÓN DE RAM



Presupuesto de RAM para código 			32KB

Presupuesto de RAM para gráficos		8MB

Presupuesto de RAM para efectos de sonido	1MB

Presupuesto de RAM para música			1MB

RAM usada por Windows para crear una ventana	1MB

\--------------------------------------------------------

Presupuesto de RAM total			11.032MB 



*(Los números a continuación son aproximados)*

* Música en Sointu 			agrega 	80MB (se van sumando progresivamente durante el runtime)
* Gráficos 				agrega 	13MB



~~TERMINADO PARA EL 28/11 O ANTES~~

