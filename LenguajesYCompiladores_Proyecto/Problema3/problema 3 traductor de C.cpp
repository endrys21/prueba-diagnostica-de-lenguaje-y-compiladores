
//PROBLEMARIO 3

#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
#include <string>
#include <map>
#include <vector>

using namespace std;

// Diccionario de traduccion (C -> Espanol)
map<string, string> crearDiccionario() {
    map<string, string> dic;
    
    // Tipos de datos
    dic["int"] = "entero";
    dic["float"] = "flotante";
    dic["double"] = "doble";
    dic["char"] = "caracter";
    dic["void"] = "vacio";
    dic["long"] = "largo";
    dic["short"] = "corto";
    dic["signed"] = "con_signo";
    dic["unsigned"] = "sin_signo";
    
    // Control de flujo
    dic["if"] = "si";
    dic["else"] = "sino";
    dic["for"] = "para";
    dic["while"] = "mientras";
    dic["do"] = "hacer";
    dic["switch"] = "seleccionar";
    dic["case"] = "caso";
    dic["break"] = "romper";
    dic["continue"] = "continuar";
    dic["default"] = "defecto";
    dic["return"] = "regresar";
    
    // Estructuras
    dic["struct"] = "estructura";
    dic["typedef"] = "definicion_tipo";
    dic["enum"] = "enumeracion";
    dic["union"] = "union";
    
    // Modificadores
    dic["const"] = "constante";
    dic["static"] = "estatico";
    dic["extern"] = "externo";
    dic["register"] = "registro";
    
    // Funciones especiales
    dic["main"] = "principal";
    dic["sizeof"] = "tamano_de";
    
    // Constantes
    dic["NULL"] = "NULO";
    
    return dic;
}

// Funcion para verificar si un caracter es delimitador
bool esDelimitador(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || 
            c == '(' || c == ')' || c == '{' || c == '}' ||
            c == '[' || c == ']' || c == ';' || c == ',' ||
            c == '+' || c == '-' || c == '*' || c == '/' ||
            c == '=' || c == '<' || c == '>' || c == '!' ||
            c == '&' || c == '|' || c == '^' || c == '%');
}

// Funcion para verificar si una palabra es reservada
bool esPalabraReservada(const string& palabra, map<string, string>& diccionario) {
    return diccionario.find(palabra) != diccionario.end();
}

// Funcion para cargar archivo usando memoria dinamica
char* cargarArchivo(const char* nombreArchivo) {
    ifstream archivo(nombreArchivo, ios::binary);
    
    if (!archivo.is_open()) {
        cout << "[ERROR] No se pudo abrir el archivo: " << nombreArchivo << endl;
        return NULL;
    }
    
    archivo.seekg(0, ios::end);
    long tamano = archivo.tellg();
    archivo.seekg(0, ios::beg);
    
    if (tamano <= 0) {
        cout << "[ERROR] Archivo vacio" << endl;
        archivo.close();
        return NULL;
    }
    
    char* buffer = (char*)malloc(tamano + 1);
    
    if (buffer == NULL) {
        cout << "[ERROR] No se pudo asignar memoria" << endl;
        archivo.close();
        return NULL;
    }
    
    archivo.read(buffer, tamano);
    buffer[tamano] = '\0'; 
    
    archivo.close();
    
    cout << "[OK] Archivo cargado: " << nombreArchivo << endl;
    cout << "     Tamano: " << tamano << " bytes" << endl;
    
    return buffer;
}

// Funcion para traducir el codigo
char* traducirCodigo(char* codigoOriginal, map<string, string>& diccionario, 
                      vector<string>& palabrasEncontradas, map<string, int>& contador) {
    
    int longitud = strlen(codigoOriginal);
    char* codigoTraducido = (char*)malloc(longitud * 2 + 1);
    
    if (codigoTraducido == NULL) {
        cout << "[ERROR] No se pudo asignar memoria para la traduccion" << endl;
        return NULL;
    }
    
    int posOriginal = 0;
    int posTraducido = 0;
    
    while (posOriginal < longitud) {
        if (esDelimitador(codigoOriginal[posOriginal])) {
            codigoTraducido[posTraducido++] = codigoOriginal[posOriginal++];
            continue;
        }
        
        if (isalnum(codigoOriginal[posOriginal]) || codigoOriginal[posOriginal] == '_') {
            char palabra[256];
            int inicio = posOriginal;
            int indice = 0;
            
            while (posOriginal < longitud && 
                   (isalnum(codigoOriginal[posOriginal]) || codigoOriginal[posOriginal] == '_')) {
                palabra[indice++] = tolower(codigoOriginal[posOriginal++]);
            }
            palabra[indice] = '\0';
            
            string palabraStr(palabra);
            if (esPalabraReservada(palabraStr, diccionario)) {
                bool existe = false;
                for (string& p : palabrasEncontradas) {
                    if (p == palabraStr) {
                        existe = true;
                        break;
                    }
                }
                if (!existe) {
                    palabrasEncontradas.push_back(palabraStr);
                }
                
                contador[palabraStr]++;
                
                string traduccion = diccionario[palabraStr];
                for (char c : traduccion) {
                    codigoTraducido[posTraducido++] = c;
                }
            } else {
                for (int i = inicio; i < posOriginal; i++) {
                    codigoTraducido[posTraducido++] = codigoOriginal[i];
                }
            }
        } else {
            codigoTraducido[posTraducido++] = codigoOriginal[posOriginal++];
        }
    }
    
    codigoTraducido[posTraducido] = '\0';
    return codigoTraducido;
}

// Funcion para guardar resultado
bool guardarResultado(const char* nombreArchivo, char* codigoTraducido) {
    ofstream archivo(nombreArchivo);
    
    if (!archivo.is_open()) {
        cout << "[ERROR] No se pudo crear el archivo: " << nombreArchivo << endl;
        return false;
    }
    
    archivo << codigoTraducido;
    archivo.close();
    
    cout << "[INFO] Codigo traducido guardado en: " << nombreArchivo << endl;
    return true;
}

// Funcion para mostrar resultados
void mostrarResultados(char* codigoOriginal, char* codigoTraducido,
                       vector<string>& palabrasEncontradas, 
                       map<string, int>& contador,
                       map<string, string>& diccionario) {
    
    cout << "\n" << string(60, '=') << endl;
    cout << "RESULTADOS DE LA TRADUCCION" << endl;
    cout << string(60, '=') << endl;
    
    cout << "\nPALABRAS RESERVADAS ENCONTRADAS:" << endl;
    if (!palabrasEncontradas.empty()) {
        for (string& palabra : palabrasEncontradas) {
            cout << "   * " << palabra << " -> " << diccionario[palabra] << endl;
        }
    } else {
        cout << "   (No se encontraron palabras reservadas)" << endl;
    }
    
    cout << "\nESTADISTICAS DE TRADUCCION:" << endl;
    int total = 0;
    for (auto& par : contador) {
        total += par.second;
    }
    cout << "   Total de palabras traducidas: " << total << endl;
    cout << "   Tipos diferentes: " << contador.size() << endl;
    
    cout << "\n" << string(60, '-') << endl;
    cout << "VISTA PREVIA DEL CODIGO TRADUCIDO:" << endl;
    cout << string(60, '-') << endl;
    
    if (strlen(codigoTraducido) > 500) {
        cout << string(codigoTraducido, codigoTraducido + 500) << "\n..." << endl;
    } else {
        cout << codigoTraducido << endl;
    }
}

int main() {
    cout << "\n" << string(60, '=') << endl;
    cout << "TRADUCTOR DE C A ESPANOL" << endl;
    cout << string(60, '=') << endl;
    
    map<string, string> diccionario = crearDiccionario();
    
    char nombreArchivo[256];
    cout << "Ingrese el nombre del archivo .c: ";
    cin.getline(nombreArchivo, 256);
    
    if (strstr(nombreArchivo, ".c") == NULL) {
        strcat(nombreArchivo, ".c");
    }
    
    char* codigoOriginal = cargarArchivo(nombreArchivo);
    
    if (codigoOriginal == NULL) {
        cout << "Presione Enter para salir...";
        cin.get();
        return 1;
    }
    
    vector<string> palabrasEncontradas;
    map<string, int> contador;
    
    char* codigoTraducido = traducirCodigo(codigoOriginal, diccionario, 
                                            palabrasEncontradas, contador);
    
    if (codigoTraducido != NULL) {
        mostrarResultados(codigoOriginal, codigoTraducido, 
                          palabrasEncontradas, contador, diccionario);
        
        cout << "\n" << string(60, '=') << endl;
        char guardar;
        cout << " desea guardar el archivo? (s/n): ";
        cin >> guardar;
        cin.ignore();
        
        if (guardar == 's' || guardar == 'S') {
            char nombreSalida[256];
            cout << "Nombre del archivo de salida: ";
            cin.getline(nombreSalida, 256);
            guardarResultado(nombreSalida, codigoTraducido);
        }
    }
    
    // Liberacion de memoria
    if (codigoOriginal) free(codigoOriginal);
    if (codigoTraducido) free(codigoTraducido);
    
    cout << "\n[MEMORIA] Liberada correctamente." << endl;
    cout << "Presione Enter para salir...";
    cin.get();
    
    return 0;
}