# 💡 Lights Out - Juego en C

Una implementación interactiva por consola del clásico juego de lógica **Lights Out**, desarrollada en **C**.

## 🎮 ¿Cómo se juega?
El objetivo principal es apagar todas las luces del tablero.

Cada vez que elegís una posición (fila y columna):
- Se conmuta el estado de esa celda (enciende/apaga).
- Se conmuta el estado de sus celdas vecinas adyacentes (arriba, abajo, izquierda y derecha).

### 🌟 Características
- **Múltiples dimensiones:** Soporte para tableros de `3x3`, `4x4` y `5x5`.
- **Configuraciones iniciales rotativas:** Ciclo automático de patrones de tablero por cada dimensión para variar cada partida.
- **Interfaz en consola:** Resaltado de luces mediante colores (Amarillo = Encendida, Negro = Apagada).
- **Manejo de entradas y abandono:** Validación de entrada para evitar fallos por datos no numéricos y opción de abandonar ingresando `-1`.
- **Sistema de estadísticas completo:** Registro persistente de partidas ganadas, perdidas, jugadas, total de interacciones y partidas abandonadas por dimensión.

---

## 🛠️ Compilación y Ejecución

El proyecto utiliza la librería `<windows.h>` para la gestión de pausas visuales (`Sleep`), por lo que está diseñado para entornos Windows (MinGW / GCC).

### Compilación con GCC
Abrí la terminal en el directorio del proyecto y ejecutá:

```bash
gcc main.c -o lights_out.exe


Ejecución:
./lights_out.exe