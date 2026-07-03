#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TITULO 80
#define MAX_DESCRIPCION 400
#define ARCHIVO "tareas.dat"

typedef struct {
    char titulo [MAX_TITULO];
    char descripcion [MAX_DESCRIPCION];
    int estado;// 1: pendiente, 2: en progreso, 3: completada, 4: cancelada
    int prioridad; // 1: baja, 2: media, 3: alta
    int dificultad; // 1: fácil, 2: medio, 3: difícil
    char vencimiento[20]; // fecha de vencimiento
    char creacion[20]; // fecha de creación
    char ultima_edicion[20]; // fecha de última edición
} Tarea;

// para poder obtener la fecha actual utilizamos el formato dd/mm/aa
void generarfechaactual(char *fecha) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(fecha, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

// para poder mostrar la dificultad de las tareas de una forma distinita utilice las astericos.

void mostrarDificultadEstrellas(int dificultad) {
  if (dificultad == 1)      printf("[*  ] facil");
  else if (dificultad == 2) printf("[** ] medio");
  else if (dificultad == 3) printf("[***] difícil");
  else                      printf("[?  ] desconocida");
}

//para guardar y cargar las tareas.

void guardarTareas(Tarea *lista, int cantidad) {
    FILE *f = fopen(ARCHIVO, "wb");
    if (f)  {
        fwrite(&cantidad, sizeof(int), 1, f);
        fwrite(lista,sizeof(Tarea), cantidad, f);
        fclose(f);
    }
}
int cargartareas(Tarea **lista) {
    FILE *f = fopen(ARCHIVO, "rb");
    if (!f) return 0;

    int total;
    if (fread(&total, sizeof(int), 1, f) !=1 
        || total <= 0 
        || total > 10000) {
            fclose(f);
            return 0;
        }
    *lista = malloc(sizeof(Tarea) * total);
    int leidos = fread(*lista, sizeof(Tarea), total, f);
    fclose(f);
    return leidos;
        
    
}

//funciones de menus
void leercamposopcional(char *destino, int max, int usarfechahoy) {
    char buffer[501];
    fgets(buffer, max, stdin);
    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
    if (strlen(buffer) == 0) {
        if (usarfechahoy) {
            generarfechaactual(destino);
            printf(" se utilizo la fecha acual: %s\n", destino);
        } else {
            printf(" no se realizaron cambios\n");
        }
    }else {
        strncpy(destino, buffer, max - 1);
        destino[max - 1] = '\0';
    }
}
void menuedicion(Tarea *t) {
    char *estados[]         = { "", "pendiente", "en progreso", "completada", "cancelada" };
    char *prioridades[]     = { "", "baja", "media", "alta" };
    char *dificultades[]    = { "", "facil", "medio", "dificil" };
    char buffer[MAX_DESCRIPCION];
    int len;

    printf("\n-formulario de edicion de tarea-\n");
    while (getchar() != '\n'); // Limpiar el buffer de entrada antes de leer cadenas
    printf("titulo: (actual: %s): [enter = no cambiar] ", t->titulo);
    fgets(buffer, MAX_TITULO, stdin);
    if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    if (strlen(buffer) > 0) strcpy(t->titulo, buffer);
    printf("descripcion: (actual: %s): [enter = no cambiar] ", t->descripcion);
    fgets(buffer, MAX_DESCRIPCION, stdin);
    len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    if (strlen(buffer) > 0) strcpy(t->descripcion, buffer);

   do { 
        if (t->estado >= 1 && t->estado <= 4) {
            printf("estado actual: %s\n", estados[t->estado]);
        } else {
            printf("estado actual: invalido elegi uno nuevo\n");
        }    
        printf("opciones: 1- pendiente, 2- en progreso, 3- completada, 4- cancelada: ");
        scanf(" %d", &t->estado);
        if (t->estado < 1 || t->estado > 4) {
            printf("opcion invalida, intente de nuevo\n");
        }
    } while (t->estado < 1 || t->estado > 4);

   do {
        if (t->prioridad >= 1 && t->prioridad <= 3) {
            printf("prioridad actual: %s\n", prioridades[t->prioridad]);
        } else {
            printf("prioridad actual: invalida elegi una nueva\n");
        }
        printf("opciones: 1- baja, 2- media, 3- alta: ");
        scanf(" %d", &t->prioridad);
        if (t->prioridad < 1 || t->prioridad > 3) {
            printf("opcion invalida, intente de nuevo\n");
        }
    } while (t->prioridad < 1 || t->prioridad > 3);
   
    do {
        if (t->dificultad >= 1 && t->dificultad <= 3) {
            printf("dificultad actual: %s\n", dificultades[t->dificultad]);
        } else {
            printf("dificultad actual: invalida elegi una nueva\n");
        }
        printf("opciones: 1- facil, 2- medio, 3- dificil: ");
        scanf(" %d", &t->dificultad);
        if (t->dificultad < 1 || t->dificultad > 3) {
            printf("opcion invalida, intente de nuevo\n");
        }
    } while (t->dificultad < 1 || t->dificultad > 3);

    while (getchar() != '\n'); 
    printf("vencimiento (actual: %s) [enter = fecha de hoy]: ", t->vencimiento);
    fgets(buffer, 20, stdin);
    len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    if (strlen(buffer) > 0) strcpy(t->vencimiento, buffer);
    else
    strcpy(t->vencimiento, buffer);

    generarfechaactual(t->ultima_edicion);
    printf("\n ¡tarea guardada con exito! \n");
}

void menudetalles(Tarea *t) {
    printf("\n-Detalles de la tarea-\n");
    printf("Titulo  : %s\n", t->titulo);
    if (strlen(t->descripcion)> 0){
    printf("Descripcion: %s\n", t->descripcion);
}else{
        printf("Descripcion: (sin descripcion)\n"); 
}
    if (t->estado == 1) 
        printf("Estado: pendiente\n");
     else if (t->estado == 2) 
        printf("Estado: en progreso\n");
     else if (t->estado == 3) 
        printf("Estado: completada\n");
     else if (t->estado == 4) 
        printf("Estado: cancelada\n");
     else 
        printf("Estado: desconocido\n");
    
    if (t->prioridad == 1) 
        printf("Prioridad: baja\n");
    else if (t->prioridad == 2) 
        printf("Prioridad: media\n");
    else if (t->prioridad == 3) 
        printf("Prioridad: alta\n");
    else 
        printf("Prioridad: desconocida\n");

    printf("Dificultad: ");
    mostrarDificultadEstrellas(t->dificultad);
    printf("\n");
    
    printf(" creacion: %s\n", t->creacion);

    if (strlen(t->vencimiento) > 0) {
        printf("vencimiento: %s\n", t->vencimiento);
    } else {
        printf("vencimiento: (sin fecha de vencimiento)\n");
    }
    
    printf("Ultima edicion: %s\n", t->ultima_edicion);
    
    char opcion;
    do {
        printf("\npresione 'e' para editar la tarea o 'v' para volver: \n");
        scanf(" %c", &opcion);
        if (opcion != 'e' && opcion != 'v') {
            printf("opcion invalida, intente de nuevo\n");
        }
    } while (opcion != 'e' && opcion != 'v');
    if (opcion == 'e') {
        menuedicion(t);
    } 

}
void menuagregar(Tarea **lista, int *total) {
    char buffer[20];
    

    *lista = realloc(*lista, sizeof(Tarea) * (*total + 1));
    Tarea *t = &(*lista)[*total];
    memset(t, 0, sizeof(Tarea));

    printf ("\n -agregar nueva tarea-\n");

    printf("titulo: ");
    scanf(" %[^\n]", t->titulo);
    
    while (getchar() != '\n'); 
    printf("descripcion [enter = sin descripcion]: ");
    fgets(t->descripcion, MAX_DESCRIPCION, stdin);
    int len = strlen(t->descripcion);
    if (len > 0 && t->descripcion[len-1] == '\n') t->descripcion[len-1] = '\0';
    scanf(" %[^\n]", t->descripcion);
    
    t->estado = 1; // pendiente por defecto
    
   printf("prioridad 1- baja, 2- media, 3- alta: ");
   scanf(" %d", &t->prioridad);
   if (t->prioridad < 1 || t->prioridad > 3) {
    printf("prioridad invalida. Se asignara prioridad baja por defecto.\n");
    t->prioridad = 1;
   }
   printf("dificultad 1- facil, 2- medio, 3- dificil: ");
   scanf(" %d", &t->dificultad);
   if (t->dificultad <1 || t->dificultad >3) {
    printf("dificultad invalida. Se asignara dificultad media por defecto.\n");
    t->dificultad = 2;
   }

   while (getchar() != '\n');
   printf("vencimiento (dd/mm/aaaa) [enter = fecha de hoy]: ");
   fgets(buffer, 20, stdin);
   len = strlen(buffer);
   if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
   if (strlen(buffer) >  0) {
    generarfechaactual(t->vencimiento);
   } else {
    strcpy(t->vencimiento, buffer);
   }
   
   scanf(" %[^\n]", t->vencimiento);

    generarfechaactual(t->creacion);
    strcpy(t->ultima_edicion, t->creacion);
   
    (*total)++;
    guardarTareas(*lista, *total);
    printf("\n ¡tarea guardada con exito! \n");
}

void menuborrar(Tarea **lista, int *total) {
    if (*total == 0) {
        printf("\nNo hay tareas para borrar.\n");
        return;
    }
    printf("\nIngrese el numero de la tarea que desea borrar: ");
    int opcion;
    scanf(" %d", &opcion);
    if (opcion > 0 && opcion <= *total) {
        for (int i = opcion - 1; i < *total - 1; i++) {
            (*lista)[i] = (*lista)[i + 1];
        }
        (*total)--;
        *lista = realloc(*lista, sizeof(Tarea) * (*total));
        guardarTareas(*lista, *total);
        printf("\n ¡tarea borrada con exito! \n");
    } else {
        printf("Opcion invalida.\n");
    }
}

void menulista(Tarea *lista, int total) {
    if (total == 0) {
        printf("\nNo hay tareas para mostrar.\n");
        return;
    }
    char clave[MAX_TITULO];
    printf("\nIngrese una palabra clave (o presione Enter para mostrar todas): ");
    scanf(" %[^\n]", clave);
    char *estados[] = {"", "pendiente", "en progreso", "completada", "cancelada" };

    printf("\nResultados:\n");
    int encontrados = 0;
    for (int i = 0; i < total; i++) {
        if (clave[0] == '\0' 
            || strstr(lista[i].titulo, clave) != NULL 
            || strstr(lista[i].descripcion, clave) != NULL) {
            printf("%d. %-40s [%s]\n", i + 1, lista[i].titulo, estados[lista[i].estado]);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("No se encontraron tareas que coincidan con la palabra clave ingresada.\n");
        return;
    }  
        printf("\nIngrese el numero de la tarea para ver detalles, o 0 para volver al menu principal: ");
        int opcion;
        scanf(" %d", &opcion);
        if (opcion > 0 && opcion <= total) {
            menudetalles(&lista[opcion - 1]);
        }
    
    }

void menuvertareas(Tarea *lista, int total) {
    if (total == 0) {
        printf("\nNo hay tareas para mostrar.\n");
        return;
    }

    int filtro = 0;
    printf("\n1. Ver todas las tareas\n2. pendientes\n3. en progreso\n4. completadas\n5. canceladas\nIngrese una opcion: ");
    scanf(" %d", &filtro);
    if (filtro < 1 || filtro > 5) {
        printf("Opcion invalida, mostrando todas las tareas.\n");
        filtro = 1;
    }
    char *estados[] = {"", "pendiente", "en progreso", "completada", "cancelada"};

    printf("\nLista de tareas:\n");
    for (int i = 0; i < total; i++) {
        if (filtro == 1 || lista[i].estado == filtro - 1) {
            const char *estado_str = (lista[i].estado >= 1 && lista[i].estado <= 4) ?
                estados[lista[i].estado] : "?";
            printf("%d. %-40s [%s]\n", i + 1, lista[i].titulo, estado_str);
                
        }
    }

    printf("\nIngrese el numero de la tarea para ver detalles, o 0 para volver al menu principal: ");
    int opcion;
    scanf(" %d", &opcion);
    if (opcion > 0 && opcion <= total) {
        menudetalles(&lista[opcion - 1]);
        guardarTareas(lista, total);
    }
}
int main() {
    Tarea *lista = NULL;
    int total = cargartareas(&lista);
    int opcion = -1;
    while (opcion != 0) {
        printf("\n-Menu principal-\n");
        printf("1. ver mis tareas\n");
        printf("2. buscar tarea\n");
        printf("3. agregar tarea\n");
        printf("4. borrar tarea\n");
        printf("0. guardar y salir\n");

        if (scanf(" %d", &opcion) != 1) {
            printf("Entrada invalida. Por favor, ingrese un numero.\n");
            while (getchar() != '\n'); // Limpiar el buffer de entrada
            continue;
        }
        switch (opcion) {
            case 1:
                menuvertareas(lista, total);
                break;
            case 2:
                menulista(lista, total);
                break;
            case 3:
                menuagregar(&lista, &total);
                break;
            case 4:
                menuborrar(&lista, &total);
                break;    
            case 0:
                printf("guardando y saliendo del programa...\n");    
                guardarTareas(lista, total);
                break;
            default:
                printf("Opcion invalida, intente de nuevo.\n");
                break;    
        }
    }
    free(lista);
    return 0;
}