#include <iostream>
#include <string>
using namespace std;

// TEMA 2: Estructuras aplicadas a registros academicos.
// Autora: APAZA CONDORI DIANA MARIBEL - 257074

// 1. Definir el tipo compuesto. El punto y coma es obligatorio.
struct Estudiante {
    int codigo;
    string nombre;
    double notas[3];
    double promedio;
};

// 2. Referencia: actualizar el promedio del registro original.
void calcularPromedio(Estudiante &e) {
    e.promedio = (e.notas[0] + e.notas[1] + e.notas[2]) / 3.0;
}

// 3. Referencia constante: leer sin copiar ni modificar el registro.
void mostrar(const Estudiante &e) {
    cout << e.codigo << " | " << e.nombre << " | Notas: ";
    for (int i = 0; i < 3; i++) cout << e.notas[i] << " ";
    cout << "| Promedio: " << e.promedio << '\n';
}

// 4. Busqueda lineal por el campo codigo; -1 indica que no existe.
int buscar(const Estudiante g[], int n, int codigo) {
    for (int i = 0; i < n; i++) {
        if (g[i].codigo == codigo) return i;
    }
    return -1;
}

// Descarta el resto de una linea; recupera entradas no numericas.
void limpiarEntrada() {
    if (cin.eof()) return;
    cin.clear();
    string resto;
    getline(cin, resto);
}

// 5. Registrar: n se pasa por referencia para actualizar la cantidad.
void registrar(Estudiante g[], int &n, int capacidad) {
    if (n >= capacidad) {
        cout << "Registro lleno.\n";
        return;
    }

    // Capturar en una variable temporal: no guardar datos incompletos.
    Estudiante e = {};
    cout << "Codigo: ";
    if (!(cin >> e.codigo) || e.codigo <= 0) {
        limpiarEntrada();
        cout << "Codigo invalido.\n";
        return;
    }
    limpiarEntrada();
    if (buscar(g, n, e.codigo) != -1) {
        cout << "El codigo ya existe.\n";
        return;
    }

    cout << "Nombres y apellidos: ";
    if (!getline(cin, e.nombre) ||
        e.nombre.find_first_not_of(" \t") == string::npos) {
        cout << "Nombre invalido.\n";
        return;
    }
    for (int i = 0; i < 3; i++) {
        cout << "Nota " << i + 1 << " (0-20): ";
        if (!(cin >> e.notas[i]) ||
            !(e.notas[i] >= 0 && e.notas[i] <= 20)) {
            limpiarEntrada();
            cout << "Nota invalida. Registro cancelado.\n";
            return;
        }
    }
    limpiarEntrada();

    // Calcular y copiar el registro completo al arreglo.
    calcularPromedio(e);
    g[n] = e;
    n++;
    cout << "Estudiante registrado correctamente.\n";
}

int main() {
    // 6. Arreglo fijo: cada elemento representa un registro completo.
    const int CAPACIDAD = 50;
    Estudiante grupo[CAPACIDAD] = {
        {101, "Rosa Quispe", {15, 16, 17}, 0},
        {102, "Luis Mamani", {8, 10, 9}, 0}
    };
    int n = 2;
    for (int i = 0; i < n; i++) calcularPromedio(grupo[i]);

    cout.setf(ios::fixed);
    cout.precision(2);

    // 7. Menu: registrar, listar, consultar o salir.
    int opcion;
    do {
        cout << "\n=== GESTION DE REGISTROS ACADEMICOS ===\n"
             << "1. Registrar estudiante\n"
             << "2. Mostrar registros\n"
             << "3. Consultar por codigo\n"
             << "0. Salir\nOpcion: ";
        if (!(cin >> opcion)) {
            if (cin.eof()) break;
            limpiarEntrada();
            cout << "Opcion invalida.\n";
            opcion = -1;
            continue;
        }
        limpiarEntrada();
        if (opcion == 1) {
            registrar(grupo, n, CAPACIDAD);
        } else if (opcion == 2) {
            cout << "Total de estudiantes: " << n << '\n';
            for (int i = 0; i < n; i++) mostrar(grupo[i]);
        } else if (opcion == 3) {
            int codigo;
            cout << "Codigo a consultar: ";
            if (!(cin >> codigo)) {
                limpiarEntrada();
                cout << "Codigo invalido.\n";
                continue;
            }
            limpiarEntrada();
            int pos = buscar(grupo, n, codigo);
            if (pos == -1) cout << "Estudiante no encontrado.\n";
            else mostrar(grupo[pos]);
        } else if (opcion == 0) {
            cout << "Fin del programa.\n";
        } else {
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 0 && !cin.eof());
    return 0;
}
