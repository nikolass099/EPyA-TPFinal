#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TITULO 100
#define MAX_DESCRIPCION 500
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

// para poder obtener la fecha actual utilizamos el formato dd/mm/aaaa
void generarfechaactual(char *fecha) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(fecha, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

int fechavalida(const char *fecha) {
    int dia, mes, anio;
    char sobra;
    if (sscanf(fecha, "%d/%d/%d %c", &dia, &mes, &anio, &sobra) != 3) {
        return 0;
    }
    if (dia < 1 || dia > 31) return 0;
    if (mes < 1 || mes > 12) return 0;
    if (anio < 1900 || anio > 2100) return 0;
    return 1;
    
    
}
// para poder mostrar la dificultad de las tareas de una forma distinita utilice las astericos.

void mostrarDificultadEstrellas(int dificultad) {
  if (dificultad == 1)      printf("[*  ] facil");
  else if (dificultad == 2) printf("[** ] medio");
  else if (dificultad == 3) printf("[***] difícil");
  else                      printf("[?  ] desconocida");
}

//para guardar y cargar las tareas.

void guardartareas(Tarea *lista, int cantidad) {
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


int leeropcionentero(const char *mensaje) {
    char buffer[32];
    int valor;
    char sobra;

    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        int leidos = sscanf(buffer, "%d %c", &valor, &sobra);
        if (leidos == 1) {
            return valor;
        }
        printf("entrada invalida. por favor, ingrese un numero.");
    }
}

//funciones de menus

void menuedicion(Tarea *t) {
    char *estados[]         = { "", "pendiente", "en progreso", "completada", "cancelada" };
    char *prioridades[]     = { "", "baja", "media", "alta" };
    char *dificultades[]    = { "", "facil", "medio", "dificil" };
    char buffer[MAX_DESCRIPCION];
    char temp[10];
    int len;

    printf("\n-formulario de edicion de tarea-\n");
    
    printf("titulo: (actual: %s): [enter = no cambiar] ", t->titulo);
    fgets(buffer, MAX_TITULO, stdin);
    len = strlen(buffer);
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
            printf("estado actual: invalido.\n");
        }    
        printf("opciones: 1- pendiente, 2- en progreso, 3- completada, 4- cancelada: ");
        fgets(temp, 10, stdin);
        t->estado = atoi(temp);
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
        fgets(temp, 10, stdin);
        t->prioridad = atoi(temp);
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
        fgets(temp, 10, stdin);
        t->dificultad = atoi(temp);
        if (t->dificultad < 1 || t->dificultad > 3) {
            printf("opcion invalida, intente de nuevo\n");
        }
    } while (t->dificultad < 1 || t->dificultad > 3);

 while (1) {
 
    printf("vencimiento (actual: %s) [enter = fecha de hoy]: ", t->vencimiento);
    if (fgets(buffer, 20, stdin) == NULL) break;
    len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    
    if (strlen(buffer) == 0) {
        generarfechaactual(t->vencimiento);
        break;
    
    }if (fechavalida(buffer)){
        strcpy(t->vencimiento, buffer);
        break;
    }
      printf("fecha invalida, usa el formato dd/mm/aaaa para guardarlo.");
 
    }
    generarfechaactual(t->ultima_edicion);
      printf("\n ¡tarea guardada con exito! \n");
           
}

void menudetalles(Tarea *t) {
    printf("\n-Detalles de la tarea-\n");
    
    if (strlen(t->titulo)> 0){
        printf("Titulo: %s\n", t->titulo);
    
    }else{
        printf("titulo: (sin titulo)\n");
    
    }if (strlen(t->descripcion)> 0){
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
    
    printf(" creacion: %s\n", strlen (t->creacion) > 0 ? t->creacion: "(sin fehcha)");

    if (strlen(t->vencimiento) > 0) {
        printf("vencimiento: %s\n", t->vencimiento);
    } else {
        printf("vencimiento: (sin fecha de vencimiento)\n");
    }
    
    printf("Ultima edicion: %s\n", strlen(t->ultima_edicion) > 0 ? t->ultima_edicion : "(sin fecha)");
    
    char buffer[10];
    do {
        printf("\npresione 'e' para editar la tarea o 'v' para volver: \n");
        fgets(buffer, sizeof(buffer), stdin);
        if (buffer[0] == 'e'){
            menuedicion(t);
            break;
        }
        else if (buffer[0] == 'v') {
            break;
        }else {
            printf("opcion invalida, intente de nuevo\n");
        }
    } while (1);
}

void menuagregar(Tarea **lista, int *total) {
    char buffer[20];
    char temp[10];

    *lista = realloc(*lista, sizeof(Tarea) * (*total + 1));
    Tarea *t = &(*lista)[*total];
    memset(t, 0, sizeof(Tarea));

    printf ("\n -agregar nueva tarea-\n");
    
    printf("titulo [enter = sin titulo]: ");
    fgets(t->titulo, MAX_TITULO, stdin);
    int len = strlen(t->titulo);
    if (len > 0 && t->titulo[len-1] == '\n') t->titulo[len-1] = '\0';
    
    printf("descripcion [enter = sin descripcion]: ");
    fgets(t->descripcion, MAX_DESCRIPCION, stdin);
    len = strlen(t->descripcion);
    if (len > 0 && t->descripcion[len-1] == '\n') t->descripcion[len-1] = '\0';
    
    t->estado = 1; // pendiente por defecto
    
   printf("prioridad 1- baja, 2- media, 3- alta: ");
   fgets(temp, 10, stdin);
   int p = atoi(temp);
   if (p < 1 || p > 3) {
    printf("prioridad invalida. Se asignara prioridad baja por defecto.\n");
    t->prioridad = 1;
   } else {
    t->prioridad = p;
   }
   printf("dificultad 1- facil, 2- medio, 3- dificil: ");
   fgets(temp, 10, stdin);
   int d = atoi(temp);
   if (d <1 || d >3) {
    printf("dificultad invalida. Se asignara dificultad media por defecto.\n");
    t->dificultad = 2;
   } else {
    t->dificultad = d;
   }

   while (1) {
   printf("vencimiento (dd/mm/aaaa) [enter = fecha de hoy]: ", t->vencimiento);
   if (fgets(buffer, 20, stdin) == NULL) 
   break;
   len = strlen(buffer);
   if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
  
   if (strlen(buffer) == 0) {
        generarfechaactual(t->vencimiento);
        break;
   }
   if (fechavalida(buffer)) {
        strcpy(t->vencimiento, buffer);
        break;
   }
   printf("fecha invalida. use el formato dd/mm/aaaa (ej: 10/11/2004).\n");
   }

generarfechaactual(t->creacion);     
generarfechaactual(t->ultima_edicion);

    (*total)++;
    guardartareas(*lista, *total);
    printf("\n su tarea se guardo con exito! \n");
}

void menuborrar(Tarea **lista, int *total) {
    if (*total == 0) {
        printf("\nNo hay tareas para borrar.\n");
        return;
    }
    int opcion = leeropcionentero("\ningrese el numero de tarea que desea borrar:");
    if (opcion > 0 && opcion <= *total) {
        for (int i = opcion - 1; i < *total - 1; i++) {
            (*lista)[i] = (*lista)[i + 1];
        }
        (*total)--;
        *lista = realloc(*lista, sizeof(Tarea) * (*total));
        guardartareas(*lista, *total);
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
    char buffer[MAX_TITULO];
    printf("\nIngrese una palabra clave (o presione Enter para mostrar todas): ");
     
    if (fgets(buffer, MAX_TITULO, stdin) != NULL) {
        int len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
        strcpy(clave, buffer);
    }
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
        int opcion = leeropcionentero("\ningrese el numero de la tarea para ver detalles, o 0 para volver al menu principal: ");
        if (opcion > 0 && opcion <= total) {
            menudetalles(&lista[opcion - 1]);
            guardartareas(lista, total);
        }
    }

void menuvertareas(Tarea *lista, int total) {
    if (total == 0) {
        printf("\nNo hay tareas para mostrar.\n");
        return;
    }

    int filtro = leeropcionentero(
        "\n1. Ver todas las tareas\n2. pendientes\n3. en progreso\n4. completadas\n5. canceladas\nIngrese una opcion: ");
    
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

    int opcion = leeropcionentero("\n ingrese el numero de la tarea para ver detalles, o 0 para volver al menu principal:");
     
    if (opcion == 0) {
        return;
    } else if (opcion > 0 && opcion <= total) {
        menudetalles(&lista[opcion - 1]);
        guardartareas(lista, total);
    
    } else {
        printf("numero de tarea invalido. solo hay %d tarea(s). \n", total);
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

        opcion = leeropcionentero("elija una opcion: ");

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
                guardartareas(lista, total);
                break;
            default:
                printf("Opcion invalida, intente de nuevo.\n");
                break;    
        }
    }
    free(lista);
    return 0;
}