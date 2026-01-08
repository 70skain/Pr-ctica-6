/*
    *************************************************************************************************
    INSTITUTO POLITÉCNICO NACIONAL
    ESCUELA SUPERIOR DE CÓMPUTO ESCOM
    
    UNIDAD DE APRENDIZAJE: Algoritmos y Estructuras de Datos
    PRÁCTICA 06: Diccionario con Árbol Binario de Búsqueda (ABB)
    
    AUTORES: 
        - Nombre del Alumno 1
        - Nombre del Alumno 2
    
    VERSIÓN: 1.0
    FECHA: Diciembre 2024
    
    DESCRIPCIÓN DEL PROGRAMA:
        Este programa implementa un diccionario electrónico utilizando un Árbol Binario de Búsqueda (ABB)
        para almacenar palabras y sus definiciones. El sistema permite cargar definiciones desde archivos,
        agregar, buscar, modificar y eliminar palabras, así como mostrar diferentes recorridos del árbol
        y estadísticas sobre su estructura.
        
        Características principales:
        - Implementación completa de ABB con operaciones básicas (inserción, búsqueda, eliminación)
        - Manejo de palabras y definiciones como cadenas de caracteres
        - Uso de strcmp() para comparaciones lexicográficas
        - Control de duplicados (no se permiten palabras repetidas)
        - Cálculo de estadísticas: altura del árbol, cantidad de palabras, palabra más profunda
        - Contador de saltos (comparaciones) para operaciones de búsqueda
        - Tres tipos de recorrido: PreOrden, InOrden y PostOrden
        - Gestión automática de memoria con liberación completa al salir
    
    COMPILACIÓN: 
        gcc -o diccionario diccionario_abb.c
        
    EJECUCIÓN:   ./diccionario
    *************************************************************************************************
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PALABRA 101      /* Tamaño máximo para una palabra */
#define MAX_DEFINICION 251   /* Tamaño máximo para una definición */

/* 
    typedef struct elemento
        Descripción:
            Estructura que almacena una entrada del diccionario, compuesta por
            una palabra y su definición correspondiente.
        Campos:
            - p: arreglo de caracteres que almacena la palabra (clave de búsqueda)
            - d: arreglo de caracteres que almacena la definición asociada
        Observaciones:
            - La palabra tiene un límite de 100 caracteres + carácter nulo
            - La definición tiene un límite de 250 caracteres + carácter nulo
*/
typedef struct elemento {
    char p[MAX_PALABRA];
    char d[MAX_DEFINICION];
} elemento;

/* 
    typedef struct snodo
        Descripción:
            Estructura que representa un nodo del Árbol Binario de Búsqueda.
            Cada nodo almacena un elemento (palabra y definición) y referencias
            a sus subárboles izquierdo y derecho.
        Campos:
            - dato: elemento del diccionario almacenado en el nodo
            - izq: puntero al subárbol izquierdo (palabras menores)
            - der: puntero al subárbol derecho (palabras mayores)
        Observaciones:
            - Las palabras se ordenan lexicográficamente usando strcmp()
*/
typedef struct snodo {
    elemento dato;
    struct snodo *izq, *der;
} tnodo;

typedef tnodo *tpuntero;  /* Tipo puntero a nodo para simplificar notación */

/* PROTOTIPOS DE FUNCIONES DEL ÁRBOL BINARIO DE BÚSQUEDA */

void insertarArbol(tpuntero *raiz, char *palabra, char *definicion);
/*
    void insertarArbol (tpuntero *raiz, char *palabra, char *definicion);
        Parámetros:
            - raiz: dirección del puntero a la raíz del árbol
            - palabra: cadena con la palabra a insertar (clave de ordenamiento)
            - definicion: cadena con la definición asociada a la palabra
        Precondiciones:
            - El árbol debe estar correctamente inicializado (puede ser NULL)
            - La palabra no debe existir previamente en el árbol
            - Las cadenas deben estar correctamente terminadas con '\0'
        Postcondiciones:
            - La palabra y definición se insertan en el árbol manteniendo
              la propiedad de árbol binario de búsqueda
            - Si la palabra ya existe, no se realiza la inserción
        Observaciones:
            - Utiliza recursividad para encontrar la posición correcta
            - Usa strcmp() para determinar el orden lexicográfico
*/

void imprimirInOrden(tpuntero raiz);
/*
    void imprimirInOrden (tpuntero raiz);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
        Precondiciones:
            - El árbol debe estar correctamente estructurado
        Postcondiciones:
            - Se imprimen todas las palabras del árbol en orden lexicográfico
        Observaciones:
            - Recorrido: subárbol izquierdo, raíz, subárbol derecho
            - Solo imprime las palabras, no las definiciones
*/

void imprimirPreOrden(tpuntero raiz);
/*
    void imprimirPreOrden (tpuntero raiz);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
        Precondiciones:
            - El árbol debe estar correctamente estructurado
        Postcondiciones:
            - Se imprimen todas las palabras del árbol en orden de precedencia
        Observaciones:
            - Recorrido: raíz, subárbol izquierdo, subárbol derecho
            - Útil para reconstruir el árbol desde una secuencia
*/

void imprimirPostOrden(tpuntero raiz);
/*
    void imprimirPostOrden (tpuntero raiz);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
        Precondiciones:
            - El árbol debe estar correctamente estructurado
        Postcondiciones:
            - Se imprimen todas las palabras del árbol en orden posterior
        Observaciones:
            - Recorrido: subárbol izquierdo, subárbol derecho, raíz
            - Útil para liberar memoria de forma recursiva
*/

void borrarArbol(tpuntero *raiz);
/*
    void borrarArbol (tpuntero *raiz);
        Parámetros:
            - raiz: dirección del puntero a la raíz del árbol
        Precondiciones:
            - El árbol debe estar correctamente estructurado
        Postcondiciones:
            - Toda la memoria dinámica del árbol es liberada
            - El puntero raíz se establece a NULL
        Observaciones:
            - Utiliza recorrido postorden para liberar nodos
            - Previene fugas de memoria (memory leaks)
*/

tpuntero buscar(tpuntero raiz, char *palabra, int *saltos);
/*
    tpuntero buscar (tpuntero raiz, char *palabra, int *saltos);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
            - palabra: cadena con la palabra a buscar
            - saltos: puntero a entero donde se almacena el número de comparaciones
        Precondiciones:
            - La cadena palabra debe estar terminada con '\0'
            - saltos debe apuntar a una variable entera inicializada
        Postcondiciones:
            - Retorna el puntero al nodo que contiene la palabra si se encuentra
            - Retorna NULL si la palabra no existe en el árbol
            - Actualiza el valor de *saltos con el número de comparaciones realizadas
        Observaciones:
            - Cada comparación con strcmp() cuenta como un salto
            - La búsqueda sigue la propiedad de ABB (logarítmica en árbol balanceado)
*/

int esHoja(tpuntero raiz);
/*
    int esHoja (tpuntero raiz);
        Parámetros:
            - raiz: puntero al nodo a evaluar
        Precondiciones:
            - El nodo debe ser válido (no NULL)
        Postcondiciones:
            - Retorna 1 si el nodo es hoja (sin hijos)
            - Retorna 0 si el nodo tiene al menos un hijo
        Observaciones:
            - Un nodo hoja es aquel con ambos punteros izq y der iguales a NULL
            - Los nodos hojas representan las palabras terminales en el diccionario
*/

void alturaArbol(tpuntero raiz, int *altura);
/*
    void alturaArbol (tpuntero raiz, int *altura);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol
            - altura: puntero a entero donde se almacenará la altura calculada
        Precondiciones:
            - altura debe apuntar a una variable entera inicializada
            - El árbol debe estar correctamente estructurado
        Postcondiciones:
            - Almacena en *altura la altura máxima del árbol
            - Un árbol vacío tiene altura -1 (según convención)
        Observaciones:
            - La altura se define como el número de aristas desde la raíz
              hasta el nodo más profundo
            - Utiliza función auxiliar auxAltura() con recorrido recursivo
*/

void auxAltura(tpuntero raiz, int nivelActual, int *alturaMaxima);
/*
    void auxAltura (tpuntero raiz, int nivelActual, int *alturaMaxima);
        Parámetros:
            - raiz: puntero al nodo actual en el recorrido
            - nivelActual: profundidad actual en el árbol (inicia en 0 para raíz)
            - alturaMaxima: puntero al valor máximo de altura encontrado
        Precondiciones:
            - nivelActual debe ser un entero no negativo
            - alturaMaxima debe apuntar a variable inicializada
        Postcondiciones:
            - Actualiza *alturaMaxima si nivelActual es mayor
        Observaciones:
            - Función auxiliar recursiva para alturaArbol()
            - Realiza recorrido en profundidad (DFS)
*/

void contarNodos(tpuntero raiz, int *contador);
/*
    void contarNodos (tpuntero raiz, int *contador);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
            - contador: puntero a entero donde se acumula el conteo
        Precondiciones:
            - contador debe apuntar a variable inicializada (generalmente a 0)
        Postcondiciones:
            - Almacena en *contador el número total de nodos en el árbol
        Observaciones:
            - Realiza recorrido recursivo contando cada nodo visitado
            - Equivalente al número de palabras en el diccionario
*/

void palabraMasProfunda(tpuntero raiz, int nivel, int *maxNivel, elemento *resultado);
/*
    void palabraMasProfunda (tpuntero raiz, int nivel, int *maxNivel, elemento *resultado);
        Parámetros:
            - raiz: puntero al nodo actual en el recorrido
            - nivel: profundidad actual del nodo (0 para raíz)
            - maxNivel: puntero al nivel máximo encontrado hasta el momento
            - resultado: puntero a estructura donde se almacena la palabra más profunda
        Precondiciones:
            - maxNivel debe inicializarse a -1
            - resultado debe apuntar a memoria válida
        Postcondiciones:
            - Actualiza *maxNivel con el nivel más profundo encontrado
            - Almacena en *resultado la palabra y definición del nodo más profundo
        Observaciones:
            - En caso de empate en profundidad, se queda con la última encontrada
            - Utiliza recorrido en preorden para visitar todos los nodos
*/

tpuntero encontrarMinimo(tpuntero raiz);
/*
    tpuntero encontrarMinimo (tpuntero raiz);
        Parámetros:
            - raiz: puntero al nodo raíz del subárbol donde buscar
        Precondiciones:
            - raiz no debe ser NULL
        Postcondiciones:
            - Retorna el puntero al nodo con la palabra lexicográficamente menor
        Observaciones:
            - En un ABB, el mínimo siempre está en el extremo izquierdo
            - Utilizado en la eliminación para encontrar el sucesor inorden
*/

tpuntero eliminarNodo(tpuntero raiz, char *palabra, int *encontrado);
/*
    tpuntero eliminarNodo (tpuntero raiz, char *palabra, int *encontrado);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
            - palabra: cadena con la palabra a eliminar
            - encontrado: puntero a flag que indica si la palabra fue encontrada
        Precondiciones:
            - La cadena palabra debe estar terminada con '\0'
            - encontrado debe apuntar a variable entera inicializada a 0
        Postcondiciones:
            - Retorna el puntero a la nueva raíz del subárbol (puede cambiar)
            - Establece *encontrado a 1 si la palabra fue eliminada, 0 si no existía
        Observaciones:
            - Maneja tres casos: nodo hoja, nodo con un hijo, nodo con dos hijos
            - Para nodos con dos hijos, usa el sucesor inorden (mínimo del subárbol derecho)
            - Mantiene la propiedad de ABB después de la eliminación
*/

/* PROTOTIPOS DE FUNCIONES DEL DICCIONARIO */

int cargarArchivo(tpuntero *raiz, const char *nombreArchivo);
/*
    int cargarArchivo (tpuntero *raiz, const char *nombreArchivo);
        Parámetros:
            - raiz: dirección del puntero a la raíz del árbol
            - nombreArchivo: cadena con la ruta del archivo a cargar
        Precondiciones:
            - El archivo debe existir y ser legible
            - Formato esperado: "palabra: definición" por línea
        Postcondiciones:
            - Retorna 1 si el archivo se cargó exitosamente
            - Retorna 0 si hubo error al abrir el archivo
            - Las palabras del archivo se insertan en el árbol
        Observaciones:
            - Ignora líneas mal formadas
            - No inserta palabras duplicadas
            - Elimina espacios iniciales de la definición
*/

void mostrarEstadisticas(tpuntero raiz);
/*
    void mostrarEstadisticas (tpuntero raiz);
        Parámetros:
            - raiz: puntero a la raíz del árbol
        Precondiciones:
            - El árbol debe estar correctamente estructurado (puede ser NULL)
        Postcondiciones:
            - Muestra en pantalla: altura del árbol, cantidad de palabras,
              palabra más profunda y su nivel
        Observaciones:
            - Para árbol vacío muestra mensaje indicando que está vacío
            - Utiliza funciones auxiliares para calcular cada estadística
*/

void mostrarMenu();
/*
    void mostrarMenu ();
        Parámetros:
            - No recibe parámetros
        Precondiciones:
            - Ninguna
        Postcondiciones:
            - Muestra el menú principal del diccionario en pantalla
        Observaciones:
            - Formato claro con separadores visuales
            - Incluye las 10 opciones requeridas por la práctica
*/

/* FUNCIONES AUXILIARES PARA EL MENÚ */

tpuntero buscarParaModificar(tpuntero raiz, char *palabra, int *saltos);
/*
    tpuntero buscarParaModificar (tpuntero raiz, char *palabra, int *saltos);
        Parámetros:
            - raiz: puntero al nodo raíz del árbol (o subárbol)
            - palabra: cadena con la palabra a buscar
            - saltos: puntero a entero donde se almacena el número de comparaciones
        Precondiciones:
            - La cadena palabra debe estar terminada con '\0'
            - saltos debe apuntar a una variable entera inicializada
        Postcondiciones:
            - Retorna el puntero al nodo que contiene la palabra si se encuentra
            - Retorna NULL si la palabra no existe en el árbol
            - Actualiza el valor de *saltos con el número de comparaciones realizadas
        Observaciones:
            - Función wrapper idéntica a buscar(), mantenida por compatibilidad
              con requisitos específicos de la práctica
*/

/* 
    int main ()
        Parámetros:
            - No recibe parámetros externos
            - Opera mediante entrada del usuario por consola
        Precondiciones:
            - El sistema debe soportar entrada/salida estándar
            - Las funciones del ABB y diccionario deben estar implementadas
        Postcondiciones:
            - Ejecuta el ciclo principal del diccionario hasta que el usuario elija salir
            - Libera toda la memoria dinámica antes de terminar
        Observaciones:
            - Implementa un menú interactivo con 10 opciones
            - Maneja errores de entrada básicos
            - Coordina todas las operaciones del diccionario
*/
int main() {
    tpuntero raiz = NULL;
    int opcion, saltos, altura, encontrado;
    char palabra[MAX_PALABRA];
    char definicion[MAX_DEFINICION];
    char nombreArchivo[100];
    
    do {
        mostrarMenu();
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        getchar(); /* Limpiar buffer del salto de línea */
        
        switch(opcion) {
            case 1: /* Cargar archivo */
                printf("Ingrese el nombre del archivo: ");
                fgets(nombreArchivo, sizeof(nombreArchivo), stdin);
                nombreArchivo[strcspn(nombreArchivo, "\n")] = '\0';
                
                if (cargarArchivo(&raiz, nombreArchivo)) {
                    printf("Archivo cargado exitosamente.\n");
                    alturaArbol(raiz, &altura);
                    printf("Altura final del arbol: %d\n", altura);
                } else {
                    printf("Error al cargar el archivo.\n");
                }
                break;
                
            case 2: /* Agregar palabra */
                printf("Ingrese la palabra: ");
                fgets(palabra, sizeof(palabra), stdin);
                palabra[strcspn(palabra, "\n")] = '\0';
                
                printf("Ingrese la definicion: ");
                fgets(definicion, sizeof(definicion), stdin);
                definicion[strcspn(definicion, "\n")] = '\0';
                
                /* Verificar si ya existe */
                saltos = 0;
                if (buscar(raiz, palabra, &saltos) != NULL) {
                    printf("La palabra ya existe en el diccionario.\n");
                } else {
                    insertarArbol(&raiz, palabra, definicion);
                    printf("Palabra agregada exitosamente.\n");
                    alturaArbol(raiz, &altura);
                    printf("Altura final del arbol: %d\n", altura);
                }
                break;
                
            case 3: /* Buscar palabra */
                printf("Ingrese la palabra a buscar: ");
                fgets(palabra, sizeof(palabra), stdin);
                palabra[strcspn(palabra, "\n")] = '\0';
                
                saltos = 0;
                tpuntero nodo = buscar(raiz, palabra, &saltos);
                
                if (nodo != NULL) {
                    printf("Definicion: %s\n", nodo->dato.d);
                    printf("Numero de saltos: %d\n", saltos);
                } else {
                    printf("Palabra no encontrada.\n");
                }
                break;
                
            case 4: /* Modificar definición */
                printf("Ingrese la palabra a modificar: ");
                fgets(palabra, sizeof(palabra), stdin);
                palabra[strcspn(palabra, "\n")] = '\0';
                
                saltos = 0;
                tpuntero nodoMod = buscarParaModificar(raiz, palabra, &saltos);
                
                if (nodoMod != NULL) {
                    printf("Definicion actual: %s\n", nodoMod->dato.d);
                    printf("Ingrese la nueva definicion: ");
                    fgets(definicion, sizeof(definicion), stdin);
                    definicion[strcspn(definicion, "\n")] = '\0';
                    
                    strcpy(nodoMod->dato.d, definicion);
                    printf("Definicion modificada exitosamente.\n");
                    printf("Numero de saltos: %d\n", saltos);
                } else {
                    printf("Palabra no encontrada.\n");
                }
                break;
                
            case 5: /* Eliminar palabra */
                printf("Ingrese la palabra a eliminar: ");
                fgets(palabra, sizeof(palabra), stdin);
                palabra[strcspn(palabra, "\n")] = '\0';
                
                saltos = 0;
                encontrado = 0;
                /* Primero buscamos para contar saltos */
                buscar(raiz, palabra, &saltos);
                
                raiz = eliminarNodo(raiz, palabra, &encontrado);
                
                if (encontrado) {
                    printf("Palabra eliminada exitosamente.\n");
                    printf("Numero de saltos para encontrar: %d\n", saltos);
                    alturaArbol(raiz, &altura);
                    printf("Altura final del arbol: %d\n", altura);
                } else {
                    printf("Palabra no encontrada.\n");
                }
                break;
                
            case 6: /* Recorrido PreOrden */
                printf("Recorrido PreOrden:\n");
                imprimirPreOrden(raiz);
                printf("\n");
                break;
                
            case 7: /* Recorrido InOrden */
                printf("Recorrido InOrden:\n");
                imprimirInOrden(raiz);
                printf("\n");
                break;
                
            case 8: /* Recorrido PostOrden */
                printf("Recorrido PostOrden:\n");
                imprimirPostOrden(raiz);
                printf("\n");
                break;
                
            case 9: /* Estadísticas */
                mostrarEstadisticas(raiz);
                break;
                
            case 10: /* Salir */
                borrarArbol(&raiz);
                printf("Arbol eliminado. Saliendo del programa.\n");
                break;
                
            default:
                printf("Opcion no valida. Intente de nuevo.\n");
        }
        
        if (opcion != 10) {
            printf("\nPresione Enter para continuar...");
            getchar();
        }
        
    } while (opcion != 10);
    
    return 0;
}

/* IMPLEMENTACIÓN DE FUNCIONES DEL ÁRBOL BINARIO DE BÚSQUEDA */

void insertarArbol(tpuntero *raiz, char *palabra, char *definicion) {
    if (*raiz == NULL) {
        *raiz = malloc(sizeof(tnodo));
        strcpy((*raiz)->dato.p, palabra);
        strcpy((*raiz)->dato.d, definicion);
        (*raiz)->izq = NULL;
        (*raiz)->der = NULL;
    } else {
        int comparacion = strcmp(palabra, (*raiz)->dato.p);
        
        if (comparacion < 0) {
            insertarArbol(&(*raiz)->izq, palabra, definicion);
        } else if (comparacion > 0) {
            insertarArbol(&(*raiz)->der, palabra, definicion);
        }
        /* Si comparacion == 0, la palabra ya existe (no se inserta duplicado) */
    }
}

tpuntero buscar(tpuntero raiz, char *palabra, int *saltos) {
    if (raiz == NULL) {
        return NULL;
    }
    
    (*saltos)++;
    int comparacion = strcmp(palabra, raiz->dato.p);
    
    if (comparacion == 0) {
        return raiz;
    } else if (comparacion < 0) {
        return buscar(raiz->izq, palabra, saltos);
    } else {
        return buscar(raiz->der, palabra, saltos);
    }
}

tpuntero buscarParaModificar(tpuntero raiz, char *palabra, int *saltos) {
    return buscar(raiz, palabra, saltos);
}

tpuntero eliminarNodo(tpuntero raiz, char *palabra, int *encontrado) {
    if (raiz == NULL) {
        return raiz;
    }
    
    int comparacion = strcmp(palabra, raiz->dato.p);
    
    if (comparacion < 0) {
        raiz->izq = eliminarNodo(raiz->izq, palabra, encontrado);
    } else if (comparacion > 0) {
        raiz->der = eliminarNodo(raiz->der, palabra, encontrado);
    } else {
        *encontrado = 1; /* Palabra encontrada */
        
        /* Caso 1: Nodo sin hijos (hoja) */
        if (raiz->izq == NULL && raiz->der == NULL) {
            free(raiz);
            return NULL;
        }
        /* Caso 2: Nodo con un hijo */
        else if (raiz->izq == NULL) {
            tpuntero temp = raiz->der;
            free(raiz);
            return temp;
        } else if (raiz->der == NULL) {
            tpuntero temp = raiz->izq;
            free(raiz);
            return temp;
        }
        /* Caso 3: Nodo con dos hijos */
        else {
            /* Encontrar el sucesor inorden (mínimo en el subárbol derecho) */
            tpuntero temp = encontrarMinimo(raiz->der);
            
            /* Copiar los datos del sucesor al nodo actual */
            strcpy(raiz->dato.p, temp->dato.p);
            strcpy(raiz->dato.d, temp->dato.d);
            
            /* Eliminar el sucesor */
            raiz->der = eliminarNodo(raiz->der, temp->dato.p, encontrado);
        }
    }
    
    return raiz;
}

tpuntero encontrarMinimo(tpuntero raiz) {
    tpuntero actual = raiz;
    while (actual && actual->izq != NULL) {
        actual = actual->izq;
    }
    return actual;
}

void imprimirInOrden(tpuntero raiz) {
    if (raiz != NULL) {
        imprimirInOrden(raiz->izq);
        printf("%s, ", raiz->dato.p);
        imprimirInOrden(raiz->der);
    }
}

void imprimirPreOrden(tpuntero raiz) {
    if (raiz != NULL) {
        printf("%s, ", raiz->dato.p);
        imprimirPreOrden(raiz->izq);
        imprimirPreOrden(raiz->der);
    }
}

void imprimirPostOrden(tpuntero raiz) {
    if (raiz != NULL) {
        imprimirPostOrden(raiz->izq);
        imprimirPostOrden(raiz->der);
        printf("%s, ", raiz->dato.p);
    }
}

void borrarArbol(tpuntero *raiz) {
    if (*raiz != NULL) {
        borrarArbol(&(*raiz)->izq);
        borrarArbol(&(*raiz)->der);
        free(*raiz);
        *raiz = NULL;
    }
}

int esHoja(tpuntero raiz) {
    if (raiz == NULL) return 0;
    return (raiz->izq == NULL && raiz->der == NULL);
}

void alturaArbol(tpuntero raiz, int *altura) {
    *altura = 0;
    auxAltura(raiz, 0, altura);
}

void auxAltura(tpuntero raiz, int a, int *altura) {
    if (raiz == NULL) return;
    
    if (raiz->izq != NULL) {
        auxAltura(raiz->izq, a + 1, altura);
    }
    if (raiz->der != NULL) {
        auxAltura(raiz->der, a + 1, altura);
    }
    if (esHoja(raiz) && a > *altura) {
        *altura = a;
    }
}

void contarNodos(tpuntero raiz, int *contador) {
    if (raiz != NULL) {
        (*contador)++;
        contarNodos(raiz->izq, contador);
        contarNodos(raiz->der, contador);
    }
}

void palabraMasProfunda(tpuntero raiz, int nivel, int *maxNivel, elemento *resultado) {
    if (raiz != NULL) {
        if (nivel > *maxNivel) {
            *maxNivel = nivel;
            *resultado = raiz->dato;
        }
        palabraMasProfunda(raiz->izq, nivel + 1, maxNivel, resultado);
        palabraMasProfunda(raiz->der, nivel + 1, maxNivel, resultado);
    }
}

/* IMPLEMENTACIÓN DE FUNCIONES DEL DICCIONARIO */

int cargarArchivo(tpuntero *raiz, const char *nombreArchivo) {
    FILE *archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        return 0;
    }
    
    char linea[400];
    while (fgets(linea, sizeof(linea), archivo)) {
        /* Eliminar salto de línea */
        linea[strcspn(linea, "\n")] = '\0';
        
        /* Separar palabra y definición */
        char *palabra = strtok(linea, ":");
        char *definicion = strtok(NULL, "");
        
        if (palabra != NULL && definicion != NULL) {
            /* Eliminar espacios al inicio de la definición si los hay */
            while (*definicion == ' ') definicion++;
            
            /* Verificar si la palabra ya existe */
            int saltos = 0;
            if (buscar(*raiz, palabra, &saltos) == NULL) {
                insertarArbol(raiz, palabra, definicion);
            }
        }
    }
    
    fclose(archivo);
    return 1;
}

void mostrarEstadisticas(tpuntero raiz) {
    if (raiz == NULL) {
        printf("El arbol esta vacio.\n");
        return;
    }
    
    /* Altura del árbol */
    int altura;
    alturaArbol(raiz, &altura);
    printf("Altura del arbol: %d\n", altura);
    
    /* Cantidad de palabras */
    int cantidad = 0;
    contarNodos(raiz, &cantidad);
    printf("Cantidad de palabras: %d\n", cantidad);
    
    /* Palabra más profunda */
    elemento palabraProfunda;
    int maxNivel = -1;
    palabraMasProfunda(raiz, 0, &maxNivel, &palabraProfunda);
    
    printf("Palabra mas profunda: %s\n", palabraProfunda.p);
    printf("Nivel de la palabra mas profunda: %d\n", maxNivel);
    printf("Definicion: %s\n", palabraProfunda.d);
}

void mostrarMenu() {
    printf("\n");
    printf("===================================\n");
    printf("       DICCIONARIO CON ABB        \n");
    printf("===================================\n");
    printf("1. Cargar un archivo de definiciones\n");
    printf("2. Agregar una palabra y su definicion\n");
    printf("3. Buscar una palabra\n");
    printf("4. Modificar una definicion\n");
    printf("5. Eliminar una palabra\n");
    printf("6. Recorrido PreOrden\n");
    printf("7. Recorrido InOrden\n");
    printf("8. Recorrido PostOrden\n");
    printf("9. Estadisticas del ABB\n");
    printf("10. Salir\n");
    printf("===================================\n");
}