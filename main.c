#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- SOPORTE MULTIPLATAFORMA PARA COMPARACIÓN CASE-INSENSITIVE ---
#ifdef _WIN32
    #define COMPARAR_CADENAS _stricmp  
#else
    #define COMPARAR_CADENAS strcasecmp 
    #include <strings.h> 
#endif

#define MAX_HEROES 10
#define MAX_NAME 81     
#define MAX_CITY 51     
#define MAX_POWERS 101  
#define MAX_WEAK 101    
#define MAX_ENEMY 81    
#define MAX_SAGA 15     
#define MAX_STATUS 3    

// ==========================================
// ESTRUCTURAS DE DATOS
// ==========================================

typedef struct {
    char ciudad_origen[MAX_CITY];
    char poderes[MAX_POWERS];
    char debilidades[MAX_WEAK];
    char archienemigo[MAX_ENEMY];
    char saga[MAX_SAGA];
    char estado[MAX_STATUS]; 
} FichaTecnica;

typedef struct {
    int id;
    char nombre[MAX_NAME];
    float peso;
    float altura;
    FichaTecnica ficha;
} Superheroe;

// ==========================================
// PROTOTIPOS DE FUNCIONES
// ==========================================
void limpiar_buffer();
void leer_cadena(char *destino, int tamano);
int leer_entero();
float leer_float();
void registrar_superheroe(Superheroe lista[], int *contador);
void mostrar_tabla(const Superheroe lista[], int contador);
int buscar_por_id(const Superheroe lista[], int contador, int id);
int buscar_por_nombre(const Superheroe lista[], int contador, const char *nombre);
void consultar_superheroe(const Superheroe lista[], int contador);
void actualizar_estado(Superheroe lista[], int contador);
void editar_superheroe(Superheroe lista[], int contador); // <-- NUEVA FUNCIÓN
void eliminar_superheroe(Superheroe lista[], int *contador);
void inicializar_catalogo(Superheroe lista[], int *contador); // <-- AHORA CON 8 HÉROES

// ==========================================
// FUNCIÓN PRINCIPAL (MAIN)
// ==========================================
int main() {
    Superheroe catalogo[MAX_HEROES];
    int total_heroes = 0;
    int opcion;

    // Se cargan automáticamente los 8 superhéroes requeridos al iniciar el programa
    inicializar_catalogo(catalogo, &total_heroes);

    do {
        printf("\n=============================================\n");
        printf("     SISTEMA DE GESTION DE SUPERHEROES       \n");
        printf("=============================================\n");
        printf(" 1. Registrar Superheroe (%d/%d ocupados)\n", total_heroes, MAX_HEROES);
        printf(" 2. Mostrar Catalogo completo (Tabla)\n");
        printf(" 3. Buscar Superheroe (Nombre/ID)\n");
        printf(" 4. Actualizar Estado (Vigencia SI/NO)\n");
        printf(" 5. Editar datos de un Superheroe\n"); // <-- Añadido al menú
        printf(" 6. Eliminar Registro de Superheroe\n");
        printf(" 7. Salir\n");
        printf("=============================================\n");
        printf("Seleccione una opcion: ");
        
        opcion = leer_entero();

        switch (opcion) {
            case 1:
                registrar_superheroe(catalogo, &total_heroes);
                break;
            case 2:
                mostrar_tabla(catalogo, total_heroes);
                break;
            case 3:
                consultar_superheroe(catalogo, total_heroes);
                break;
            case 4:
                actualizar_estado(catalogo, total_heroes);
                break;
            case 5:
                editar_superheroe(catalogo, total_heroes);
                break;
            case 6:
                eliminar_superheroe(catalogo, &total_heroes);
                break;
            case 7:
                printf("\nSaliendo del sistema de gestion. ¡Hasta luego!\n");
                break;
            default:
                printf("\n[ERROR] Opcion no valida. Intente de nuevo.\n");
        }
    } while (opcion != 7);

    return 0;
}

// ==========================================
// IMPLEMENTACIÓN DE FUNCIONES DE CONTROL
// ==========================================

void limpiar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void leer_cadena(char *destino, int tamano) {
    fgets(destino, tamano, stdin);
    size_t longitud = strlen(destino);
    if (longitud > 0 && destino[longitud - 1] == '\n') {
        destino[longitud - 1] = '\0';
    } else {
        limpiar_buffer();
    }
}

int leer_entero() {
    int valor;
    while (scanf("%d", &valor) != 1) {
        printf("[ERROR] Entrada invalida. Ingrese un numero entero: ");
        limpiar_buffer();
    }
    limpiar_buffer();
    return valor;
}

float leer_float() {
    float valor;
    while (scanf("%f", &valor) != 1 || valor <= 0) {
        printf("[ERROR] Entrada invalida. Ingrese un numero positivo: ");
        limpiar_buffer();
    }
    limpiar_buffer();
    return valor;
}

int buscar_por_id(const Superheroe lista[], int contador, int id) {
    for (int i = 0; i < contador; i++) {
        if (lista[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscar_por_nombre(const Superheroe lista[], int contador, const char *nombre) {
    for (int i = 0; i < contador; i++) {
        if (COMPARAR_CADENAS(lista[i].nombre, nombre) == 0) {
            return i;
        }
    }
    return -1;
}

// REQUERIMIENTO 1: Registrar Superhéroe (Bloquea si llega a 10)
void registrar_superheroe(Superheroe lista[], int *contador) {
    if (*contador >= MAX_HEROES) {
        printf("\n[ERROR] Limite alcanzado. No se pueden agregar mas de %d miembros.\n", MAX_HEROES);
        printf("Debe eliminar un superheroe existente para liberar un cupo.\n");
        return;
    }

    Superheroe nuevo;
    int id_temporal;
    char buffer_saga[30];
    char buffer_estado[10];

    printf("\n--- REGISTRO DE NUEVO SUPERHEROE ---\n");
    
    do {
        printf("Ingrese ID (Entero unico): ");
        id_temporal = leer_entero();
        if (buscar_por_id(lista, *contador, id_temporal) != -1) {
            printf("[ERROR] El ID %d ya existe. Intente con otro.\n", id_temporal);
        } else {
            nuevo.id = id_temporal;
            break;
        }
    } while (1);

    printf("Nombre del Superheroe: ");
    clearerr(stdin);
    leer_cadena(nuevo.nombre, MAX_NAME);

    printf("Peso (kg): ");
    nuevo.peso = leer_float();

    printf("Altura (m): ");
    nuevo.altura = leer_float();

    printf("Ciudad de Origen: ");
    leer_cadena(nuevo.ficha.ciudad_origen, MAX_CITY);

    printf("Poderes: ");
    leer_cadena(nuevo.ficha.poderes, MAX_POWERS); // Nótese que se mapea a poderes internamente

    // Ajuste semántico de la estructura interna
    printf("Poderes: ");
    leer_cadena(nuevo.ficha.poderes, MAX_POWERS);

    printf("Debilidades: ");
    leer_cadena(nuevo.ficha.debilidades, MAX_WEAK);

    printf("Archienemigo: ");
    leer_cadena(nuevo.ficha.archienemigo, MAX_ENEMY);

    do {
        printf("Ingrese Saga (Marvel, DC Comic, Otro): ");
        leer_cadena(buffer_saga, 30);
        if (COMPARAR_CADENAS(buffer_saga, "marvel") == 0) {
            strcpy(nuevo.ficha.saga, "Marvel");
            break;
        } else if (COMPARAR_CADENAS(buffer_saga, "dc comic") == 0 || COMPARAR_CADENAS(buffer_saga, "dc") == 0) {
            strcpy(nuevo.ficha.saga, "DC Comic");
            break;
        } else if (COMPARAR_CADENAS(buffer_saga, "otro") == 0) {
            strcpy(nuevo.ficha.saga, "Otro");
            break;
        } else {
            printf("[ERROR] Saga no valida. Escriba 'Marvel', 'DC Comic' u 'Otro'.\n");
        }
    } while (1);

    do {
        printf("¿Estado Vigente? (SI / NO): ");
        leer_cadena(buffer_estado, 10);
        if (COMPARAR_CADENAS(buffer_estado, "si") == 0) {
            strcpy(nuevo.ficha.estado, "SI");
            break;
        } else if (COMPARAR_CADENAS(buffer_estado, "no") == 0) {
            strcpy(nuevo.ficha.estado, "NO");
            break;
        } else {
            printf("[ERROR] Entrada invalida. Escriba 'SI' o 'NO'.\n");
        }
    } while (1);

    lista[*contador] = nuevo;
    (*contador)++;
    printf("\n[EXITO] Superheroe registrado correctamente.\n");
}

void mostrar_tabla(const Superheroe lista[], int contador) {
    if (contador == 0) {
        printf("\n[AVISO] El catalogo esta vacio.\n");
        return;
    }

    printf("\n=========================================================================================\n");
    printf("| %-5s | %-20s | %-8s | %-8s | %-12s | %-9s |\n", "ID", "NOMBRE", "PESO(kg)", "ALTURA(m)", "SAGA", "VIGENTE");
    printf("=========================================================================================\n");
    for (int i = 0; i < contador; i++) {
        printf("| %-5d | %-20s | %-8.2f | %-8.2f | %-12s | %-9s |\n",
               lista[i].id, lista[i].nombre, lista[i].peso, lista[i].altura, lista[i].ficha.saga, lista[i].ficha.estado);
    }
    printf("=========================================================================================\n");
}

void imprimir_detalle_heroe(Superheroe heroe) {
    printf("\n-----------------------------------------------\n");
    printf("             FICHA COMPLETA DE HEROE           \n");
    printf("-----------------------------------------------\n");
    printf("ID:           %d\n", heroe.id);
    printf("Nombre:       %s\n", heroe.nombre);
    printf("Peso:         %.2f kg\n", heroe.peso);
    printf("Altura:       %.2f m\n", heroe.altura);
    printf("Ciudad:       %s\n", heroe.ficha.ciudad_origen);
    printf("Poderes:      %s\n", heroe.ficha.poderes);
    printf("Debilidades:  %s\n", heroe.ficha.debilidades);
    printf("Archienemigo: %s\n", heroe.ficha.archienemigo);
    printf("Saga:         %s\n", heroe.ficha.saga);
    printf("Vigente:      %s\n", heroe.ficha.estado);
    printf("-----------------------------------------------\n");
}

void consultar_superheroe(const Superheroe lista[], int contador) {
    if (contador == 0) {
        printf("\n[AVISO] El catalogo esta vacio.\n");
        return;
    }

    int opcion, indice = -1;
    printf("\nBuscar por: 1. ID | 2. Nombre\nSeleccione opcion: ");
    opcion = leer_entero();

    if (opcion == 1) {
        printf("Ingrese el ID a buscar: ");
        int id_buscar = leer_entero();
        indice = buscar_por_id(lista, contador, id_buscar);
    } else if (opcion == 2) {
        char nombre_buscar[MAX_NAME];
        printf("Ingrese el Nombre a buscar: ");
        leer_cadena(nombre_buscar, MAX_NAME);
        indice = buscar_por_nombre(lista, contador, nombre_buscar);
    } else {
        printf("[ERROR] Opcion no valida.\n");
        return;
    }

    if (indice != -1) {
        imprimir_detalle_heroe(lista[indice]);
    } else {
        printf("\n[ERROR] Superheroe no encontrado.\n");
    }
}

void actualizar_estado(Superheroe lista[], int contador) {
    if (contador == 0) {
        printf("\n[AVISO] El catalogo esta vacio.\n");
        return;
    }

    printf("\nIngrese el ID del superheroe a modificar: ");
    int id_buscar = leer_entero();
    int indice = buscar_por_id(lista, contador, id_buscar);

    if (indice != -1) {
        printf("\nHeroe encontrado: %s | Estado actual: %s\n", lista[indice].nombre, lista[indice].ficha.estado);
        
        char nuevo_estado[10];
        do {
            printf("Ingrese nuevo estado (SI / NO): ");
            leer_cadena(nuevo_estado, 10);
            
            if (COMPARAR_CADENAS(nuevo_estado, "si") == 0) {
                strcpy(lista[indice].ficha.estado, "SI");
                break;
            } else if (COMPARAR_CADENAS(nuevo_estado, "no") == 0) {
                strcpy(lista[indice].ficha.estado, "NO");
                break;
            } else {
                printf("[ERROR] Entrada invalida. Escriba 'SI' o 'NO'.\n");
            }
        } while (1);
        
        printf("[EXITO] Estado modificado con exito.\n");
    } else {
        printf("\n[ERROR] ID no registrado.\n");
    }
}

// NUEVA FUNCIÓN: Permite editar CUALQUIER propiedad de un superhéroe existente
void editar_superheroe(Superheroe lista[], int contador) {
    if (contador == 0) {
        printf("\n[AVISO] El catalogo esta vacio.\n");
        return;
    }

    printf("\nIngrese el ID del superheroe que desea EDITAR: ");
    int id_buscar = leer_entero();
    int indice = buscar_por_id(lista, contador, id_buscar);

    if (indice == -1) {
        printf("\n[ERROR] Superheroe no encontrado con ese ID.\n");
        return;
    }

    int sub_opcion;
    char buffer_text[150];

    do {
        printf("\n--- MODIFICANDO A: %s (ID: %d) ---\n", lista[indice].nombre, lista[indice].id);
        printf("1. Nombre\n2. Peso\n3. Altura\n4. Ciudad de Origen\n5. Poderes\n6. Debilidades\n7. Archienemigo\n8. Saga\n9. Terminar Edicion\n");
        printf("Seleccione el campo a modificar: ");
        sub_opcion = leer_entero();

        switch (sub_opcion) {
            case 1:
                printf("Nuevo Nombre: ");
                leer_cadena(lista[indice].nombre, MAX_NAME);
                break;
            case 2:
                printf("Nuevo Peso (kg): ");
                lista[indice].peso = leer_float();
                break;
            case 3:
                printf("Nueva Altura (m): ");
                lista[indice].altura = leer_float();
                break;
            case 4:
                printf("Nueva Ciudad de Origen: ");
                leer_cadena(lista[indice].ficha.ciudad_origen, MAX_CITY);
                break;
            case 5:
                printf("Nuevos Poderes: ");
                leer_cadena(lista[indice].ficha.poderes, MAX_POWERS);
                break;
            case 6:
                printf("Nuevas Debilidades: ");
                leer_cadena(lista[indice].ficha.debilidades, MAX_WEAK);
                break;
            case 7:
                printf("Nuevo Archienemigo: ");
                leer_cadena(lista[indice].ficha.archienemigo, MAX_ENEMY);
                break;
            case 8:
                do {
                    printf("Nueva Saga (Marvel, DC Comic, Otro): ");
                    leer_cadena(buffer_text, 30);
                    if (COMPARAR_CADENAS(buffer_text, "marvel") == 0) {
                        strcpy(lista[indice].ficha.saga, "Marvel");
                        break;
                    } else if (COMPARAR_CADENAS(buffer_text, "dc comic") == 0 || COMPARAR_CADENAS(buffer_text, "dc") == 0) {
                        strcpy(lista[indice].ficha.saga, "DC Comic");
                        break;
                    } else if (COMPARAR_CADENAS(buffer_text, "otro") == 0) {
                        strcpy(lista[indice].ficha.saga, "Otro");
                        break;
                    } else {
                        printf("[ERROR] Saga invalida.\n");
                    }
                } while (1);
                break;
            case 9:
                printf("\n[EXITO] Cambios guardados en el registro.\n");
                break;
            default:
                printf("[ERROR] Opcion invalida.\n");
        }
    } while (sub_opcion != 9);
}

// REQUERIMIENTO 5: Eliminar Registro (Libera espacio para permitir nuevos registros)
void eliminar_superheroe(Superheroe lista[], int *contador) {
    if (*contador == 0) {
        printf("\n[AVISO] Catalogo vacio. Nada que eliminar.\n");
        return;
    }

    printf("\nIngrese el ID del superheroe a ELIMINAR: ");
    int id_buscar = leer_entero();
    int indice = buscar_por_id(lista, *contador, id_buscar);

    if (indice != -1) {
        char confirmar[10];
        printf("\n¿Esta completamente seguro de eliminar a %s? Esto liberara un cupo. (SI / NO): ", lista[indice].nombre);
        leer_cadena(confirmar, 10);
        
        if (COMPARAR_CADENAS(confirmar, "si") == 0) {
            // Desplazamiento a la izquierda para sobreescribir el elemento borrado
            for (int i = indice; i < (*contador) - 1; i++) {
                lista[i] = lista[i + 1];
            }
            // Reducir de manera efectiva el contador de elementos globales
            (*contador)--;
            printf("[EXITO] Registro eliminado. Ahora tiene %d/%d espacios ocupados.\n", *contador, MAX_HEROES);
        } else {
            printf("[AVISO] Operacion cancelada.\n");
        }
    } else {
        printf("\n[ERROR] El ID ingresado no existe.\n");
    }
}

// DATOS DE PRUEBA EXIGIDOS: Carga inicial de 8 superhéroes listos para operar
void inicializar_catalogo(Superheroe lista[], int *contador) {
    Superheroe h1 = {10, "Superman", 107.0, 1.91, {"Krypton", "Vuelo, Fuerza, Rayos X", "Kryptonita", "Lex Luthor", "DC Comic", "SI"}};
    Superheroe h2 = {20, "Batman", 95.0, 1.88, {"Gotham", "Intelecto, Artes Marciales", "Ninguna (Humano)", "Joker", "DC Comic", "SI"}};
    Superheroe h3 = {30, "Spider-Man", 75.0, 1.78, {"New York", "Sentido Aracnido, Agilidad", "Inseguridad", "Verde Duende", "Marvel", "SI"}};
    Superheroe h4 = {40, "Iron Man", 90.0, 1.85, {"Long Island", "Armadura de Alta Tecnologia", "Dependencia del Reactor", "Thanos", "Marvel", "NO"}};
    Superheroe h5 = {50, "Wonder Woman", 75.0, 1.83, {"Themyscira", "Fuerza Divina, Lazo Verdad", "Ninguna", "Ares", "DC Comic", "SI"}};
    Superheroe h6 = {60, "Thor", 290.0, 1.98, {"Asgard", "Control del Trueno, Mjolnir", "Arrogancia", "Loki", "Marvel", "SI"}};
    Superheroe h7 = {70, "Flash", 81.0, 1.80, {"Central City", "Supervelocidad", "Falta de calorias", "Reverse Flash", "DC Comic", "SI"}};
    Superheroe h8 = {80, "Wolverine", 136.0, 1.60, {"Cananda", "Factor Curativo, Adamantium", "Magnetismo", "Magneto", "Marvel", "SI"}};

    lista[0] = h1;
    lista[1] = h2;
    lista[2] = h3;
    lista[3] = h4;
    lista[4] = h5;
    lista[5] = h6;
    lista[6] = h7;
    lista[7] = h8;

    *contador = 8; // Setea el inicio del programa en 8 elementos exactamente.
}