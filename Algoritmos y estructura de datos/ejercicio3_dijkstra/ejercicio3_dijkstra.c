#include <stdio.h>

// ─── CONFIGURACIÓN ─────────────────────────────────────────────────────────
#define N 6      // número de estaciones (E0 a E5)
#define INF 9999 // representa "sin conexión" o "distancia infinita"

// ─── MATRIZ DE DISTANCIAS ──────────────────────────────────────────────────
// Distancias en kilómetros entre estaciones de tren.
// 0 = sin conexión directa entre esas dos estaciones.
// La matriz es simétrica (grafo no dirigido).
//
//      E0  E1  E2  E3  E4  E5
int grafo[N][N] = {
    {0,  10,  0,  0,  0,  5},   // E0
    {10,  0,  7,  0,  0,  3},   // E1
    {0,   7,  0,  6,  0,  0},   // E2
    {0,   0,  6,  0,  4,  0},   // E3
    {0,   0,  0,  4,  0,  8},   // E4
    {5,   3,  0,  0,  8,  0}    // E5
};

// ─── ALGORITMO DE DIJKSTRA ─────────────────────────────────────────────────
void dijkstra(int origen) {

    // dist[v]      = distancia mínima conocida desde origen hasta v
    // visitado[v]  = si ya procesamos v (su distancia ya es definitiva)
    // anterior[v]  = nodo anterior en la ruta más corta hacia v
    int dist[N], visitado[N], anterior[N];

    // Inicializar: todo en infinito, nada visitado, sin anterior
    for (int i = 0; i < N; i++) {
        dist[i]     = INF;
        visitado[i] = 0;
        anterior[i] = -1;
    }

    // La distancia desde el origen a sí mismo es 0
    dist[origen] = 0;

    // Imprimir matriz
    printf("=== ALGORITMO DE DIJKSTRA - Red de Estaciones ===\n\n");
    printf("Matriz de distancias entre estaciones:\n");
    printf("      E0   E1   E2   E3   E4   E5\n");
    for (int i = 0; i < N; i++) {
        printf("E%d [ ", i);
        for (int j = 0; j < N; j++)
            printf("%2d   ", grafo[i][j]);
        printf("]\n");
    }
    printf("\nOrigen: E%d\n\n", origen);
    printf("--- Distancias iniciales ---\n");
    printf("E0=0, E1=INF, E2=INF, E3=INF, E4=INF, E5=INF\n\n");
    printf("--- Procesando nodos ---\n\n");

    // ── Ciclo principal: se repite N veces (una por cada nodo) ──
    for (int iter = 0; iter < N; iter++) {

        // PASO A: encontrar el nodo no visitado con menor dist[]
        // Este nodo tiene su distancia definitiva (no puede mejorar)
        int u = -1;
        for (int v = 0; v < N; v++)
            if (!visitado[v] && (u == -1 || dist[v] < dist[u]))
                u = v;

        // Marcar u como visitado (su distancia ya es la mínima posible)
        visitado[u] = 1;

        printf("Iteracion %d: visitar E%d (dist=%d km)\n", iter+1, u, dist[u]);

        // PASO B: relajación de aristas
        // Para cada vecino v de u, preguntamos:
        // ¿Es más corto llegar a v pasando por u que lo que teníamos?
        int actualizo = 0;
        for (int v = 0; v < N; v++) {
            if (grafo[u][v] &&                          // existe conexión
                !visitado[v] &&                         // v no visitado
                dist[u] + grafo[u][v] < dist[v]) {     // nueva ruta es mejor

                dist[v]     = dist[u] + grafo[u][v];   // actualizar distancia
                anterior[v] = u;                        // guardar de dónde venimos
                printf("  E%d actualizado: %d km (via E%d)\n", v, dist[v], u);
                actualizo = 1;
            }
        }
        if (!actualizo)
            printf("  (sin actualizaciones)\n");
        printf("\n");
    }

    // ── Mostrar resultado final ──
    printf("=== RESULTADO FINAL ===\n");
    printf("Distancias minimas desde E%d:\n\n", origen);
    printf("Destino  Distancia  Ruta\n");
    printf("─────────────────────────────────\n");

    for (int i = 0; i < N; i++) {
        printf("E%d       %3d km    ", i, dist[i]);

        // Reconstruir la ruta recorriendo el arreglo anterior[]
        // desde el destino hacia el origen, guardando en un stack
        int ruta[N], tope = 0, actual = i;
        while (actual != -1) {
            ruta[tope++] = actual;
            actual = anterior[actual];
        }
        // Imprimir la ruta al revés (del origen al destino)
        for (int j = tope - 1; j >= 0; j--) {
            printf("E%d", ruta[j]);
            if (j > 0) printf(" -> ");
        }
        printf("\n");
    }
    printf("─────────────────────────────────\n");
}

// ─── MAIN ──────────────────────────────────────────────────────────────────
int main() {
    dijkstra(0); // calcular rutas más cortas desde E0
    return 0;
}
