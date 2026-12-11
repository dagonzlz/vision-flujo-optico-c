# Proyección de cámara y flujo óptico geométrico en C

Demostración de portafolio basada en el trabajo de **Visión por Computador (IE-0449)** de la Universidad de Costa Rica. Esta versión independiente reproduce la idea del proyecto con una interfaz y un ejemplo propios.

El programa aplica dos rotaciones y traslaciones sucesivas a un punto de un objeto rígido ante una cámara monocular fija. Usa un modelo de cámara pinhole para proyectar el punto antes y después del movimiento y calcular su desplazamiento aparente. Las rotaciones se aplican en el orden X, Y, Z y el centro de rotación se actualiza tras el primer movimiento. A partir de una pose y movimientos dados, el programa calcula el desplazamiento de un punto. La entrada consiste en coordenadas y ángulos.

## Compilar y ejecutar

```sh
gcc -std=c17 -O2 -Wall -Wextra -Wpedantic main.c -lm -o flujo
./flujo ejemplo.txt
```

La entrada contiene, en orden, la distancia focal, el centro de rotación inicial, el punto 3D inicial y dos pares de rotación y traslación. Cada vector tiene tres componentes. Las longitudes están en centímetros y los ángulos en grados.

El ejemplo sintético rota el punto 90° alrededor de Z y aplica dos traslaciones. La proyección pasa de `(0.400000, 0.000000)` a `(0.200000, 0.600000)`, con un desplazamiento de `(-0.200000, 0.600000)` cm.
