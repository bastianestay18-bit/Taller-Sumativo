#include <stdio.h>
#include <stdlib.h>

// ─── ESTRUCTURA DEL NODO ───────────────────────────────────────────────────
// Cada nodo del árbol AVL guarda su valor, su altura actual,
// y punteros a sus hijos izquierdo y derecho.
typedef struct Nodo {
    int dato;
    int altura;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

// ─── FUNCIONES AUXILIARES ──────────────────────────────────────────────────

// Retorna la altura de un nodo. Si es NULL (no existe), retorna 0.
int altura(Nodo *n) {
    return n ? n->altura : 0;
}

// Retorna el mayor entre dos números (para calcular altura del árbol)
int max(int a, int b) {
    return a > b ? a : b;
}

// Calcula el Factor de Balance: altura izq - altura der
// Si FB > 1 o FB < -1, hay que rotar
int fb(Nodo *n) {
    return n ? altura(n->izq) - altura(n->der) : 0;
}

// Crea un nuevo nodo con el valor dado
// Altura inicial = 1 (un nodo solo cuenta como nivel 1)
Nodo *nuevo(int v) {
    Nodo *n = malloc(sizeof(Nodo));
    n->dato    = v;
    n->altura  = 1;
    n->izq     = NULL;
    n->der     = NULL;
    return n;
}

// Recalcula la altura de un nodo basándose en sus hijos
void actualizar(Nodo *n) {
    n->altura = 1 + max(altura(n->izq), altura(n->der));
}

// ─── ROTACIONES ────────────────────────────────────────────────────────────

// Rotación simple hacia la DERECHA (caso LL: hijo izq sobrecargado a la izq)
//
//     y                x
//    / \              / \
//   x   T3    →    T1    y
//  / \                  / \
// T1  T2              T2   T3
//
Nodo *rot_der(Nodo *y) {
    Nodo *x = y->izq;   // x sube a ser la nueva raíz
    Nodo *T = x->der;   // T2 se reubica
    x->der = y;         // y baja a la derecha de x
    y->izq = T;         // T2 pasa a ser hijo izq de y
    actualizar(y);      // actualizar altura de y primero (está abajo)
    actualizar(x);      // luego actualizar x (está arriba)
    return x;           // x es la nueva raíz del subárbol
}

// Rotación simple hacia la IZQUIERDA (caso RR: hijo der sobrecargado a la der)
//
//   x                  y
//  / \                / \
// T1   y     →       x   T3
//     / \           / \
//    T2  T3        T1  T2
//
Nodo *rot_izq(Nodo *x) {
    Nodo *y = x->der;   // y sube a ser la nueva raíz
    Nodo *T = y->izq;   // T2 se reubica
    y->izq = x;         // x baja a la izquierda de y
    x->der = T;         // T2 pasa a ser hijo der de x
    actualizar(x);
    actualizar(y);
    return y;
}

// ─── INSERCIÓN AVL ─────────────────────────────────────────────────────────

// Inserta un valor en el árbol AVL y lo rebalancea si es necesario.
// Es una función RECURSIVA: baja hasta encontrar el lugar correcto,
// luego al subir verifica y aplica rotaciones.
Nodo *insertar(Nodo *r, int v) {

    // PASO 1: Inserción normal de árbol binario de búsqueda
    if (!r) return nuevo(v);          // lugar vacío → crear nodo aquí
    if (v < r->dato)                  // valor menor → bajar por izquierda
        r->izq = insertar(r->izq, v);
    else if (v > r->dato)             // valor mayor → bajar por derecha
        r->der = insertar(r->der, v);
    else
        return r;                     // valor duplicado → no insertar

    // PASO 2: Actualizar altura al subir de la recursión
    actualizar(r);

    // PASO 3: Calcular Factor de Balance
    int f = fb(r);

    // PASO 4: Aplicar rotación según el caso de desequilibrio

    // Caso LL: subárbol izquierdo sobrecargado a la izquierda
    if (f > 1 && v < r->izq->dato)
        return rot_der(r);

    // Caso RR: subárbol derecho sobrecargado a la derecha
    if (f < -1 && v > r->der->dato)
        return rot_izq(r);

    // Caso LR: subárbol izquierdo sobrecargado a la derecha
    // → primero rotar el hijo izq a la izquierda, luego rotar r a la derecha
    if (f > 1 && v > r->izq->dato) {
        r->izq = rot_izq(r->izq);
        return rot_der(r);
    }

    // Caso RL: subárbol derecho sobrecargado a la izquierda
    // → primero rotar el hijo der a la derecha, luego rotar r a la izquierda
    if (f < -1 && v < r->der->dato) {
        r->der = rot_der(r->der);
        return rot_izq(r);
    }

    // Sin desequilibrio → retornar el nodo sin cambios
    return r;
}

// ─── RECORRIDOS ────────────────────────────────────────────────────────────

// Recorrido INORDEN: izq → raíz → der
// En un ABB el inorden siempre da los valores en orden ascendente
void inorden(Nodo *r) {
    if (!r) return;
    inorden(r->izq);
    printf("  %d (FB:%+d)\n", r->dato, fb(r));
    inorden(r->der);
}

// Recorrido PREORDEN: raíz → izq → der
// Útil para ver la estructura jerárquica del árbol
void preorden(Nodo *r) {
    if (!r) return;
    printf("  %d (FB:%+d)\n", r->dato, fb(r));
    preorden(r->izq);
    preorden(r->der);
}

// ─── MAIN ──────────────────────────────────────────────────────────────────
int main() {

    // Prioridades del enunciado: 10, 20, 5, 4, 15, 25
    int prioridades[] = {10, 20, 5, 4, 15, 25};
    int n = 6;

    Nodo *raiz = NULL;  // árbol vacío al inicio

    printf("=== ARBOL AVL - Control de Acceso por Prioridad ===\n\n");
    printf("Insertando valores: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", prioridades[i]);
        raiz = insertar(raiz, prioridades[i]);
        // IMPORTANTE: insertar() retorna la raíz actualizada
        // (puede cambiar si hubo rotación en la raíz)
    }

    printf("\n\n--- Recorrido INORDEN (orden ascendente) ---\n");
    inorden(raiz);

    printf("\n--- Recorrido PREORDEN (estructura del arbol) ---\n");
    preorden(raiz);

    printf("\nRaiz del arbol: %d (FB:%+d)\n", raiz->dato, fb(raiz));
    printf("Altura total del arbol: %d\n", raiz->altura);

    return 0;
}
