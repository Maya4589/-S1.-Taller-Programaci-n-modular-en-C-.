#include <cstdio>
#include <string>
#include <algorithm>

using namespace std;

//Profe, me ayude en varias partes con IA, ya que no entendia ciertas cosas.


// Estructura original
struct Equipo {
    string nombre;
    int partidosJugados;
    int partidosGanados;
    int partidosEmpatados;
    int partidosPerdidos;
    int puntos;
};

//  Fase 1: Reconstrucción de la información 
void reconstruirDatos(Equipo equipos[], int numEquipos) {
    for (int i = 0; i < numEquipos; i++) {
        equipos[i].partidosEmpatados = equipos[i].puntos - (3 * equipos[i].partidosGanados);
        equipos[i].partidosPerdidos = equipos[i].partidosJugados - equipos[i].partidosGanados - equipos[i].partidosEmpatados;
    }
}

// Funciones auxiliares para imprimir 
void imprimirCabeceraTabla() {
    printf("\n----------------------------------------------------------------------\n");
    printf("%-25s %-5s %-5s %-5s %-5s %-5s\n", "Nombre del Equipo", "PJ", "PG", "PE", "PP", "Pts");
    printf("----------------------------------------------------------------------\n");
}

void imprimirEquipo(const Equipo& eq) {
    // Usamos .c_str() para convertir std::string a un formato que printf (%s) entienda
    printf("%-25s %-5d %-5d %-5d %-5d %-5d\n", 
           eq.nombre.c_str(), eq.partidosJugados, eq.partidosGanados, 
           eq.partidosEmpatados, eq.partidosPerdidos, eq.puntos);
}

// Fase 3: Visualización y ordenamiento 
bool compMayorMenor(const Equipo& a, const Equipo& b) { return a.puntos > b.puntos; }
void mostrarTablaMayorMenor(Equipo equipos[], int numEquipos) {
    sort(equipos, equipos + numEquipos, compMayorMenor);
    printf("\n--- TABLA DE POSICIONES (MAYOR A MENOR PUNTUACION) ---");
    imprimirCabeceraTabla();
    for (int i = 0; i < numEquipos; i++) {
        imprimirEquipo(equipos[i]);
    }
}

bool compMenorMayor(const Equipo& a, const Equipo& b) { return a.puntos < b.puntos; }
void mostrarTablaMenorMayor(Equipo equipos[], int numEquipos) {
    sort(equipos, equipos + numEquipos, compMenorMayor);
    printf("\n--- TABLA DE POSICIONES (MENOR A MAYOR PUNTUACION) ---");
    imprimirCabeceraTabla();
    for (int i = 0; i < numEquipos; i++) {
        imprimirEquipo(equipos[i]);
    }
}

// Fase 4: Búsquedas y estadísticas 
void mostrarMasEmpates(const Equipo equipos[], int numEquipos) {
    if (numEquipos == 0) return;
    int maxEmpates = equipos[0].partidosEmpatados;
    int indiceMax = 0;
    
    for (int i = 1; i < numEquipos; i++) {
        if (equipos[i].partidosEmpatados > maxEmpates) {
            maxEmpates = equipos[i].partidosEmpatados;
            indiceMax = i;
        }
    }
    printf("\n--- EQUIPO CON MAS EMPATES ---\n");
    imprimirCabeceraTabla();
    imprimirEquipo(equipos[indiceMax]);
}

void buscarEquipoInfo(const Equipo equipos[], int numEquipos) {
    char buffer[100];
    printf("\nIngrese el nombre exacto del equipo que desea buscar: ");
    scanf(" %[^\n]", buffer); 
    string nombreBuscado(buffer);
    
    bool encontrado = false;
    for (int i = 0; i < numEquipos; i++) {
        if (equipos[i].nombre == nombreBuscado) {
            printf("\n--- INFORMACION DEL EQUIPO ENCONTRADA ---\n");
            imprimirCabeceraTabla();
            imprimirEquipo(equipos[i]);
            encontrado = true;
            break;
        }
    }
    
    if (!encontrado) {
        printf("\nAdvertencia: No se encontro ningun equipo con el nombre '%s'.\n", nombreBuscado.c_str());
    }
}

// Fase 5: Inserción segura de datos 
bool verificarConsistencia(int jugados, int ganados, int empatados, int perdidos, int puntos) {
    bool reglaPuntos = puntos == ((3 * ganados) + (1 * empatados));
    bool reglaPartidos = jugados == (ganados + empatados + perdidos);
    return reglaPuntos && reglaPartidos;
}

void agregarNuevoEquipo(Equipo equipos[], int& numEquipos, const int MAX_EQUIPOS) {
    if (numEquipos >= MAX_EQUIPOS) {
        printf("\nError: Se ha alcanzado el limite maximo de 20 equipos (4 equipos nuevos).\n");
        return;
    }

    Equipo nuevoEquipo;
    char buffer[100];
    
    printf("\n--- AGREGAR NUEVO EQUIPO ---\n");
    printf("Nombre del equipo: ");
    scanf(" %[^\n]", buffer);
    nuevoEquipo.nombre = buffer;
    
    printf("Partidos Jugados: "); scanf("%d", &nuevoEquipo.partidosJugados);
    printf("Partidos Ganados: "); scanf("%d", &nuevoEquipo.partidosGanados);
    printf("Partidos Empatados: "); scanf("%d", &nuevoEquipo.partidosEmpatados);
    printf("Partidos Perdidos: "); scanf("%d", &nuevoEquipo.partidosPerdidos);
    printf("Puntos Totales: "); scanf("%d", &nuevoEquipo.puntos);

    if (verificarConsistencia(nuevoEquipo.partidosJugados, nuevoEquipo.partidosGanados, 
                              nuevoEquipo.partidosEmpatados, nuevoEquipo.partidosPerdidos, 
                              nuevoEquipo.puntos)) {
        equipos[numEquipos] = nuevoEquipo;
        numEquipos++;
        printf("\n¡Exito! El equipo se ha guardado correctamente.\n");
    } else {
        printf("\n¡ADVERTENCIA! Los datos ingresados son INCONSISTENTES.\n");
        printf("Revisa que los puntos y los partidos cuadren matematicamente.\n");
        printf("No se ha guardado el equipo.\n");
    }
}

int main() {
    const int MAX_EQUIPOS = 20; 
    int numEquipos = 16;
    
    Equipo equipos[MAX_EQUIPOS] = {
        {"Andromeda FC",12,4,0,0,13},
        {"Vulcano Academia",11,2,0,0,10},
        {"Orion Confederacion",11,4,0,0,14},
        {"Sirio Estrellas",10,6,0,0,20},
        {"Caronte Titanes",11,1,0,0,6},
        {"Quiron Cometas",10,5,0,0,17},
        {"Pegaso Pulsares",11,7,0,0,24},
        {"Osos Cosmicos",11,5,0,0,18},
        {"Via Lactea Nomadas",11,6,0,0,20},
        {"Leonidas FC",11,5,0,0,16},
        {"Cangrejo Fortaleza",11,4,0,0,16},
        {"Cefeo Cumulo",11,3,0,0,14},
        {"Atletico Interestelar",11,4,0,0,16},
        {"Deportivo Galactico",11,2,0,0,8},
        {"Estrella Estelar",11,5,0,0,17},
        {"Inter Galaxia",10,2,0,0,10}
    };

    // 1. Reconstruir los datos antes de operar
    reconstruirDatos(equipos, numEquipos);

    int opcion;
    do {
        printf("\n=============================================\n");
        printf("  TORNEO DE FUTBOL INTERGALACTICO  \n");
        printf("=============================================\n");
        printf("1. Mostrar posiciones (Mayor a Menor puntos)\n");
        printf("2. Mostrar posiciones (Menor a Mayor puntos)\n");
        printf("3. Ver equipo con mas empates\n");
        printf("4. Buscar informacion de un equipo especifico\n");
        printf("5. Agregar un nuevo equipo (Max 4)\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        
        // Validación básica de entrada
        if (scanf("%d", &opcion) != 1) {
            while(getchar() != '\n'); // Limpiar el buffer si introducen letras
            opcion = 0;
        }

        switch(opcion) {
            case 1: mostrarTablaMayorMenor(equipos, numEquipos); break;
            case 2: mostrarTablaMenorMayor(equipos, numEquipos); break;
            case 3: mostrarMasEmpates(equipos, numEquipos); break;
            case 4: buscarEquipoInfo(equipos, numEquipos); break;
            case 5: agregarNuevoEquipo(equipos, numEquipos, MAX_EQUIPOS); break;
            case 6: printf("\nSaliendo del sistema. ¡Hasta pronto!\n"); break;
            default: printf("\nOpcion invalida. Intente de nuevo.\n");
        }
    } while (opcion != 6);

    return 0;
}