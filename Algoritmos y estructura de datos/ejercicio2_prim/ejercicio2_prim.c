#include <stdio.h>

// ─── CONFIGURACIÓN ─────────────────────────────────────────────────────────
#define N 6      // número de centros logísticos (C0 a C5)
#define INF 9999 // representa "sin conexión" o "distancia infinita"

// ─── MATRIZ DE COSTOS ──────────────────────────────────────────────────────
// Representa los costos (en horas) entre centros logísticos.
// 0 = sin conexión directa entre esos dos centros.
// La matriz es simétrica (grafo no dirigido).
//
//      C0  C1  C2  C3  C4  C5
int grafo[N][N] = {
    {0,  4,  0,  0,  0,  2},   // C0
    {4,  0,  8,  0,  0,  5},   // C1
    {0,  8,  0,  7,  0,  6},   // C2
    {0,  0,  7,  0,  9,  0},   // C3
    {0,  0,  0,  9,  0,  3},   // C4
    {2,  5,  6,  0,  3,  0}    // C5
};

// ─── ALGORITMO DE PRIM ─────────────────────────────────────────────────────
void prim() {

    // clave[v]  = menor costo conocido para conectar v al árbol MST
    // padre[v]  = nodo desde donde se conecta v al árbol
    // visitado[v] = si v ya fue agregado al MST
    int clave[N], padre[N], visitado[N];

    // Inicializar: todo en infinito, nada visitado, sin padre
    for (int i = 0; i < N; i++) {
        clave[i]    = INF;
        padre[i]    = -1;
        visitado[i] = 0;
    }

    // Partimos desde C0: su costo para entrar al árbol es 0
    clave[0] = 0;

    printf("=== ALGORITMO DE PRIM - Red Logistica ===\n\n");
    printf("Matriz de costos entre centros:\n");
    printf("     C0  C1  C2  C3  C4  C5\n");
    for (int i = 0; i < N; i++) {
        printf("C%d [ ", i);
        for (int j = 0; j < N; j++)
            printf("%2d  ", grafo[i][j]);
        printf("]\n");
    }
    printf("\n");

    // ── Ciclo principal: se repite N veces (una por cada nodo) ──
    printf("--- Construccion del MST paso a paso ---\n\n");

    for (int iter = 0; iter < N; iter++) {

        // PASO A: encontrar el nodo no visitado con menor clave[]
        // (es decir, el más barato de agregar al árbol)
        int u = -1;
        for (int v = 0; v < N; v++)
            if (!visitado[v] && (u == -1 || clave[v] < clave[u]))
                u = v;

        // Marcar u como parte del MST
        visitado[u] = 1;

        // Mostrar qué arista se eligió en este paso
        if (padre[u] != -1)
            printf("Paso %d: C%d --> C%d  (costo: %d horas)\n",
                   iter, padre[u], u, grafo[padre[u]][u]);
        else
            printf("Paso %d: C%d  <-- nodo inicial\n", iter, u);

        // PASO B: actualizar claves de los vecinos de u
        // Si encontramos una conexión más barata hacia v, la guardamos
        for (int v = 0; v < N; v++) {
            // Condiciones para actualizar:
            // 1. Que exista conexión entre u y v (grafo[u][v] != 0)
            // 2. Que v no esté ya en el MST
            // 3. Que el costo sea menor al registrado en clave[v]
            if (grafo[u][v] && !visitado[v] && grafo[u][v] < clave[v]) {
                clave[v]  = grafo[u][v];
                padre[v]  = u;
            }
        }
    }

    // ── Mostrar resultado final ──
    int total = 0;
    printf("\n=== MST FINAL ===\n");
    printf("Arista          Costo\n");
    printf("─────────────────────\n");
    for (int i = 1; i < N; i++) {
        printf("C%d -- C%d        %d horas\n", padre[i], i, grafo[padre[i]][i]);
        total += grafo[padre[i]][i];
    }
    printf("─────────────────────\n");
    printf("Costo total MST: %d horas\n", total);
}

// ─── MAIN ──────────────────────────────────────────────────────────────────
int main() {
    prim();
    return 0;
}
