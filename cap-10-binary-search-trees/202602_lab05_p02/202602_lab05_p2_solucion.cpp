#include <iostream>
#include <iomanip>

using namespace std;

struct Incidente {
    int codigo;
    int criticidad;       // de 1 a 5, donde 5 es el mas critico
    int equiposAfectados;
    int hora;             // formato HHMM (ej. 845 representa 0845)
};

struct NodoArbol {
    Incidente dato;
    NodoArbol* izquierda;
    NodoArbol* derecha;
};

struct ArbolBinarioBusqueda {
    NodoArbol* raiz;
};


// TAD Pila dinamica que almacena datos de tipo Incidente (sin punteros a nodos del arbol)
struct NodoPila {
    Incidente dato;
    NodoPila* siguiente;
};

struct Pila {
    NodoPila* cima;
};

void inicializarPila(Pila& pila) {
    pila.cima = nullptr;
}

bool esPilaVacia(const Pila& pila) {
    return pila.cima == nullptr;
}

void apilar(Pila& pila, const Incidente& dato) {
    NodoPila* nuevo = new NodoPila;
    nuevo->dato = dato;
    nuevo->siguiente = pila.cima;
    pila.cima = nuevo;
}

Incidente desapilar(Pila& pila) {
    if (esPilaVacia(pila)) {
        return {0, 0, 0, 0};
    }
    NodoPila* temp = pila.cima;
    Incidente dato = temp->dato;
    pila.cima = temp->siguiente;
    delete temp;
    return dato;
}

// Retorna true si 'a' tiene estrictamente mayor prioridad de atencion que 'b'
bool tieneMayorPrioridad(const Incidente& a, const Incidente& b) {
    if (a.criticidad != b.criticidad) {
        return a.criticidad > b.criticidad;
    }
    if (a.equiposAfectados != b.equiposAfectados) {
        return a.equiposAfectados > b.equiposAfectados;
    }
    if (a.hora != b.hora) {
        return a.hora < b.hora;
    }
    return a.codigo < b.codigo;
}

void inicializarABB(ArbolBinarioBusqueda& abb) {
    abb.raiz = nullptr;
}

NodoArbol* crearNodo(Incidente dato) {
    NodoArbol* nuevo = new NodoArbol;
    nuevo->dato = dato;
    nuevo->izquierda = nullptr;
    nuevo->derecha = nullptr;
    return nuevo;
}

void imprimirIncidente(const Incidente& inc) {
    cout << "Codigo " << inc.codigo
         << " [Crit=" << inc.criticidad
         << ", Equipos=" << inc.equiposAfectados
         << ", Hora=" << setw(4) << setfill('0') << inc.hora << setfill(' ') << "]";
}

void insertarIterativo(ArbolBinarioBusqueda& abb, Incidente dato) {
    NodoArbol* nuevo = crearNodo(dato);
    if (abb.raiz == nullptr) {
        abb.raiz = nuevo;
        return;
    }

    NodoArbol* actual = abb.raiz;
    NodoArbol* padre = nullptr;
    while (actual != nullptr) {
        padre = actual;
        if (tieneMayorPrioridad(actual->dato, dato)) {
            actual = actual->izquierda;
        } else if (tieneMayorPrioridad(dato, actual->dato)) {
            actual = actual->derecha;
        } else {
            delete nuevo;
            return;
        }
    }

    if (tieneMayorPrioridad(padre->dato, dato)) {
        padre->izquierda = nuevo;
    } else {
        padre->derecha = nuevo;
    }
}

NodoArbol* buscarPorPrioridad(NodoArbol* raiz, const Incidente& objetivo) {
    NodoArbol* actual = raiz;
    while (actual != nullptr) {
        if (tieneMayorPrioridad(actual->dato, objetivo)) {
            actual = actual->izquierda;
        } else if (tieneMayorPrioridad(objetivo, actual->dato)) {
            actual = actual->derecha;
        } else {
            return actual;
        }
    }
    return nullptr;
}

void imprimirOrdenAtencionDescendente(ArbolBinarioBusqueda& abb) {
    if (abb.raiz == nullptr) {
        cout << "  ABB vacio" << endl;
        return;
    }

    Pila pila;
    inicializarPila(pila);
    NodoArbol* actual = abb.raiz;
    int orden = 0;

    while (actual != nullptr || !esPilaVacia(pila)) {
        while (actual != nullptr) {
            apilar(pila, actual->dato);
            actual = actual->derecha;
        }

        Incidente inc = desapilar(pila);
        orden++;
        cout << "  #" << orden << ": ";
        imprimirIncidente(inc);
        cout << endl;

        NodoArbol* nodoActual = buscarPorPrioridad(abb.raiz, inc);
        actual = (nodoActual != nullptr) ? nodoActual->izquierda : nullptr;
    }
}

bool buscarPorCodigo(NodoArbol* raiz, int codigo, Incidente& encontrado) {
    if (raiz == nullptr) {
        return false;
    }

    Pila pila;
    inicializarPila(pila);
    apilar(pila, raiz->dato);

    while (!esPilaVacia(pila)) {
        Incidente inc = desapilar(pila);
        if (inc.codigo == codigo) {
            encontrado = inc;
            while (!esPilaVacia(pila)) {
                desapilar(pila);
            }
            return true;
        }
        NodoArbol* actual = buscarPorPrioridad(raiz, inc);
        if (actual != nullptr) {
            if (actual->derecha != nullptr) {
                apilar(pila, actual->derecha->dato);
            }
            if (actual->izquierda != nullptr) {
                apilar(pila, actual->izquierda->dato);
            }
        }
    }
    return false;
}

bool eliminarIterativo(ArbolBinarioBusqueda& abb, const Incidente& objetivo) {
    NodoArbol* padre = nullptr;
    NodoArbol* actual = abb.raiz;

    while (actual != nullptr) {
        if (tieneMayorPrioridad(actual->dato, objetivo)) {
            padre = actual;
            actual = actual->izquierda;
        } else if (tieneMayorPrioridad(objetivo, actual->dato)) {
            padre = actual;
            actual = actual->derecha;
        } else {
            break;
        }
    }

    if (actual == nullptr) {
        return false;
    }

    // Caso 2 hijos: reemplazar por sucesor in-orden (mas a la izquierda del subarbol derecho)
    if (actual->izquierda != nullptr && actual->derecha != nullptr) {
        NodoArbol* padreSucesor = actual;
        NodoArbol* sucesor = actual->derecha;
        while (sucesor->izquierda != nullptr) {
            padreSucesor = sucesor;
            sucesor = sucesor->izquierda;
        }

        actual->dato = sucesor->dato;
        if (padreSucesor == actual) {
            padreSucesor->derecha = sucesor->derecha;
        } else {
            padreSucesor->izquierda = sucesor->derecha;
        }
        delete sucesor;
        return true;
    }

    // Caso 0 o 1 hijo
    NodoArbol* hijo = (actual->izquierda != nullptr) ? actual->izquierda : actual->derecha;
    if (padre == nullptr) {
        abb.raiz = hijo;
    } else if (padre->izquierda == actual) {
        padre->izquierda = hijo;
    } else {
        padre->derecha = hijo;
    }
    delete actual;
    return true;
}

bool escalarIncidente(ArbolBinarioBusqueda& abb,
                      int codigo,
                      int nuevaCriticidad,
                      int nuevosEquipos) {
    Incidente inc;
    if (!buscarPorCodigo(abb.raiz, codigo, inc)) {
        return false;
    }

    eliminarIterativo(abb, inc);
    inc.criticidad = nuevaCriticidad;
    inc.equiposAfectados = nuevosEquipos;
    insertarIterativo(abb, inc);
    return true;
}

int main() {
    
    const int n = 10;

    ArbolBinarioBusqueda abb;
    inicializarABB(abb);

    // Parte 1: Construccion iterativa del ABB
    insertarIterativo(abb, {105, 4, 8, 1030});
    insertarIterativo(abb, {102, 3, 20, 800});
    insertarIterativo(abb, {103, 5, 2, 845});
    insertarIterativo(abb, {101, 5, 2, 900});
    insertarIterativo(abb, {107, 4, 12, 940});
    insertarIterativo(abb, {109, 4, 12, 1115});
    insertarIterativo(abb, {110, 5, 6, 915});
    insertarIterativo(abb, {104, 2, 15, 730});
    insertarIterativo(abb, {108, 3, 20, 800});
    insertarIterativo(abb, {106, 4, 8, 950});

    cout << "=== Parte 1: ABB construido con " << n << " incidentes ===" << endl;

    // Parte 2: Impresion por orden de atencion en orden descendente
    cout << "=== Parte 2: Orden de atencion descendente ===" << endl;
    imprimirOrdenAtencionDescendente(abb);
    cout << endl;

    // Escalado de incidentes (actualizacion segura manteniendo la propiedad de ABB)
    cout << "=== Escalado de incidentes ===" << endl;
    const int codigosEscalar[] = {105, 108, 999};
    const int nuevasCrit[] = {5, 4, 5};
    const int nuevosEq[] = {10, 25, 1};
    for (int i = 0; i < 3; i++) {
        cout << "  Escalado " << codigosEscalar[i]
             << " (Crit=" << nuevasCrit[i]
             << ", Equipos=" << nuevosEq[i] << "): ";
        if (escalarIncidente(abb, codigosEscalar[i], nuevasCrit[i], nuevosEq[i])) {
            cout << "Actualizado." << endl;
        } else {
            cout << "No encontrado." << endl;
        }
    }
    cout << "[Orden de atencion descendente luego de escalados]" << endl;
    imprimirOrdenAtencionDescendente(abb);
    cout << endl;

    return 0;
}
