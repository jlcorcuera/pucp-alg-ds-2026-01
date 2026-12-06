#include <iostream>

using namespace std;

// Estructura equivalente a ElementoCola del TAD Cola del curso
struct ElementoCola {
    int codigo;
    char sede;      // 'N' = Norte, 'C' = Centro, 'S' = Sur
    int prioridad;  // 1 a 5, donde 5 es la mayor prioridad
    int hora;       // formato HHMM (24 horas)
};

struct NodoCola {
    ElementoCola elemento;
    NodoCola* siguiente;
};

struct Cola {
    NodoCola* frente;
    NodoCola* fin;
};

void construir(Cola& cola) {
    cola.frente = nullptr;
    cola.fin = nullptr;
}

bool esColaVacia(const Cola& cola) {
    return cola.frente == nullptr;
}

void encolar(Cola& cola, const ElementoCola& elemento) {
    NodoCola* nuevo = new NodoCola;
    nuevo->elemento = elemento;
    nuevo->siguiente = nullptr;
    if (esColaVacia(cola)) {
        cola.frente = nuevo;
    } else {
        cola.fin->siguiente = nuevo;
    }
    cola.fin = nuevo;
}

ElementoCola desencolar(Cola& cola) {
    if (esColaVacia(cola)) {
        return {0, ' ', 0, 0};
    }
    NodoCola* nodoEliminar = cola.frente;
    ElementoCola dato = nodoEliminar->elemento;
    cola.frente = nodoEliminar->siguiente;
    if (cola.frente == nullptr) {
        cola.fin = nullptr;
    }
    delete nodoEliminar;
    return dato;
}

// Reutilizaremos el ElementoCola
struct NodoPila {
    ElementoCola elemento;
    NodoPila* siguiente;
};

struct Pila {
    NodoPila* cima;
};

void construir(Pila& pila) {
    pila.cima = nullptr;
}

bool esPilaVacia(const Pila& pila) {
    return pila.cima == nullptr;
}

void apilar(Pila& pila, const ElementoCola& elemento) {
    NodoPila* nuevo = new NodoPila;
    nuevo->elemento = elemento;
    nuevo->siguiente = pila.cima;
    pila.cima = nuevo;
}

ElementoCola desapilar(Pila& pila) {
    if (esPilaVacia(pila)) {
        return {0, ' ', 0, 0};
    }
    NodoPila* nodoEliminar = pila.cima;
    ElementoCola dato = nodoEliminar->elemento;
    pila.cima = nodoEliminar->siguiente;
    delete nodoEliminar;
    return dato;
}


bool tieneMayorPrioridad(const ElementoCola& a, const ElementoCola& b) {
    if (a.prioridad != b.prioridad) {
        return a.prioridad > b.prioridad;
    }
    if (a.hora != b.hora) {
        return a.hora < b.hora;
    }
    return a.codigo < b.codigo;
}

void despacharConsolidado(Cola& colaNorte, Cola& colaCentro, Cola& colaSur, Pila& pilaDespacho) {
    bool tieneN = !esColaVacia(colaNorte);
    bool tieneC = !esColaVacia(colaCentro);
    bool tieneS = !esColaVacia(colaSur);

    ElementoCola elemN;
    ElementoCola elemC;
    ElementoCola elemS;

    if (tieneN) elemN = desencolar(colaNorte);
    if (tieneC) elemC = desencolar(colaCentro);
    if (tieneS) elemS = desencolar(colaSur);

    while (tieneN || tieneC || tieneS) {
        int ganador = 0; // 1 = Norte, 2 = Centro, 3 = Sur
        const ElementoCola* elegido = nullptr;

        if (tieneN) {
            ganador = 1;
            elegido = &elemN;
        }
        if (tieneC && (elegido == nullptr || tieneMayorPrioridad(elemC, *elegido))) {
            ganador = 2;
            elegido = &elemC;
        }
        if (tieneS && (elegido == nullptr || tieneMayorPrioridad(elemS, *elegido))) {
            ganador = 3;
            elegido = &elemS;
        }

        apilar(pilaDespacho, *elegido);

        if (ganador == 1) {
            tieneN = !esColaVacia(colaNorte);
            if (tieneN) {
                elemN = desencolar(colaNorte);
            }
        } else if (ganador == 2) {
            tieneC = !esColaVacia(colaCentro);
            if (tieneC) {
                elemC = desencolar(colaCentro);
            }
        } else {
            tieneS = !esColaVacia(colaSur);
            if (tieneS) {
                elemS = desencolar(colaSur);
            }
        }
    }

    cout << "Orden global de despacho ========================================" << endl;
    int turno = 0;
    while (!esPilaVacia(pilaDespacho)) {
        ElementoCola pedido = desapilar(pilaDespacho);
        turno++;
        cout << "Turno " << turno << ": Pedido #" << pedido.codigo
             << " [Sede=" << pedido.sede
             << ", Prioridad=" << pedido.prioridad
             << ", Hora=" << pedido.hora << "]" << endl;
    }
}


int main() {
    Cola colaNorte;
    Cola colaCentro;
    Cola colaSur;
    Pila pilaDespacho;
    construir(colaNorte);
    construir(colaCentro);
    construir(colaSur);
    construir(pilaDespacho);

    encolar(colaNorte, {101, 'N', 5, 810});
    encolar(colaNorte, {104, 'N', 4, 805});
    encolar(colaNorte, {107, 'N', 2, 830});

    encolar(colaCentro, {201, 'C', 5, 805});
    encolar(colaCentro, {205, 'C', 5, 810});
    encolar(colaCentro, {208, 'C', 4, 820});

    encolar(colaSur, {302, 'S', 4, 815});
    encolar(colaSur, {305, 'S', 3, 800});
    encolar(colaSur, {309, 'S', 1, 840});

    despacharConsolidado(colaNorte, colaCentro, colaSur, pilaDespacho);

    return 0;
}
