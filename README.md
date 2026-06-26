# OpenGL 3D Lighting - Interacción y Diseño de Interfaces

Proyecto avanzado de computación gráfica en 3D que implementa un modelo de **iluminación de Phong** por píxel en tiempo real mediante shaders programados en **GLSL** y C++ con **Qt** y **OpenGL**. La escena presenta una temática interactiva de "discoteca" con personajes modelados en 3D y focos de luz dinámicos.

## 🚀 Características del Proyecto
- **Iluminación de Phong Completa**: Cálculos de iluminación ambiental, difusa y especular implementados directamente en el Fragment Shader (`basicLlumShader.frag`) para obtener una visualización suave y realista de la luz sobre las superficies poligonales.
- **Múltiples Fuentes de Luz**:
  - **Luz General de Escena**: Una luz blanca cenital que ilumina todo el entorno y puede encenderse o apagarse interactivamente.
  - **Cuatro Luces Temáticas (Focos de Discoteca)**: Focos de colores (rojo, verde, azul, amarillo) ubicados en la posición de una bola de discoteca suspendida, que proyectan luz en diferentes direcciones.
- **Modelos 3D Complejos**: Carga y renderizado de modelos geométricos en formato `.obj` (incluyendo a *Patricio* de Bob Esponja, un *Fantasma* de Pacman y una *Bola de Discoteca*).
- **Animaciones e Interacción**:
  - Rotación automática de los personajes y de la bola de discoteca mediante temporizadores.
  - Control interactivo del estado de las luces y rotaciones manuales mediante atajos de teclado.
  - Rotación libre de la cámara alrededor del escenario mediante arrastre con el ratón.

## 🎮 Controles de la Aplicación
- **Rotación de Personajes**: Teclas **`A`** / **`D`** para rotar los personajes en escena en incrementos de 45° en sentido antihorario / horario.
- **Luz de Escena**: Tecla **`E`** para encender o apagar la luz blanca general de la escena.
- **Ciclo de Luces de Colores**: Tecla **`B`** para avanzar cíclicamente por 8 estados diferentes de encendido/apagado de los focos de colores de la bola de discoteca.
- **Rotación Manual de la Bola**: Tecla **`R`** para rotar la bola de discoteca manualmente en 5 grados.
- **Animación Automática (Modo Discoteca)**: Tecla **`S`** para Iniciar/Detener el temporizador de animación automática de la bola de discoteca y las luces (bucle a 100 ms).
- **Control de Cámara**: **Haz clic izquierdo y arrastra** el ratón horizontalmente para rotar la cámara alrededor del centro del escenario.

## 📂 Estructura del Repositorio
- `Exercici-4-2526Q2.pdf`: Enunciado y especificaciones detalladas de la práctica de iluminación.
- `Exercici-4/`:
  - `shaders/`: Contiene los archivos GLSL `basicLlumShader.vert` (Vertex Shader) y `basicLlumShader.frag` (Fragment Shader).
  - `models/`: Modelos 3D en formato OBJ y sus librerías de materiales MTL correspondientes (*Patricio*, *Fantasma*, *DiscoBall*).
  - Código fuente C++ de Qt/OpenGL (`main.cpp`, `MyGLWidget.cpp`, `LL4GLWidget.cpp`, etc.) y archivo de configuración `.pro`.

## 🛠️ Compilación y Ejecución
Este proyecto requiere **Qt SDK** con soporte de OpenGL y drivers de tarjeta gráfica compatibles con OpenGL moderno (versión 3.3 o superior para soporte de shaders GLSL).

1. Abre Qt Creator.
2. Carga el archivo `Exercici-4/Exercici-4.pro`.
3. Compila y ejecuta con `Ctrl+R`.
