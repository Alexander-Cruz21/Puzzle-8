# Puzzle-8
Proyecto tercer semestre de estructura de datos y programacion


PROYECTO FINAL
8-PUZZLE
Programación II y Estructura de Datos






Alexander De la Cruz Solís
Gael Emmanuel Díaz García
ISC 3C
Eduardo Serna Pérez
8 de Diciembre de 2026




 
1.RESUMEN DESCRIPTIVO
El presente proyecto consiste en el desarrollo del juego clásico 8-Puzzle en lenguaje C++ aplicando los principios de la Programación Orientada a Objetos, estructuras de datos avanzadas y el algoritmo de búsqueda informada A* (A-Star). El sistema ofrece tanto un modo manual, donde el jugador desplaza las piezas libremente, como un modo automático/inteligente capaz de encontrar y mostrar la ruta óptima de solución empleando las heurísticas de Distancia de Manhattan o Distancia de Hamming, además de contar con registro persistente de puntajes en archivo e interfaz gráfica.

2.
•	FORTALEZAS: 
Es código es facil de leer, nos parece muy intuitivo, pues usamos nombres de variables y métodos muy explicitos y es fácil de comprender que hace cada cosa, aunado a que todo el proyecto esta seccionado estrategicamente, con el proposito de modularizar clases y funciones importantes. Ademas la interfaz es un tanto sobria, no es nada invasiva, facil, rapido y divertido de jugar, no necesita nada más que los recuadros inmdispensables y no elementos gráficos que aporten distracción al juego.

•	DEBILIDADES:
Algunas secciones de código, por ejemplo la función “mezclar()” tiene que recibir un entero, el número de movimientos para generar un tablero aleatorio, depende ese entero para genrarlo y no automaticamente. Asimismo, existen áreas de oportunidad para ampliar las opciones visuales y animaciones en la transición de piezas durante la ejecución paso a paso.

 3.Temas Investigados para la realización del proyecto
Para diseñar, estructurar e implementar correctamente cada módulo del sistema 8-Puzzle fue necesario investigar y aplicar los siguientes fundamentos teóricos y técnicos:

Algoritmo de búsqueda informada A* (A-Star): Estudio de la función de evaluación f(n) = g(n) + h(n), donde g(n) representa el costo acumulado en movimientos desde el estado inicial y h(n) estima la distancia restante hacia la meta. Se investigó el uso de colas de prioridad para expandir siempre el estado más prometedor, el control de nodos visitados y la reconstrucción del camino de regreso desde el estado objetivo hasta el inicial.

Funciones heurísticas (Distancia de Manhattan y Distancia de Hamming): Comparación formal entre la heurística de piezas mal colocadas (Hamming) y la suma de distancias verticales y horizontales de cada ficha respecto a su posición meta (Manhattan). Se analizó su admisibilidad, consistencia e impacto directo en la reducción del árbol de búsqueda.

Resolubilidad y serialización del 8-Puzzle: Investigación del criterio matemático basado en la paridad del número de inversiones para validar si una configuración generada aleatoriamente tiene solución antes de iniciar la partida o la búsqueda. También se estudió la serialización de matrices para comparar estados de manera eficiente y evitar ciclos.

Estructuras de datos de la STL en C++: Uso de contenedores estándar como std::vector para el almacenamiento de tableros, listas de sucesores y rutas de solución, colas de prioridad para la frontera de exploración de A* y estructuras personalizadas (structs) para modelar nodos y registros de puntajes.

Programación Orientada a Objetos (POO) y modularización en C++: Diseño de clases especializadas (Matriz, Tablero, Heuristica, clase de resolución y motor de juego), sobrecarga de operadores (operator==) para comparar configuraciones del tablero y uso de directivas #pragma once para prevenir errores de inclusión múltiple entre archivos de cabecera (.hpp).

Manejo de archivos en C++: Lectura y escritura de archivos mediante flujos para almacenar de forma persistente los puntajes asociados al nombre del jugador (puntajes.hpp) y desplegarlos posteriormente en la pantalla de puntajes.

Interfaz gráfica y motor de juego: Gestión de ventanas, bucle principal de eventos, botones interactivos, menús de selección de modo (manual y automático con elección de heurística) y actualización visual del tablero.

Control de versiones colaborativo con Git y GitHub: Flujo de trabajo en equipo utilizando ramas independientes (main, claseTablero, heuristica, Algoritmo-A y graficos), registro de commits atómicos, sincronización de cambios e integración mediante merges.

4. Bitácora de Trabajo
4.1 Resumen de Actividades por Integrante
A continuación se presenta la bitácora consolidada de las actividades realizadas por cada integrante del equipo y el tiempo invertido, elaborada directamente a partir del historial de contribuciones en el repositorio de GitHub:

Integrante	Actividades Realizadas	Tiempo (días)
Alexander De la Cruz Solís	Creación del repositorio en GitHub (Initial commit), integración de librerías base, implementación de la clase Matriz, merge inicial, constructor de la clase Tablero y programación de la lógica de movimiento de piezas.	1 día (19 nov)
Gael Emmanuel Díaz García	Sobrecarga del operador de igualdad (operator==) para comparar estados del tablero e implementación del método mezclar() para generar configuraciones aleatorias.	1 día (19 nov)
Gael Emmanuel Díaz García	Implementación de los métodos de serialización y verificación de resolubilidad (resoluble) dentro de la clase Tablero.	1 día (25 nov)
Gael Emmanuel Díaz García	Diseño e implementación de la clase Heuristica (versión 1) para el cálculo del costo estimado hacia el estado meta.	1 día (4 dic)
Alexander De la Cruz Solís	Incorporación de la librería vector, definición de estructuras auxiliares (structs), inicio de la clase de resolución y corrección de errores de compilación agregando #pragma once.	1 día (6 dic)
Gael Emmanuel Díaz García	Finalización del algoritmo de búsqueda A* y programación de la reconstrucción del camino de regreso para obtener la secuencia óptima de solución.	1 día (6 dic)
Alexander De la Cruz Solís	Creación de puntajes.hpp para guardar puntajes con nombre en archivo, desarrollo de la interfaz gráfica (botón principal, menú, pantalla de puntajes), integración de modos manual y automático (Manhattan o Hamming) y corrección de errores visuales.	1 día (7 dic)
Gael Emmanuel Díaz García	Programación e integración del motor de juego para coordinar la lógica del tablero, los eventos y el flujo de ejecución.	1 día (7 dic)
Alexander De la Cruz Solís	Integración final del proyecto en el archivo Main y pruebas generales de funcionamiento.	1 día (8 dic)
4.2 Registro Completo de Commits en GitHub
En la siguiente tabla se documenta el historial cronológico completo de los 29 commits registrados a lo largo de todas las ramas del repositorio (main, claseTablero, heuristica, Algoritmo-A y graficos):
Fecha	Hash	Rama	Integrante	Mensaje del Commit
19 nov 2026	d369cd4	main	Alexander De la Cruz Solís	Initial commit
19 nov 2026	fee86da	main	Alexander De la Cruz Solís	Clase matriz
19 nov 2026	337ba25	main	Alexander De la Cruz Solís	merge inicial
19 nov 2026	7c2d985	main	Alexander De la Cruz Solís	Librerias
19 nov 2026	5afe79f	main	Alexander De la Cruz Solís	Constructor tablero
19 nov 2026	de95841	main	Alexander De la Cruz Solís	Constructor tablero
19 nov 2026	79735ff	main	Gael Emmanuel Díaz García	operator==
19 nov 2026	b4fd6dd	main	Alexander De la Cruz Solís	Movimiento piezas
19 nov 2026	05f2ae8	main	Alexander De la Cruz Solís	Movimiento piezas
19 nov 2026	644688e	main	Gael Emmanuel Díaz García	mezclar
25 nov 2026	b159665	main	Gael Emmanuel Díaz García	serializar y resoluble clase Tablero
04 dic 2026	92748b2	heuristica	Gael Emmanuel Díaz García	clase Heuristica version1
06 dic 2026	8aef369	claseTablero	Alexander De la Cruz Solís	Añadi libreria de vector
06 dic 2026	58894ad	heuristica / Algoritmo-A	Alexander De la Cruz Solís	Añadi libreria de vector
06 dic 2026	b163aa1	heuristica / Algoritmo-A	Alexander De la Cruz Solís	structs
06 dic 2026	aa6bee7	Algoritmo-A	Alexander De la Cruz Solís	Inicio clase resolucion
06 dic 2026	c36e011	Algoritmo-A	Gael Emmanuel Díaz García	termino de algoritmo A, camino de regreso
06 dic 2026	0eba3ca	Algoritmo-A	Gael Emmanuel Díaz García	termino de algoritmo A, camino de regreso
06 dic 2026	eab73d2	Algoritmo-A	Alexander De la Cruz Solís	Solucionar errores/agregar pragma once
07 dic 2026	bec660b	Algoritmo-A / graficos	Alexander De la Cruz Solís	puntajes.hpp/ guardar archivo de puntajes con nombre
07 dic 2026	1332592	Algoritmo-A / graficos	Alexander De la Cruz Solís	Se agrego el boton principal
07 dic 2026	43e5925	Algoritmo-A / graficos	Alexander De la Cruz Solís	Se agrego el boton principal
07 dic 2026	e5016fa	graficos	Gael Emmanuel Díaz García	motor de juego
07 dic 2026	0825677	graficos	Alexander De la Cruz Solís	menu
07 dic 2026	f914fd8	graficos	Alexander De la Cruz Solís	modo de juego: manual/automatico(Manhattan o Hamming)
07 dic 2026	60d789a	graficos	Alexander De la Cruz Solís	Pantalla de puntaje
07 dic 2026	e88a6fb	graficos	Alexander De la Cruz Solís	Solucion de errores
07 dic 2026	ecb39f2	graficos	Alexander De la Cruz Solís	Seborro un punto de pantallaPuntaje
08 dic 2026	0c5bb22	graficos	Alexander De la Cruz Solís	Main
5. Conclusiones
El desarrollo del proyecto 8-Puzzle nos permitió integrar de manera práctica los conocimientos adquiridos en Programación II y Estructuras de Datos II. En lugar de trabajar con ejercicios aislados, comprobamos cómo la Programación Orientada a Objetos facilita dividir un sistema complejo en módulos claros e independientes —como el manejo del tablero, las heurísticas, el motor de juego y los puntajes—, haciendo que el código resulte más ordenado, legible y sencillo de depurar.
Asimismo, implementar el algoritmo A* junto con las heurísticas de Distancia de Manhattan y Distancia de Hamming nos ayudó a comprender el impacto real que tienen las estructuras de datos y las búsquedas informadas en el rendimiento de un programa: sin una heurística adecuada ni una validación previa de resolubilidad, el árbol de búsqueda crecería de forma exponencial e inmanejable. Finalmente, trabajar de manera colaborativa en GitHub mediante ramas separadas nos brindó experiencia práctica en la organización de un proyecto real en equipo, desde el diseño de la lógica interna hasta la interfaz gráfica y la persistencia de datos en archivos.
6. Bibliografía o Referencias Consultadas
Allegro Developers. (s. f.). Allegro 5 Reference Manual. https://liballeg.org/a5docs/trunk/
DataCamp. (2024). El algoritmo A* (A-Star): Guía completa y tutorial. https://www.datacamp.com/es/tutorial/a-star-algorithm

