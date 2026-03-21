// Universidad Estatal a Distancia
// Escuela de Ciencias Exactas y Naturales
// Carrera Ingeniería Informática
// Cátedra de Tecnología de Sistemas
// Nombre y código de la asignatura: 00831 Introducción a la Programación
// Profesor: Kenneth Gutiérrez Rodríguez
// Título: Proyecto 2
// Estudiante: César Antonio Rodríguez Solórzano
// Sede Universitaria: 1 San José
// Segundo cuatrimestre 2025

// Descripción: Este programa gestiona un sistema de registro de estudiantes y calificaciones,
// cumpliendo con los requerimientos del Proyecto 2. Utiliza estructuras, vectores, funciones,
// y manejo de archivos (estudiantes.txt y notas.txt) para almacenar datos permanentemente.
// Valida cédulas de 10 dígitos numéricos, notas entre 0 y 100 con dos decimales, y prohíbe
// campos vacíos. Implementa un menú con 7 opciones: registro de estudiantes, ingreso de
// calificaciones, modificación de datos, modificación de notas, eliminación de registros,
// reporte de estudiantes y salida. Incluye validaciones de S/N y soporte UTF-8 para tildes y ñ.

#include <iostream>    // Para entrada/salida estándar
#include <cstdlib>     // Para system("cls")
#include <cctype>      // Para toupper()
#include <fstream>     // Para manejo de archivos
#include <vector>      // Para vectores
#include <string>      // Para strings
#include <iomanip>     // Para setprecision, fixed
#include <locale.h>    // Para setlocale
#include <windows.h>   // Para SetConsoleCP y SetConsoleOutputCP
#include <sstream>     // Para stringstream
#include <stdexcept>   // Para excepciones
#include <limits>      // Para numeric_limits
#include <algorithm>   // Para find_if
#include <codecvt>     // Para conversión de UTF-8
#include <locale>      // Para manipulación de locales

using namespace std;

// Estructuras de datos
struct Estudiante { // Uso de struct basado en el ejemplo indicado por el tutor Brayner Salmeron en este video. https://youtu.be/88VSHdwHb-U?t=4633
    string cedula;
    string nombres;
    string provincia;
    string canton;
    string distrito;
    int edad;
    int genero; // 1 = Masculino, 2 = Femenino, 3 = Otro
};

struct Materia {
    string nombre;
    float notaProyecto1;
    float notaProyecto2;
    float ensayo;
    float foro;
    float defensa;
    float promedio;
    string estado;
};

struct NotasEstudiante {
    string cedula;
    vector<Materia> materias; // Vector para flexibilidad en el número de materias
};

// Vectores para almacenar datos en memoria
vector<Estudiante> estudiantes;
vector<NotasEstudiante> notas;

// Prototipos de funciones
void imprimirMenu();
bool existeCedula(const string& cedula);
bool validarCedula(const string& cedula);
void registrarEstudiante();
int contarMateriasEstudiante(const string& cedula);
void ingresarCalificaciones();
void cargarDatosEstudiantes();
void cargarDatosNotas();
void modificarDatosEstudiante();
void modificarNotasEstudiante();
void eliminarRegistroEstudiante();
void reporteEstudiantes();
void actualizarArchivoEstudiantes();
void actualizarArchivoNotas();

int main() {
    // Configurar locale para soporte UTF-8 y español uso de esta configuración sugerido por tutoría, luego se ajustó porque tildes hacián caer el programa https://youtu.be/gblDI6xizdQ?t=2349
    setlocale(LC_ALL, "es_CR.UTF-8"); // Locale español de Costa Rica con UTF-8
    // Forzar UTF-8 en la consola de Windows
    SetConsoleCP(CP_UTF8); // Entrada UTF-8 (65001)
    SetConsoleOutputCP(CP_UTF8); // Salida UTF-8 (65001)

    // Asegurar que la consola use UTF-8 para salida
    wcout.imbue(locale(locale(""), new codecvt_utf8<wchar_t>));

    // Cargar datos al iniciar
    cargarDatosEstudiantes();
    cargarDatosNotas();

    int opcion;
    do {
        imprimirMenu();
        while (!(cin >> opcion) || opcion < 1 || opcion > 7) {
            cout << "Opción inválida, vuelva a intentarlo: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        system("cls");
        switch (opcion) {
            case 1:
                registrarEstudiante();
                break;
            case 2:
                ingresarCalificaciones();
                break;
            case 3:
                modificarDatosEstudiante();
                break;
            case 4:
                modificarNotasEstudiante();
                break;
            case 5:
                eliminarRegistroEstudiante();
                break;
            case 6:
                reporteEstudiantes();
                break;
            case 7:
                cout << "El programa ha sido cerrado exitosamente." << endl;
                break;
        }
    } while (opcion != 7);
    return 0;
}

void imprimirMenu() {
    system("cls");
    cout << "=========== MENÚ PRINCIPAL ===========\n";
    cout << "1. Registrar estudiante\n";
    cout << "2. Ingresar calificaciones\n";
    cout << "3. Modificar datos estudiante\n";
    cout << "4. Modificar registro de notas estudiante\n";
    cout << "5. Eliminar registro de estudiante\n";
    cout << "6. Reporte de estudiantes\n";
    cout << "7. Salir del programa\n";
    cout << "Seleccione una opción: ";
}

// Verifica si la cédula existe en estudiantes.txt
bool existeCedula(const string& cedula) {
    ifstream fEst("estudiantes.txt");
    if (!fEst.is_open()) return false;
    fEst.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
    string linea;
    while (getline(fEst, linea)) {
        stringstream ss(linea);
        string ced;
        getline(ss, ced, ';');
        if (ced == cedula) {
            fEst.close();
            return true;
        }
    }
    fEst.close();
    return false;
}

// Valida que la cédula tenga 10 dígitos numéricos
bool validarCedula(const string& cedula) {
    if (cedula.length() != 10) return false;
    for (char c : cedula) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// Registra un nuevo estudiante con validaciones y guarda en archivo
void registrarEstudiante() {
    Estudiante estudiante;
    cout << "Ingrese cédula (10 dígitos): ";
    getline(cin, estudiante.cedula);
    if (estudiante.cedula.empty() || !validarCedula(estudiante.cedula) || existeCedula(estudiante.cedula)) {
        cout << "Cédula inválida (debe tener exactamente 10 dígitos numéricos) o ya registrada." << endl;
        system("pause");
        return;
    }
    do {
        cout << "Ingrese nombre completo (nombre y dos apellidos): ";
        getline(cin, estudiante.nombres);
    } while (estudiante.nombres.empty());
    do {
        cout << "Provincia: ";
        getline(cin, estudiante.provincia);
    } while (estudiante.provincia.empty());
    do {
        cout << "Cantón: ";
        getline(cin, estudiante.canton);
    } while (estudiante.canton.empty());
    do {
        cout << "Distrito: ";
        getline(cin, estudiante.distrito);
    } while (estudiante.distrito.empty());
    do {
        cout << "Edad (18-100): ";
        cin >> estudiante.edad;
        if (cin.fail() || estudiante.edad < 18 || estudiante.edad > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Edad inválida." << endl;
            estudiante.edad = -1;
        }
    } while (estudiante.edad < 0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do {
        cout << "Género (1=Masculino, 2=Femenino, 3=Otro): ";
        cin >> estudiante.genero;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } while (estudiante.genero < 1 || estudiante.genero > 3);
    estudiantes.push_back(estudiante);
    ofstream fEst("estudiantes.txt", ios::app);
    if (fEst.is_open()) {
        fEst.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Escribir como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
        fEst << estudiante.cedula << ";" << estudiante.nombres << ";" << estudiante.provincia << ";"
             << estudiante.canton << ";" << estudiante.distrito << ";" << estudiante.edad << ";" << estudiante.genero << "\n";
        fEst.close();
        cout << "Estudiante registrado con éxito en estudiantes.txt." << endl;
    } else {
        cout << "Error al abrir estudiantes.txt para escritura." << endl;
    }
    system("pause");
}

// Cuenta cuántas materias tiene registrado un estudiante en notas.txt
int contarMateriasEstudiante(const string& cedula) {
    ifstream fNot("notas.txt");
    if (!fNot.is_open()) return 0;
    fNot.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Leer como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
    string linea;
    int contador = 0;
    while (getline(fNot, linea)) {
        stringstream ss(linea);
        string ced;
        getline(ss, ced, ';');
        if (ced == cedula) {
            contador++;
        }
    }
    fNot.close();
    return contador;
}

// Ingresa las calificaciones de hasta 3 materias y guarda en archivo
void ingresarCalificaciones() {
    string cedula;
    bool continuar;
    do {
        continuar = false;
        cout << "Ingrese cédula del estudiante (10 dígitos): ";
        getline(cin, cedula);
        if (cedula.empty() || !validarCedula(cedula)) {
            cout << "Cédula inválida (debe tener exactamente 10 dígitos numéricos)." << endl;
            system("pause");
            return;
        }
        if (!existeCedula(cedula)) {
            cout << "Estudiante no registrado." << endl;
            string respuesta;
            do {
                cout << "¿Desea ingresar otra cédula? (S/N): ";
                getline(cin, respuesta);
                if (respuesta.length() == 1 && toupper(respuesta[0]) == 'S') {
                    continuar = true;
                    break;
                } else if (respuesta.length() == 1 && toupper(respuesta[0]) == 'N') {
                    return;
                } else {
                    cout << "Respuesta inválida. Ingrese S o N." << endl;
                }
            } while (true);
        }
    } while (continuar);

    if (contarMateriasEstudiante(cedula) >= 3) {
        cout << "Ya tiene 3 materias registradas." << endl;
        system("pause");
        return;
    }

    NotasEstudiante notasEstudiante;
    notasEstudiante.cedula = cedula;
    int materiasRestantes = 3 - contarMateriasEstudiante(cedula);
    for (int i = 0; i < materiasRestantes; ++i) {
        Materia materia;
        do {
            cout << "Materia " << i + 1 << ": ";
            getline(cin, materia.nombre);
        } while (materia.nombre.empty());

        do {
            cout << "Proyecto 1 (0-100): ";
            cin >> materia.notaProyecto1;
            if (cin.fail() || materia.notaProyecto1 < 0 || materia.notaProyecto1 > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
                materia.notaProyecto1 = -1;
            }
        } while (materia.notaProyecto1 < 0);

        do {
            cout << "Proyecto 2 (0-100): ";
            cin >> materia.notaProyecto2;
            if (cin.fail() || materia.notaProyecto2 < 0 || materia.notaProyecto2 > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
                materia.notaProyecto2 = -1;
            }
        } while (materia.notaProyecto2 < 0);

        do {
            cout << "Ensayo (0-100): ";
            cin >> materia.ensayo;
            if (cin.fail() || materia.ensayo < 0 || materia.ensayo > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
                materia.ensayo = -1;
            }
        } while (materia.ensayo < 0);

        do {
            cout << "Foro (0-100): ";
            cin >> materia.foro;
            if (cin.fail() || materia.foro < 0 || materia.foro > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
                materia.foro = -1;
            }
        } while (materia.foro < 0);

        do {
            cout << "Defensa (0-100): ";
            cin >> materia.defensa;
            if (cin.fail() || materia.defensa < 0 || materia.defensa > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
                materia.defensa = -1;
            }
        } while (materia.defensa < 0);

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
       materia.promedio = (materia.notaProyecto1 * 0.1f + materia.notaProyecto2 * 0.2f + materia.ensayo * 0.3f
                    + materia.defensa * 0.3f + materia.foro * 0.1f) / 10.0f;
        materia.estado = (materia.promedio >= 7.0 ? "Aprobó" :
                         (materia.promedio >= 5.0 ? "Reposición" : "Reprobó"));
        notasEstudiante.materias.push_back(materia);

        if (i < materiasRestantes - 1) {
            string respuesta;
            do {
                cout << "¿Desea pasar a la siguiente materia después de Materia " << i + 1 << "? (S/N): ";
                getline(cin, respuesta);
                if (respuesta.length() == 1 && (toupper(respuesta[0]) == 'S' || toupper(respuesta[0]) == 'N')) {
                    break;
                } else {
                    cout << "Respuesta inválida. Ingrese S o N." << endl;
                }
            } while (true);
            if (toupper(respuesta[0]) == 'N') {
                break; // salir del for anticipadamente
            }
        }
    }

    if (!notasEstudiante.materias.empty()) {
        auto notaIter = find_if(notas.begin(), notas.end(),
                                [&cedula](const NotasEstudiante& n) { return n.cedula == cedula; });
        if (notaIter == notas.end()) {
            notas.push_back(notasEstudiante);
        } else {
            notaIter->materias.insert(notaIter->materias.end(), notasEstudiante.materias.begin(), notasEstudiante.materias.end());
        }

        ofstream fNot("notas.txt");
        if (fNot.is_open()) {
            fNot.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Escribir como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
            for (const auto& n : notas) {
                for (const auto& m : n.materias) {
                    fNot << n.cedula << ";" << m.nombre << ";" << fixed << setprecision(2)
                         << m.notaProyecto1 << ";" << m.notaProyecto2 << ";" << m.ensayo << ";"
                         << m.foro << ";" << m.defensa << ";" << m.promedio << ";" << m.estado << "\n";
                }
            }
            fNot.close();
            cout << "Calificaciones guardadas en notas.txt." << endl;
        } else {
            cout << "Error al abrir notas.txt para escritura." << endl;
        }
    }
    system("pause");
}

// Modifica datos de estudiante (edad y residencia)
void modificarDatosEstudiante() {
    string cedula;
    bool continuar;
    do {
        continuar = false;
        cout << "Ingrese cédula del estudiante (10 dígitos): ";
        getline(cin, cedula);
        if (cedula.empty() || !validarCedula(cedula)) {
            cout << "Cédula inválida (debe tener exactamente 10 dígitos numéricos)." << endl;
            system("pause");
            return;
        }
        if (!existeCedula(cedula)) {
            cout << "Estudiante no registrado." << endl;
            string respuesta;
            do {
                cout << "¿Desea ingresar otra cédula? (S/N): ";
                getline(cin, respuesta);
                if (respuesta.length() == 1 && toupper(respuesta[0]) == 'S') {
                    continuar = true;
                    break;
                } else if (respuesta.length() == 1 && toupper(respuesta[0]) == 'N') {
                    return;
                } else {
                    cout << "Respuesta inválida. Ingrese S o N." << endl;
                }
            } while (true);
        }
    } while (continuar);

    auto estIter = find_if(estudiantes.begin(), estudiantes.end(),
                           [&cedula](const Estudiante& e) { return e.cedula == cedula; });
    if (estIter == estudiantes.end()) {
        cout << "Error al encontrar estudiante en memoria." << endl;
        system("pause");
        return;
    }

    Estudiante& estudiante = *estIter;
    cout << "Datos actuales del estudiante:\n";
    cout << "Nombre: " << estudiante.nombres << "\n";
    cout << "Edad: " << estudiante.edad << "\n";
    cout << "Provincia: " << estudiante.provincia << "\n";
    cout << "Cantón: " << estudiante.canton << "\n";
    cout << "Distrito: " << estudiante.distrito << "\n";

    do {
        cout << "Nueva edad (18-100): ";
        cin >> estudiante.edad;
        if (cin.fail() || estudiante.edad < 18 || estudiante.edad > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Edad inválida." << endl;
            estudiante.edad = -1;
        }
    } while (estudiante.edad < 0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do {
        cout << "Nueva provincia: ";
        getline(cin, estudiante.provincia);
    } while (estudiante.provincia.empty());
    do {
        cout << "Nuevo cantón: ";
        getline(cin, estudiante.canton);
    } while (estudiante.canton.empty());
    do {
        cout << "Nuevo distrito: ";
        getline(cin, estudiante.distrito);
    } while (estudiante.distrito.empty());

    ofstream fEst("estudiantes.txt");
    if (fEst.is_open()) {
        fEst.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Escribir como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
        for (const auto& est : estudiantes) {
            fEst << est.cedula << ";" << est.nombres << ";" << est.provincia << ";"
                 << est.canton << ";" << est.distrito << ";" << est.edad << ";" << est.genero << "\n";
        }
        fEst.close();
        cout << "Datos del estudiante actualizados con éxito." << endl;
    } else {
        cout << "Error al abrir estudiantes.txt para escritura." << endl;
    }
    system("pause");
}

// Modifica notas de una materia específica
void modificarNotasEstudiante() {
    string cedula;
    bool continuar;
    do {
        continuar = false;
        cout << "Ingrese cédula del estudiante (10 dígitos): ";
        getline(cin, cedula);
        if (cedula.empty() || !validarCedula(cedula)) {
            cout << "Cédula inválida (debe tener exactamente 10 dígitos numéricos)." << endl;
            system("pause");
            return;
        }
        if (!existeCedula(cedula)) {
            cout << "Estudiante no registrado." << endl;
            string respuesta;
            do {
                cout << "¿Desea ingresar otra cédula? (S/N): ";
                getline(cin, respuesta);
                if (respuesta.length() == 1 && toupper(respuesta[0]) == 'S') {
                    continuar = true;
                    break;
                } else if (respuesta.length() == 1 && toupper(respuesta[0]) == 'N') {
                    return;
                } else {
                    cout << "Respuesta inválida. Ingrese S o N." << endl;
                }
            } while (true);
        }
    } while (continuar);

    auto notaIter = find_if(notas.begin(), notas.end(),
                            [&cedula](const NotasEstudiante& n) { return n.cedula == cedula; });
    if (notaIter == notas.end() || notaIter->materias.empty()) {
        cout << "No hay materias registradas para este estudiante." << endl;
        system("pause");
        return;
    }

    NotasEstudiante& notasEstudiante = *notaIter;
    cout << "Materias registradas:\n";
    for (size_t i = 0; i < notasEstudiante.materias.size(); ++i) {
        cout << i + 1 << ". " << notasEstudiante.materias[i].nombre << "\n";
        cout << "  Proyecto 1: " << fixed << setprecision(2) << notasEstudiante.materias[i].notaProyecto1 << "\n";
        cout << "  Proyecto 2: " << notasEstudiante.materias[i].notaProyecto2 << "\n";
        cout << "  Ensayo: " << notasEstudiante.materias[i].ensayo << "\n";
        cout << "  Foro: " << notasEstudiante.materias[i].foro << "\n";
        cout << "  Defensa: " << notasEstudiante.materias[i].defensa << "\n";
        cout << "  Promedio: " << notasEstudiante.materias[i].promedio << "\n";
        cout << "  Estado: " << notasEstudiante.materias[i].estado << "\n";
    }

    int opcion;
    cout << "Seleccione la materia a modificar (1-" << notasEstudiante.materias.size() << "): ";
    while (!(cin >> opcion) || opcion < 1 || opcion > static_cast<int>(notasEstudiante.materias.size())) {
        cout << "Opción inválida. Seleccione un número entre 1 y " << notasEstudiante.materias.size() << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Materia& materia = notasEstudiante.materias[opcion - 1];
    do {
        cout << "Proyecto 1 (0-100): ";
        cin >> materia.notaProyecto1;
        if (cin.fail() || materia.notaProyecto1 < 0 || materia.notaProyecto1 > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
            materia.notaProyecto1 = -1;
        }
    } while (materia.notaProyecto1 < 0);

    do {
        cout << "Proyecto 2 (0-100): ";
        cin >> materia.notaProyecto2;
        if (cin.fail() || materia.notaProyecto2 < 0 || materia.notaProyecto2 > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
            materia.notaProyecto2 = -1;
        }
    } while (materia.notaProyecto2 < 0);

    do {
        cout << "Ensayo (0-100): ";
        cin >> materia.ensayo;
        if (cin.fail() || materia.ensayo < 0 || materia.ensayo > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
            materia.ensayo = -1;
        }
    } while (materia.ensayo < 0);

    do {
        cout << "Foro (0-100): ";
        cin >> materia.foro;
        if (cin.fail() || materia.foro < 0 || materia.foro > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
            materia.foro = -1;
        }
    } while (materia.foro < 0);

    do {
        cout << "Defensa (0-100): ";
        cin >> materia.defensa;
        if (cin.fail() || materia.defensa < 0 || materia.defensa > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nota inválida. Debe estar entre 0 y 100." << endl;
            materia.defensa = -1;
        }
    } while (materia.defensa < 0);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    materia.promedio = materia.notaProyecto1 * 0.1f + materia.notaProyecto2 * 0.2f + materia.ensayo * 0.3f
                     + materia.defensa * 0.3f + materia.foro * 0.1f;
    materia.estado = (materia.promedio >= 70 ? "Aprobó" :
                     (materia.promedio >= 50 ? "Reposición" : "Reprobó"));

    ofstream fNot("notas.txt");
    if (fNot.is_open()) {
        fNot.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Escribir como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
        for (const auto& n : notas) {
            for (const auto& m : n.materias) {
                fNot << n.cedula << ";" << m.nombre << ";" << fixed << setprecision(2)
                     << m.notaProyecto1 << ";" << m.notaProyecto2 << ";" << m.ensayo << ";"
                     << m.foro << ";" << m.defensa << ";" << m.promedio << ";" << m.estado << "\n";
            }
        }
        fNot.close();
        cout << "Notas actualizadas con éxito." << endl;
    } else {
        cout << "Error al abrir notas.txt para escritura." << endl;
    }
    system("pause");
}

// Elimina un estudiante y sus notas
void eliminarRegistroEstudiante() {
    string cedula;
    bool continuar;
    do {
        continuar = false;
        cout << "Ingrese cédula del estudiante (10 dígitos): ";
        getline(cin, cedula);
        if (cedula.empty() || !validarCedula(cedula)) {
            cout << "Cédula inválida (debe tener exactamente 10 dígitos numéricos)." << endl;
            system("pause");
            return;
        }
        if (!existeCedula(cedula)) {
            cout << "Estudiante no registrado." << endl;
            string respuesta;
            do {
                cout << "¿Desea ingresar otra cédula? (S/N): ";
                getline(cin, respuesta);
                if (respuesta.length() == 1 && toupper(respuesta[0]) == 'S') {
                    continuar = true;
                    break;
                } else if (respuesta.length() == 1 && toupper(respuesta[0]) == 'N') {
                    return;
                } else {
                    cout << "Respuesta inválida. Ingrese S o N." << endl;
                }
            } while (true);
        }
    } while (continuar);

    string respuesta;
    do {
        cout << "¿Está seguro de que desea eliminar el registro? (S/N): ";
        getline(cin, respuesta);
        if (respuesta.length() == 1 && toupper(respuesta[0]) == 'S') {
            // Eliminar de estudiantes
            estudiantes.erase(
                remove_if(estudiantes.begin(), estudiantes.end(),
                          [&cedula](const Estudiante& e) { return e.cedula == cedula; }),
                estudiantes.end());
            // Eliminar de notas
            notas.erase(
                remove_if(notas.begin(), notas.end(),
                          [&cedula](const NotasEstudiante& n) { return n.cedula == cedula; }),
                notas.end());
            ofstream fEst("estudiantes.txt");
            if (fEst.is_open()) {
                fEst.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Escribir como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
                for (const auto& est : estudiantes) {
                    fEst << est.cedula << ";" << est.nombres << ";" << est.provincia << ";"
                         << est.canton << ";" << est.distrito << ";" << est.edad << ";" << est.genero << "\n";
                }
                fEst.close();
            }
            ofstream fNot("notas.txt");
            if (fNot.is_open()) {
                fNot.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Escribir como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
                for (const auto& n : notas) {
                    for (const auto& m : n.materias) {
                        fNot << n.cedula << ";" << m.nombre << ";" << fixed << setprecision(2)
                             << m.notaProyecto1 << ";" << m.notaProyecto2 << ";" << m.ensayo << ";"
                             << m.foro << ";" << m.defensa << ";" << m.promedio << ";" << m.estado << "\n";
                    }
                }
                fNot.close();
            }
            cout << "Registro eliminado con éxito." << endl;
            system("pause");
            return;
        } else if (respuesta.length() == 1 && toupper(respuesta[0]) == 'N') {
            do {
                cout << "¿Desea eliminar otro estudiante? (S/N): ";
                getline(cin, respuesta);
                if (respuesta.length() == 1 && toupper(respuesta[0]) == 'S') {
                    eliminarRegistroEstudiante();
                    return;
                } else if (respuesta.length() == 1 && toupper(respuesta[0]) == 'N') {
                    return;
                } else {
                    cout << "Respuesta inválida. Ingrese S o N." << endl;
                }
            } while (true);
        } else {
            cout << "Respuesta inválida. Ingrese S o N." << endl;
        }
    } while (true);
}

// Genera un reporte de estudiantes, promedios y estado
void reporteEstudiantes() {
    cout << "REPORTE DE ESTUDIANTES - NOTAS FINALES\n";
    cout << string(80, '=') << "\n";
    cout << left << setw(12) << "ID" << setw(30) << "Nombre completo" << setw(20) << "Materia"
         << setw(10) << "Promedio" << setw(12) << "Estado" << "\n";
    cout << string(80, '=') << "\n";

    for (const auto& estudiante : estudiantes) {
        auto notaIter = find_if(notas.begin(), notas.end(),
                                [&estudiante](const NotasEstudiante& n) { return n.cedula == estudiante.cedula; });
        if (notaIter != notas.end() && !notaIter->materias.empty()) {
            for (const auto& materia : notaIter->materias) {
                cout << left << setw(12) << estudiante.cedula << setw(30) << estudiante.nombres
                     << setw(20) << materia.nombre << fixed << setprecision(2)
                     << setw(10) << materia.promedio << setw(12) << materia.estado << "\n";
            }
        } else {
            cout << left << setw(12) << estudiante.cedula << setw(30) << estudiante.nombres
                 << setw(20) << "Sin materias" << setw(10) << "-" << setw(12) << "-" << "\n";
        }
    }

    cout << string(80, '=') << "\n";
    system("pause");
}

void cargarDatosEstudiantes() {
    ifstream fEst("estudiantes.txt");
    if (!fEst.is_open()) {
        cout << "No se pudo abrir estudiantes.txt." << endl;
        return;
    }
    fEst.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // Leer como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
    string linea;
    while (getline(fEst, linea)) {
        stringstream ss(linea);
        Estudiante estudiante;
        getline(ss, estudiante.cedula, ';');
        if (!validarCedula(estudiante.cedula)) continue;
        getline(ss, estudiante.nombres, ';');
        getline(ss, estudiante.provincia, ';');
        getline(ss, estudiante.canton, ';');
        getline(ss, estudiante.distrito, ';');
        string edadStr, generoStr;
        getline(ss, edadStr, ';');
        getline(ss, generoStr, ';');
        try {
            estudiante.edad = stoi(edadStr);
            estudiante.genero = stoi(generoStr);
            if (estudiante.edad >= 18 && estudiante.edad <= 100 && estudiante.genero >= 1 && estudiante.genero <= 3) {
                estudiantes.push_back(estudiante);
            }
        } catch (const exception& ex) {
            cout << "Error al cargar estudiante con cédula " << estudiante.cedula << ": " << ex.what() << endl;
        }
    }
    fEst.close();
}

void cargarDatosNotas() { // Lee el TXT, va línea por linea buscando datos, que están separados por coma, si la cedula no tiene 10 digitos es ignorada, se cargan los datos a las notas y cierra el archivo.
    ifstream fNot("notas.txt");
    if (!fNot.is_open()) {
        cout << "No se pudo abrir notas.txt." << endl;
        return;
    }
    fNot.imbue(locale(locale(""), new codecvt_utf8<wchar_t>)); // // Leer como UTF-8 Leer como UTF-8, agregado por errores al caerse el programa https://cplusplus.com/reference/fstream/wifstream/
    string linea;
    while (getline(fNot, linea)) {
        stringstream ss(linea);
        string cedula, nombre, p1, p2, ensayo, foro, defensa, promedio, estado;
        getline(ss, cedula, ';');
        if (!validarCedula(cedula)) continue;
        getline(ss, nombre, ';');
        getline(ss, p1, ';');
        getline(ss, p2, ';');
        getline(ss, ensayo, ';');
        getline(ss, foro, ';');
        getline(ss, defensa, ';');
        getline(ss, promedio, ';');
        getline(ss, estado, ';');

        auto notaIter = find_if(notas.begin(), notas.end(),
                                [&cedula](const NotasEstudiante& n) { return n.cedula == cedula; });
        NotasEstudiante* notasEstudiante;
        if (notaIter == notas.end()) {
            NotasEstudiante newNotas;
            newNotas.cedula = cedula;
            notas.push_back(newNotas);
            notasEstudiante = &notas.back();
        } else {
            notasEstudiante = &(*notaIter);
        }

        try {
            Materia materia;
            materia.nombre = nombre;
            materia.notaProyecto1 = stof(p1);
            materia.notaProyecto2 = stof(p2);
            materia.ensayo = stof(ensayo);
            materia.foro = stof(foro);
            materia.defensa = stof(defensa);
            materia.promedio = stof(promedio);
            materia.estado = estado;
            if (materia.notaProyecto1 >= 0 && materia.notaProyecto1 <= 100 &&
                materia.notaProyecto2 >= 0 && materia.notaProyecto2 <= 100 &&
                materia.ensayo >= 0 && materia.ensayo <= 100 &&
                materia.foro >= 0 && materia.foro <= 100 &&
                materia.defensa >= 0 && materia.defensa <= 100) {
                notasEstudiante->materias.push_back(materia);
            } else {
                cout << "Notas inválidas para cédula " << cedula << ", línea ignorada." << endl;
            }
        } catch (const exception& ex) {
            cout << "Error al cargar notas para cédula " << cedula << ": " << ex.what() << endl;
        }
    }
    fNot.close();
}
