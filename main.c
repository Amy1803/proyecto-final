#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALUMNOS_POR_CURSO 15
#define MATRICULA_LEN 15
#define NOMBRE_LEN 30
#define APELLIDO_LEN 30
#define PROFESOR_LEN 50
#define DATA_FILENAME "data.bin"
#define PASS_GRADE 7.0f

/* ESTRUCTURAS */
typedef struct {
    char matricula[MATRICULA_LEN];
    char nombre[NOMBRE_LEN];
    char apellido_p[APELLIDO_LEN];
    char apellido_m[APELLIDO_LEN];
    float calificacion; // usado solo cuando el alumno está inscrito en un curso
} Alumno;

typedef struct {
    char nombre[NOMBRE_LEN];
    char profesor[PROFESOR_LEN];
    int clave;
    int total_inscritos;
    Alumno alumnos[MAX_ALUMNOS_POR_CURSO];
} Curso;

/* ARREGLOS DINÁMICOS (globales para simplificar la interacción en este ejemplo) */
Curso *cursos = NULL;
int cursos_count = 0;
int cursos_capacity = 0;

Alumno *registrados = NULL;
int registrados_count = 0;
int registrados_capacity = 0;

/* FUNCIONES AUXILIARES DE MEMORIA */
void ensure_cursos_capacity() {
    if (cursos_capacity == 0) {
        cursos_capacity = 4;
        cursos = malloc(sizeof(Curso) * cursos_capacity);
    } else if (cursos_count >= cursos_capacity) {
        cursos_capacity *= 2;
        cursos = realloc(cursos, sizeof(Curso) * cursos_capacity);
    }
}

void ensure_registrados_capacity() {
    if (registrados_capacity == 0) {
        registrados_capacity = 8;
        registrados = malloc(sizeof(Alumno) * registrados_capacity);
    } else if (registrados_count >= registrados_capacity) {
        registrados_capacity *= 2;
        registrados = realloc(registrados, sizeof(Alumno) * registrados_capacity);
    }
}

/* LECTURA DE CADENAS (seguras) */
void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t ln = strlen(buffer);
    if (ln > 0 && buffer[ln - 1] == '\n') buffer[ln - 1] = '\0';
}

/* BUSCAR INDICES */
int encontrar_curso_por_clave(int clave) {
    for (int i = 0; i < cursos_count; ++i)
        if (cursos[i].clave == clave) return i;
    return -1;
}

int encontrar_registrado_por_matricula(const char *mat) {
    for (int i = 0; i < registrados_count; ++i)
        if (strcmp(registrados[i].matricula, mat) == 0) return i;
    return -1;
}

/* FUNCIONES PRINCIPALES (mínimo 10 funciones) */

/* 1) Agregar curso */
void agregar_curso() {
    ensure_cursos_capacity();
    Curso c;
    printf("Nombre del curso: ");
    read_line(c.nombre, NOMBRE_LEN);
    printf("Nombre del profesor: ");
    read_line(c.profesor, PROFESOR_LEN);
    printf("Clave (numero entero): ");
    char buf[32];
    read_line(buf, sizeof(buf));
    c.clave = atoi(buf);

    if (encontrar_curso_por_clave(c.clave) != -1) {
        printf("Ya existe un curso con esa clave.\n");
        return;
    }

    c.total_inscritos = 0;
    // inicializar calificaciones en 0
    for (int i = 0; i < MAX_ALUMNOS_POR_CURSO; ++i) {
        c.alumnos[i].calificacion = 0.0f;
        c.alumnos[i].matricula[0] = '\0';
    }

    cursos[cursos_count++] = c;
    printf("Curso agregado correctamente.\n");
}

/* 2) Registrar estudiante (lista global de registrados) */
void registrar_estudiante() {
    ensure_registrados_capacity();
    Alumno a;
    printf("Matricula: ");
    read_line(a.matricula, MATRICULA_LEN);
    if (encontrar_registrado_por_matricula(a.matricula) != -1) {
        printf("Ya existe un estudiante registrado con esa matricula.\n");
        return;
    }
    printf("Nombre: ");
    read_line(a.nombre, NOMBRE_LEN);
    printf("Apellido paterno: ");
    read_line(a.apellido_p, APELLIDO_LEN);
    printf("Apellido materno: ");
    read_line(a.apellido_m, APELLIDO_LEN);
    a.calificacion = 0.0f; // valor por defecto (uso cuando se inscribe)
    registrados[registrados_count++] = a;
    printf("Estudiante registrado correctamente.\n");
}

/* 3) Inscribir estudiante a curso */
void inscribir_estudiante() {
    char mat[MATRICULA_LEN];
    printf("Matricula del estudiante a inscribir: ");
    read_line(mat, MATRICULA_LEN);
    int idx_reg = encontrar_registrado_por_matricula(mat);
    if (idx_reg == -1) {
        printf("El estudiante no está registrado. Debe registrarlo primero.\n");
        return;
    }

    printf("Clave del curso: ");
    char buf[32];
    read_line(buf, sizeof(buf));
    int clave = atoi(buf);
    int idx_curso = encontrar_curso_por_clave(clave);
    if (idx_curso == -1) {
        printf("Curso no encontrado.\n");
        return;
    }

    Curso *c = &cursos[idx_curso];
    if (c->total_inscritos >= MAX_ALUMNOS_POR_CURSO) {
        printf("El curso ya tiene el cupo máximo (%d).\n", MAX_ALUMNOS_POR_CURSO);
        return;
    }

    // verificar si ya inscrito
    for (int i = 0; i < c->total_inscritos; ++i) {
        if (strcmp(c->alumnos[i].matricula, mat) == 0) {
            printf("El alumno ya está inscrito en ese curso.\n");
            return;
        }
    }

    // copiar información del registrado al curso (calificación se pedirá)
    Alumno copia = registrados[idx_reg];
    printf("Calificacion del alumno en el curso (float): ");
    read_line(buf, sizeof(buf));
    float cal = atof(buf);
    if (cal < 0.0f) cal = 0.0f;
    copia.calificacion = cal;

    // añadir al curso
    c->alumnos[c->total_inscritos++] = copia;
    printf("Inscripción realizada correctamente.\n");
}

/* 4) Consultar lista de estudiantes de un curso */
void listar_estudiantes_curso() {
    printf("Clave del curso: ");
    char buf[32];
    read_line(buf, sizeof(buf));
    int clave = atoi(buf);
    int idx = encontrar_curso_por_clave(clave);
    if (idx == -1) {
        printf("Curso no encontrado.\n");
        return;
    }
    Curso *c = &cursos[idx];
    printf("Curso: %s | Profesor: %s | Clave: %d\n", c->nombre, c->profesor, c->clave);
    printf("Total inscritos: %d\n", c->total_inscritos);
    for (int i = 0; i < c->total_inscritos; ++i) {
        Alumno *a = &c->alumnos[i];
        printf("%d) %s %s %s | Matricula: %s | Calificacion: %.2f\n",
               i+1, a->nombre, a->apellido_p, a->apellido_m, a->matricula, a->calificacion);
    }
}

/* 5) Consultar promedio de un curso */
void promedio_curso() {
    printf("Clave del curso: ");
    char buf[32];
    read_line(buf, sizeof(buf));
    int clave = atoi(buf);
    int idx = encontrar_curso_por_clave(clave);
    if (idx == -1) {
        printf("Curso no encontrado.\n");
        return;
    }
    Curso *c = &cursos[idx];
    if (c->total_inscritos == 0) {
        printf("No hay estudiantes inscritos en este curso.\n");
        return;
    }
    float suma = 0.0f;
    for (int i = 0; i < c->total_inscritos; ++i) suma += c->alumnos[i].calificacion;
    printf("Promedio del curso '%s' (clave %d): %.2f\n", c->nombre, c->clave, suma / c->total_inscritos);
}

/* 6) Generar boleta (reporte) de un estudiante: mostrar cursos y calificaciones */
void generar_boleta() {
    char mat[MATRICULA_LEN];
    printf("Matricula del estudiante para generar boleta: ");
    read_line(mat, MATRICULA_LEN);
    int idx_reg = encontrar_registrado_por_matricula(mat);
    if (idx_reg == -1) {
        printf("Estudiante no registrado.\n");
        return;
    }
    printf("Boleta de %s %s %s | Matricula: %s\n",
           registrados[idx_reg].nombre, registrados[idx_reg].apellido_p, registrados[idx_reg].apellido_m, registrados[idx_reg].matricula);
    int encontrado = 0;
    for (int i = 0; i < cursos_count; ++i) {
        Curso *c = &cursos[i];
        for (int j = 0; j < c->total_inscritos; ++j) {
            if (strcmp(c->alumnos[j].matricula, mat) == 0) {
                encontrado = 1;
                printf("Curso: %s | Clave: %d | Profesor: %s | Calificacion: %.2f | %s\n",
                    c->nombre, c->clave, c->profesor, c->alumnos[j].calificacion,
                    (c->alumnos[j].calificacion >= PASS_GRADE) ? "APROBADO" : "REPROBADO");
            }
        }
    }
    if (!encontrado) printf("El alumno no está inscrito en ningún curso.\n");
}

/* 7) Lista de estudiantes registrados (global) */
void listar_registrados() {
    if (registrados_count == 0) {
        printf("No hay estudiantes registrados.\n");
        return;
    }
    for (int i = 0; i < registrados_count; ++i) {
        Alumno *a = &registrados[i];
        printf("%d) %s %s %s | Matricula: %s\n", i+1, a->nombre, a->apellido_p, a->apellido_m, a->matricula);
    }
}

/* 8) Curso con mayor número de aprobados */
void curso_mas_aprobados() {
    if (cursos_count == 0) {
        printf("No hay cursos.\n");
        return;
    }
    int best_idx = -1;
    int best_count = -1;
    for (int i = 0; i < cursos_count; ++i) {
        int aprobados = 0;
        for (int j = 0; j < cursos[i].total_inscritos; ++j)
            if (cursos[i].alumnos[j].calificacion >= PASS_GRADE) aprobados++;
        if (aprobados > best_count) {
            best_count = aprobados;
            best_idx = i;
        }
    }
    if (best_idx == -1) {
        printf("No hay aprobados en ningun curso.\n");
    } else {
        Curso *c = &cursos[best_idx];
        printf("Curso con mayor aprobados: %s (clave %d) | Aprobados: %d\n", c->nombre, c->clave, best_count);
    }
}

/* 9) Guardar datos a archivo (persistencia) - formato binario simple */
void guardar_datos() {
    FILE *f = fopen(DATA_FILENAME, "wb");
    if (!f) {
        perror("Error al abrir archivo para guardar");
        return;
    }
    // guardar registrados
    fwrite(&registrados_count, sizeof(int), 1, f);
    for (int i = 0; i < registrados_count; ++i)
        fwrite(&registrados[i], sizeof(Alumno), 1, f);

    // guardar cursos y sus inscritos
    fwrite(&cursos_count, sizeof(int), 1, f);
    for (int i = 0; i < cursos_count; ++i) {
        // escribir el curso (sin pointers)
        Curso *c = &cursos[i];
        fwrite(c, sizeof(Curso), 1, f);
    }
    fclose(f);
    printf("Datos guardados en '%s'.\n", DATA_FILENAME);
}

/* 10) Cargar datos desde archivo */
void cargar_datos() {
    FILE *f = fopen(DATA_FILENAME, "rb");
    if (!f) {
        // archivo puede no existir: no es error, solo no hay datos previos
        // perror("No se pudo abrir archivo de datos (archivo puede no existir)");
        return;
    }
    // liberar memoria existente si hay
    if (registrados) { free(registrados); registrados = NULL; registrados_capacity = registrados_count = 0; }
    if (cursos) { free(cursos); cursos = NULL; cursos_capacity = cursos_count = 0; }

    int rcount = 0;
    if (fread(&rcount, sizeof(int), 1, f) != 1) { fclose(f); return; }
    registrados_count = 0;
    registrados_capacity = rcount > 0 ? rcount : 8;
    registrados = malloc(sizeof(Alumno) * registrados_capacity);
    for (int i = 0; i < rcount; ++i) {
        Alumno a;
        fread(&a, sizeof(Alumno), 1, f);
        registrados[registrados_count++] = a;
    }

    int ccount = 0;
    if (fread(&ccount, sizeof(int), 1, f) != 1) { fclose(f); return; }
    cursos_count = 0;
    cursos_capacity = ccount > 0 ? ccount : 4;
    cursos = malloc(sizeof(Curso) * cursos_capacity);
    for (int i = 0; i < ccount; ++i) {
        Curso cu;
        fread(&cu, sizeof(Curso), 1, f);
        cursos[cursos_count++] = cu;
    }
    fclose(f);
    printf("Datos cargados desde '%s'.\n", DATA_FILENAME);
}

/* 11) Función para actualizar calificación de un alumno ya inscrito */
void actualizar_calificacion() {
    char mat[MATRICULA_LEN];
    printf("Matricula del alumno: ");
    read_line(mat, MATRICULA_LEN);
    printf("Clave del curso: ");
    char buf[32];
    read_line(buf, sizeof(buf));
    int clave = atoi(buf);
    int idx = encontrar_curso_por_clave(clave);
    if (idx == -1) {
        printf("Curso no encontrado.\n");
        return;
    }
    Curso *c = &cursos[idx];
    for (int i = 0; i < c->total_inscritos; ++i) {
        if (strcmp(c->alumnos[i].matricula, mat) == 0) {
            printf("Calificacion actual: %.2f\n", c->alumnos[i].calificacion);
            printf("Nueva calificacion: ");
            read_line(buf, sizeof(buf));
            c->alumnos[i].calificacion = atof(buf);
            printf("Calificacion actualizada.\n");
            return;
        }
    }
    printf("El alumno no está inscrito en ese curso.\n");
}

/* 12) Mostrar todos los cursos */
void listar_cursos() {
    if (cursos_count == 0) {
        printf("No hay cursos registrados.\n");
        return;
    }
    for (int i = 0; i < cursos_count; ++i) {
        Curso *c = &cursos[i];
        printf("%d) %s | Clave: %d | Profesor: %s | Inscritos: %d\n", i+1, c->nombre, c->clave, c->profesor, c->total_inscritos);
    }
}

/* MENU PRINCIPAL */
void menu() {
    while (1) {
        printf("\n==== Registro Escolar ====\n");
        printf("1) Agregar curso\n");
        printf("2) Registrar estudiante\n");
        printf("3) Inscribir estudiante a curso\n");
        printf("4) Listar estudiantes de un curso\n");
        printf("5) Consultar promedio de un curso\n");
        printf("6) Generar boleta (estudiante)\n");
        printf("7) Listar estudiantes registrados\n");
        printf("8) Curso con mayor aprobados\n");
        printf("9) Guardar datos\n");
        printf("10) Cargar datos\n");
        printf("11) Actualizar calificacion de inscrito\n");
        printf("12) Listar cursos\n");
        printf("0) Salir\n");
        printf("Elija una opcion: ");
        char opb[8];
        read_line(opb, sizeof(opb));
        int op = atoi(opb);
        switch (op) {
            case 1: agregar_curso(); break;
            case 2: registrar_estudiante(); break;
            case 3: inscribir_estudiante(); break;
            case 4: listar_estudiantes_curso(); break;
            case 5: promedio_curso(); break;
            case 6: generar_boleta(); break;
            case 7: listar_registrados(); break;
            case 8: curso_mas_aprobados(); break;
            case 9: guardar_datos(); break;
            case 10: cargar_datos(); break;
            case 11: actualizar_calificacion(); break;
            case 12: listar_cursos(); break;
            case 0:
                printf("Guardando datos antes de salir...\n");
                guardar_datos();
                printf("Saliendo.\n");
                return;
            default:
                printf("Opcion no valida.\n");
        }
    }
}

/* LIBERAR MEMORIA */
void cleanup() {
    if (cursos) free(cursos);
    if (registrados) free(registrados);
}

/* MAIN */
int main() {
    // cargar datos si existen
    cargar_datos();

    // iniciar menu interactivo
    menu();

    cleanup();
    return 0;
}