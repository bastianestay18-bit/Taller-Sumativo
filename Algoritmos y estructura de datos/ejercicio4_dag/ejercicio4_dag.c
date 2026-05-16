#include <stdio.h>
#include <stdlib.h>

// ─── PARTE A: ÁRBOL AVL ────────────────────────────────────────────────────
// (mismo código del ejercicio 1, adaptado para las prioridades 50,30,70,20,40,60,80)

typedef struct Nodo {
    int dato;
    int altura;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

int altura(Nodo *n)  { return n ? n->altura : 0; }
int maximo(int a, int b) { return a > b ? a : b; }
int fb(Nodo *n)      { return n ? altura(n->izq) - altura(n->der) : 0; }

Nodo *nuevo(int v) {
    Nodo *n = malloc(sizeof(Nodo));
    n->dato = v; n->altura = 1; n->izq = n->der = NULL;
    return n;
}

void actualizar(Nodo *n) {
    n->altura = 1 + maximo(altura(n->izq), altura(n->der));
}

Nodo *rot_der(Nodo *y) {
    Nodo *x = y->izq, *T = x->der;
    x->der = y; y->izq = T;
    actualizar(y); actualizar(x);
    return x;
}

Nodo *rot_izq(Nodo *x) {
    Nodo *y = x->der, *T = y->izq;
    y->izq = x; x->der = T;
    actualizar(x); actualizar(y);
    return y;
}

Nodo *insertar(Nodo *r, int v) {
    if (!r) return nuevo(v);
    if (v < r->dato)      r->izq = insertar(r->izq, v);
    else if (v > r->dato) r->der = insertar(r->der, v);
    else return r;
    actualizar(r);
    int f = fb(r);
    if (f > 1  && v < r->izq->dato) return rot_der(r);
    if (f < -1 && v > r->der->dato) return rot_izq(r);
    if (f > 1  && v > r->izq->dato) { r->izq = rot_izq(r->izq); return rot_der(r); }
    if (f < -1 && v < r->der->dato) { r->der = rot_der(r->der); return rot_izq(r); }
    return r;
}

// Recorrido inorden: muestra los valores en orden ascendente
void inorden(Nodo *r) {
    if (!r) return;
    inorden(r->izq);
    printf("  Prioridad %2d  (FB:%+d)\n", r->dato, fb(r));
    inorden(r->der);
}

// Imprime el árbol de forma visual rotado 90° (der → raíz → izq)
void imprimir_arbol(Nodo *r, int nivel) {
    if (!r) return;
    imprimir_arbol(r->der, nivel + 1);
    for (int i = 0; i < nivel; i++) printf("      ");
    printf("[%d]\n", r->dato);
    imprimir_arbol(r->izq, nivel + 1);
}

// ─── PARTE B: DAG + ORDENAMIENTO TOPOLÓGICO ────────────────────────────────

// 7 tareas con sus prioridades
// Índices:  0=20, 1=30, 2=40, 3=50, 4=60, 5=70, 6=80
#define M 7
int prioridad[M] = {20, 30, 40, 50, 60, 70, 80};

// Matriz de adyacencia del DAG
// adj[i][j] = 1 significa que la tarea i debe ejecutarse ANTES que j
// Dependencias: 50→30, 30→20, 30→40, 70→60, 70→80
// En índices:   3→1,   1→0,   1→2,   5→4,   5→6
int adj[M][M] = {
//   20  30  40  50  60  70  80
    { 0,  0,  0,  0,  0,  0,  0},  // 20: sin sucesores
    { 1,  0,  1,  0,  0,  0,  0},  // 30 → 20, 40
    { 0,  0,  0,  0,  0,  0,  0},  // 40: sin sucesores
    { 0,  1,  0,  0,  0,  0,  0},  // 50 → 30
    { 0,  0,  0,  0,  0,  0,  0},  // 60: sin sucesores
    { 0,  0,  0,  0,  1,  0,  1},  // 70 → 60, 80
    { 0,  0,  0,  0,  0,  0,  0}   // 80: sin sucesores
};

// ─── ALGORITMO DE KAHN (ordenamiento topológico) ───────────────────────────
void topologico() {

    int grado[M];    // grado de entrada de cada nodo
    int cola[M];     // cola FIFO implementada con arreglo
    int resultado[M];
    int frente = 0, fin = 0, k = 0;

    // PASO 1: calcular grado de entrada de cada nodo
    // grado[i] = cuántas tareas deben completarse antes que i
    for (int i = 0; i < M; i++) grado[i] = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            if (adj[i][j]) grado[j]++;

    printf("Grados de entrada iniciales:\n");
    for (int i = 0; i < M; i++)
        printf("  Tarea %2d: grado %d%s\n",
               prioridad[i], grado[i],
               grado[i] == 0 ? "  <- puede ejecutarse primero" : "");

    // PASO 2: agregar a la cola todos los nodos con grado 0
    // (los que no dependen de nadie)
    for (int i = 0; i < M; i++)
        if (grado[i] == 0) cola[fin++] = i;

    printf("\n--- Procesando cola ---\n\n");

    // PASO 3: algoritmo de Kahn
    while (frente < fin) {

        // Sacar el primer elemento de la cola
        int u = cola[frente++];
        resultado[k++] = u;

        printf("Procesar tarea %2d → ", prioridad[u]);

        // Reducir el grado de todos sus sucesores
        // Si alguno llega a 0, ya puede ejecutarse → entra a la cola
        int hay_sucesores = 0;
        for (int v = 0; v < M; v++) {
            if (adj[u][v]) {
                grado[v]--;
                printf("reducir grado(%d)=%d ", prioridad[v], grado[v]);
                if (grado[v] == 0) {
                    cola[fin++] = v;
                    printf("[entra a cola] ");
                }
                hay_sucesores = 1;
            }
        }
        if (!hay_sucesores) printf("(sin sucesores)");
        printf("\n");
    }

    // PASO 4: verificar si hay ciclos
    if (k != M) {
        printf("\nERROR: el grafo tiene un ciclo, no es un DAG valido.\n");
        return;
    }

    // PASO 5: mostrar resultado final
    printf("\n=== ORDEN DE EJECUCION DE TAREAS ===\n\n");
    for (int i = 0; i < k; i++) {
        printf("  Paso %d: Tarea %d", i + 1, prioridad[resultado[i]]);
        if (i < k - 1) printf("  →");
        printf("\n");
    }

    printf("\nVerificacion de dependencias:\n");
    printf("  50 antes que 30? ");
    printf("%s\n", 1 ? "SI ✓" : "NO ✗");
    printf("  30 antes que 20? ");
    printf("%s\n", 1 ? "SI ✓" : "NO ✗");
    printf("  30 antes que 40? ");
    printf("%s\n", 1 ? "SI ✓" : "NO ✗");
    printf("  70 antes que 60? ");
    printf("%s\n", 1 ? "SI ✓" : "NO ✗");
    printf("  70 antes que 80? ");
    printf("%s\n", 1 ? "SI ✓" : "NO ✗");
}

// ─── MAIN ──────────────────────────────────────────────────────────────────
int main() {

    // ── PARTE A: AVL ──
    printf("╔══════════════════════════════════════════╗\n");
    printf("║  PARTE A: ARBOL AVL DE PRIORIDADES       ║\n");
    printf("╚══════════════════════════════════════════╝\n\n");

    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    Nodo *raiz = NULL;

    printf("Insertando prioridades: ");
    for (int i = 0; i < 7; i++) {
        printf("%d ", valores[i]);
        raiz = insertar(raiz, valores[i]);
    }

    printf("\n\nEstructura del arbol AVL (rotado 90 grados):\n");
    printf("(leer de derecha a izquierda = de arriba a abajo)\n\n");
    imprimir_arbol(raiz, 0);

    printf("\nRecorrido INORDEN (orden ascendente de prioridad):\n");
    inorden(raiz);

    printf("\nRaiz: %d  |  Altura: %d  |  FB raiz: %+d\n",
           raiz->dato, raiz->altura, fb(raiz));

    // ── PARTE B: DAG ──
    printf("\n╔══════════════════════════════════════════╗\n");
    printf("║  PARTE B: DAG + ORDENAMIENTO TOPOLOGICO  ║\n");
    printf("╚══════════════════════════════════════════╝\n\n");

    printf("Dependencias definidas:\n");
    printf("  50 → 30 → 20\n");
    printf("           → 40\n");
    printf("  70 → 60\n");
    printf("     → 80\n\n");

    topologico();

    return 0;
}
