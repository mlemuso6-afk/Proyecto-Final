#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// =====================
// ESTRUCTURA DE PALABRA
// =====================
struct Palabra {
    string palabra;
    string traduccion;
    string funcionalidad;
};

// =====================
// CLASE DICCIONARIO (FASE I)
// =====================
class Diccionario {
private:
    vector<Palabra> palabras;
    string nombreArchivo;

public:
    Diccionario(const string& archivo) {
        nombreArchivo = archivo;
        inicializarDiccionario();
        cargarDesdeArchivo();
    }

    // Crea el archivo con palabras base si no existe
    void inicializarDiccionario() {
        ifstream verificar(nombreArchivo.c_str());
        if (!verificar.is_open()) {
            ofstream crear(nombreArchivo.c_str());
            Palabra base[] = {
                {"asm","ensamblador","Inserta codigo ensamblador."},
                {"auto","auto","Deduccion automatica de tipo."},
                {"bool","booleano","Tipo de dato logico verdadero/falso."},
                {"break","romper","Rompe un ciclo o switch."},
                {"case","caso","Etiqueta dentro de un switch."},
                {"catch","capturar","Bloque que maneja excepciones."},
                {"char","caracter","Tipo de dato caracter."},
                {"class","clase","Define una clase."},
                {"const","constante","Valor que no cambia."},
                {"continue","continuar","Salta a la siguiente iteracion de un ciclo."},
                {"default","defecto","Caso por defecto en un switch."},
                {"delete","borrar","Libera memoria dinamica."},
                {"do","hacer","Ejecuta un ciclo do-while."},
                {"double","doble","Tipo de dato decimal doble precision."},
                {"else","entonces","Bloque alternativo de un if."},
                {"enum","enumeracion","Tipo de dato enumerado."},
                {"extern","externo","Declara variable externa."},
                {"false","falso","Valor booleano falso."},
                {"float","flotante","Tipo de dato decimal simple."},
                {"for","para","Estructura repetitiva con contador."},
                {"goto","ir_a","Salta a una etiqueta especifica."},
                {"if","si","Estructura condicional."},
                {"inline","en_linea","Sugiere insercion de funcion en tiempo de compilacion."},
                {"int","entero","Tipo de dato entero."},
                {"long","largo","Tipo de dato entero largo."},
                {"namespace","espacio_de_nombres","Agrupa identificadores."},
                {"new","nuevo","Reserva memoria dinamica."},
                {"operator","operador","Sobrecarga de operador."},
                {"private","privado","Acceso privado dentro de una clase."},
                {"protected","protegido","Acceso protegido en herencia."},
                {"public","publico","Acceso publico en clase."},
                {"return","retorno","Devuelve un valor de una funcion."},
                {"short","corto","Tipo entero corto."},
                {"signed","con_signo","Define numero con signo."},
                {"sizeof","tamano","Obtiene el tamano en bytes."},
                {"static","estatico","Asocia variable o metodo al tipo en lugar de instancia."},
                {"struct","estructura","Agrupa datos bajo un mismo nombre."},
                {"switch","seleccion","Estructura condicional multiple."},
                {"template","plantilla","Define una funcion o clase generica."},
                {"this","este","Puntero al objeto actual."},
                {"throw","lanzar","Lanza una excepcion."},
                {"true","verdadero","Valor booleano verdadero."},
                {"try","intentar","Bloque que intenta ejecutar codigo."},
                {"typedef","definir_tipo","Crea un alias de tipo."},
                {"typeid","id_tipo","Devuelve informacion de tipo."},
                {"typename","nombre_tipo","Declara nombre de tipo generico."},
                {"union","union","Estructura que comparte memoria entre miembros."},
                {"unsigned","sin_signo","Numero sin signo."},
                {"using","usando","Permite usar nombres de espacios o tipos."},
                {"virtual","virtual","Permite polimorfismo."},
                {"void","vacio","Tipo sin valor."},
                {"volatile","volatil","Indica variable que puede cambiar inesperadamente."},
                {"while","mientras","Estructura repetitiva condicional."}
            };

            int tam = sizeof(base) / sizeof(base[0]);
            for (int i = 0; i < tam; i++) {
                crear << base[i].palabra << "|" << base[i].traduccion << "|" << base[i].funcionalidad << "\n";
            }

            crear.close();
            cout << " == Diccionario base creado automaticamente.\n";
        }
        verificar.close();
    }

    // Cargar las palabras desde el archivo
    void cargarDesdeArchivo() {
        palabras.clear();
        ifstream arch(nombreArchivo.c_str());
        if (!arch.is_open()) return;

        string linea;
        while (getline(arch, linea)) {
            stringstream ss(linea);
            Palabra p;
            getline(ss, p.palabra, '|');
            getline(ss, p.traduccion, '|');
            getline(ss, p.funcionalidad);
            if (!p.palabra.empty())
                palabras.push_back(p);
        }
        arch.close();
    }

    // Guardar las palabras en el archivo
    void guardarEnArchivo() {
        ofstream arch(nombreArchivo.c_str());
        for (size_t i = 0; i < palabras.size(); i++) {
            arch << palabras[i].palabra << "|" << palabras[i].traduccion << "|" << palabras[i].funcionalidad << "\n";
        }
        arch.close();
    }

    // CRUD
    void agregarPalabra() {
        Palabra p;
        cout << "Ingrese palabra: ";
        cin >> p.palabra;
        cout << "Ingrese traduccion: ";
        cin.ignore();
        getline(cin, p.traduccion);
        cout << "Ingrese funcionalidad: ";
        getline(cin, p.funcionalidad);
        palabras.push_back(p);
        guardarEnArchivo();
        cout << " == Palabra agregada correctamente.\n";
    }

    void mostrarPalabras() {
        cout << "\n======= LISTADO DE PALABRAS =======\n";
        if (palabras.empty()) {
            cout << "No hay palabras registradas.\n";
        } else {
            for (size_t i = 0; i < palabras.size(); i++) {
                cout << i + 1 << ". " << palabras[i].palabra << " ? "
                     << palabras[i].traduccion << "\n   Funcion: "
                     << palabras[i].funcionalidad << "\n";
            }
        }
        cout << "===================================\n";
    }

    void actualizarPalabra() {
        string palabraBuscada;
        cout << "Ingrese la palabra a actualizar: ";
        cin >> palabraBuscada;
        bool encontrada = false;

        for (size_t i = 0; i < palabras.size(); i++) {
            if (palabras[i].palabra == palabraBuscada) {
                encontrada = true;
                cout << "Nueva traduccion: ";
                cin.ignore();
                getline(cin, palabras[i].traduccion);
                cout << "Nueva funcionalidad: ";
                getline(cin, palabras[i].funcionalidad);
                guardarEnArchivo();
                cout << "== Palabra actualizada.\n";
                break;
            }
        }
        if (!encontrada) cout << "== Palabra no encontrada.\n";
    }

    void eliminarPalabra() {
        string palabraBuscada;
        cout << "Ingrese la palabra a eliminar: ";
        cin >> palabraBuscada;

        bool eliminada = false;
        for (size_t i = 0; i < palabras.size(); i++) {
            if (palabras[i].palabra == palabraBuscada) {
                palabras.erase(palabras.begin() + i);
                eliminada = true;
                break;
            }
        }

        if (eliminada) {
            guardarEnArchivo();
            cout << "== Palabra eliminada correctamente.\n";
        } else {
            cout << "== Palabra no encontrada.\n";
        }
    }

    // Buscar traducción
    string traducirPalabra(const string& palabraOriginal) {
        for (size_t i = 0; i < palabras.size(); i++) {
            if (palabras[i].palabra == palabraOriginal)
                return palabras[i].traduccion;
        }
        return palabraOriginal; // Si no existe, se deja igual
    }
};

// =====================
// CLASE TRADUCTOR (FASE II)
// =====================
class Traductor {
private:
    Diccionario& dicc;

public:
    Traductor(Diccionario& d) : dicc(d) {}

    void traducirTexto() {
        cout << "\nIngrese el codigo C++ (finalice con una linea vacia):\n";
        string linea, codigo = "";
        cin.ignore();
        while (true) {
            getline(cin, linea);
            if (linea.empty()) break;
            codigo += linea + "\n";
        }

        stringstream ss(codigo);
        string palabra, lineaTraducida;
        cout << "\n======= TEXTO TRADUCIDO =======\n";

        string estructuraActual = "";
        while (getline(ss, linea)) {
            stringstream slinea(linea);
            lineaTraducida = "";

            while (slinea >> palabra) {
                if (palabra == "{") {
                    if (!estructuraActual.empty())
                        lineaTraducida += "inicio " + estructuraActual + " ";
                    else
                        lineaTraducida += "{ ";
                } else if (palabra == "}") {
                    if (!estructuraActual.empty()) {
                        lineaTraducida += "fin " + estructuraActual + " ";
                        estructuraActual = "";
                    } else {
                        lineaTraducida += "} ";
                    }
                } else {
                    string traducida = dicc.traducirPalabra(palabra);
                    lineaTraducida += traducida + " ";
                    if (palabra == "if") estructuraActual = "si";
                    else if (palabra == "else") estructuraActual = "entonces";
                    else if (palabra == "switch") estructuraActual = "seleccion";
                    else if (palabra == "for") estructuraActual = "para";
                    else if (palabra == "while") estructuraActual = "mientras";
                }
            }
            cout << lineaTraducida << endl;
        }
        cout << "================================\n";
    }
};

// =====================
// FUNCIÓN PRINCIPAL
// =====================
int main() {
    Diccionario dicc("diccionario.txt");
    Traductor traductor(dicc);

    int opcion;
    do {
        cout << "\n====== MENU PRINCIPAL ======\n";
        cout << "1. Agregar palabra\n";
        cout << "2. Mostrar palabras\n";
        cout << "3. Actualizar palabra\n";
        cout << "4. Eliminar palabra\n";
        cout << "5. Traducir codigo C++\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: dicc.agregarPalabra(); break;
            case 2: dicc.mostrarPalabras(); break;
            case 3: dicc.actualizarPalabra(); break;
            case 4: dicc.eliminarPalabra(); break;
            case 5: traductor.traducirTexto(); break;
            case 0: cout << "== Saliendo del Programa, Hasta Pronto...\n"; break;
            default: cout << "== Opcion invalida.\n";
        }

    } while (opcion != 0);

    return 0;
}

