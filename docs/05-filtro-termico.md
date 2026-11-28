# Filtro térmico de falso color

La función `aplicarTermico` recibe el gris realzado y los bordes de Sobel después de la dilatación en cruz. El color indica intensidad de imagen. Para medir temperatura se necesita una cámara térmica.

## Kernel de realce

En `aplicarFiltros` se aplica `filter2D` al gris suavizado antes de asignar los colores. El kernel es de 3 × 3. Sus cuatro vecinos directos pesan `-a` y el centro pesa `1 + 4a`. El trackbar **Fuerza del realce** ajusta `a = nivel / 32.0`.

El nivel inicial es 4 y equivale a `a = 0.125`, con este kernel:

```text
     0  -1   0
K = -1  12  -1  / 8
     0  -1   0
```

Los pesos siempre suman `(1 + 4a) − 4a = 1`, así que las zonas uniformes conservan su brillo. En el nivel inicial, el centro pesa 1.5 y cada vecino directo pesa −0.125. En el nivel 0 el kernel deja el gris suavizado tal como está. En el nivel máximo, 32, se usa `a = 1` para acentuar más las transiciones de brillo. La salida conserva el tipo de 8 bits y se limita a 0–255.

## Paleta térmica

Cada píxel realzado se lee con `at<uchar>` y se convierte a BGR con `Vec3b`, como en los recorridos por píxel de clase.

| Intensidad | Transición |
| --- | --- |
| 0 a 85 | Azul a cian |
| 86 a 170 | Cian a amarillo |
| 171 a 255 | Amarillo a rojo |

El factor 3 permite recorrer 255 niveles de un canal a lo largo de cada tramo de 85.

## Contornos con mezcla ponderada

Hasta un valor de borde de 70 se conserva el color de la paleta. Por encima se calcula el peso del gris oscuro con `peso = (borde - 70) / 185.0`. El 185 es la diferencia entre 255 y 70, de modo que el peso llega a 1 en un borde máximo.

En cada canal se calcula `salida = (1 - peso) * color + peso * 30`. Se aplica la misma idea de mezcla ponderada del Ejemplo 6, pero aquí el peso depende de cada píxel. Los bordes moderados conservan parte del color y los más fuertes se acercan al gris oscuro.

Ecualización y Gaussiano preparan las intensidades. El kernel propio realza el contraste local para la paleta manual. Sobel y la morfología se calculan sobre el gris suavizado y aportan los contornos.

Ejecutar `make run`. El efecto aparece abajo a la derecha en el lienzo. ESC cierra el programa.
