#include <iostream>
#include <cstdlib>   // Para calloc, free
#include <cmath>     // Para abs() y pow()
#include <iomanip>
#include <chrono>    // Para medir tiempo
#include <fstream>   // Para manejar archivos
#include <string>

using namespace std;
using namespace chrono;

// =================================================================
                        //PROBLEMA 1//
// =================================================================

double* generarCoeficientes(int n) {
    // Usamos double para almacenar coeficientes muy grandes
    double* coeficientes = (double*)calloc(n + 1, sizeof(double));
    
    if (coeficientes == NULL) {
        cout << "Error: No se pudo asignar memoria" << endl;
        return NULL;
    }
    
    coeficientes[0] = 1.0;
    
    for (int i = 1; i <= n; i++) {
        for (int j = i; j > 0; j--) {
            coeficientes[j] = coeficientes[j] + coeficientes[j - 1];
        }
    }
    
    return coeficientes;
}

// Funcion para mostrar el polinomio (ajustada para double)
void mostrarPolinomio(double* coeficientes, int n, ostream& output) {
    output << "\nPolinomio (x+1)^" << n << " = ";
    
    for (int i = 0; i <= n; i++) {
        int exponente = n - i;
        double coef = coeficientes[i];
        
        if (coef == 0) continue;
        
        if (i > 0 && coef > 0) output << " + ";
        if (i > 0 && coef < 0) output << " - ";
        
        if (abs(coef) != 1.0 || exponente == 0) {
            output << fixed << setprecision(0) << abs(coef);
        } else if (coef == -1.0) {
            output << "-";
        }
        
        if (exponente > 0) {
            output << "x";
            if (exponente > 1) {
                output << "^" << exponente;
            }
        }
    }
    output << endl;
}

// Funcion para evaluar el polinomio de forma rapida
double evaluarPolinomio(double* coeficientes, int n, double x) {
    double suma = 0.0;
    for (int i = 0; i <= n; i++) {
        suma += coeficientes[i] * pow(x, n - i);
    }
    return suma;
}

// Funcion para evaluar mostrando pasos 
void evaluarPolinomioPasoAPaso(double* coeficientes, int n, double x, ostream& output) {
    output << "\n" << string(60, '=') << endl;
    output << "EVALUANDO f(x) = (x+1)^" << n << " para x = " << x << endl;
    output << string(60, '=') << endl;
    
    double sumaAcumulada = 0.0;
    // Usamos fixed para ver los numeros completos en la demostracion
    output << fixed << setprecision(2);

    for (int i = 0; i <= n; i++) {
        int exponente = n - i;
        double coef = coeficientes[i];
        
        double potencia = pow(x, exponente);
        double termino = coef * potencia;
        sumaAcumulada += termino;
        
        output << "Paso " << (i + 1) << ": ";
        output << (long long)coef << " * x^" << exponente;
        output << " = " << termino;
        output << "  --> Suma acumulada = " << sumaAcumulada << endl;
    }
    
    output << "\n" << string(60, '-') << endl;
    output << "RESULTADO FINAL: f(" << x << ") = " << sumaAcumulada << endl;
    
    double verificacion = pow(x + 1, n);
    output << "Verificacion: (" << x << " + 1)^" << n << " = " << verificacion << endl;
    
    if (abs(sumaAcumulada - verificacion) < 0.0001) {
        output << "[OK] Los calculos son correctos!" << endl;
    } else {
        output << "[!] Diferencia detectada en los calculos" << endl;
    }
    output << string(60, '=') << endl;
}

int main() {
    int nDemo;
    double xDemo;
    
    cout << "=== GENERADOR Y EVALUADOR DE (x+1)^n ===" << endl;
    cout << "\n--- PARTE DEMOSTRATIVA (n pequeno) ---" << endl;
    cout << "Ingrese un numero entero no negativo n: ";
    cin >> nDemo;
    
    if (nDemo < 0) {
        cout << "Error: n debe ser un numero no negativo." << endl;
        return 1;
    }
    
    double* coefDemo = generarCoeficientes(nDemo);
    if (coefDemo == NULL) return 1;
    
    cout << "\nCoeficientes obtenidos: [ ";
    for (int i = 0; i <= nDemo; i++) {
        cout << fixed << setprecision(0) << coefDemo[i] << (i < nDemo ? ", " : "");
    }
    cout << " ]" << endl;
    
    mostrarPolinomio(coefDemo, nDemo, cout);
    
    cout << "\nIngrese el valor de x para evaluar: ";
    cin >> xDemo;
    
    evaluarPolinomioPasoAPaso(coefDemo, nDemo, xDemo, cout);
    free(coefDemo);
    
    //  PARTE DE RENDIMIENTO (n=100) 
    cout << "\n\n" << string(60, '=') << endl;
    cout << "PRUEBA DE RENDIMIENTO PARA n = 100" << endl;
    cout << string(60, '=') << endl;
    
    const int N_PRUEBA = 100;
    const double X_PRUEBA = 2.0;
    
    auto inicioGen = high_resolution_clock::now();
    double* coef100 = generarCoeficientes(N_PRUEBA);
    auto finGen = high_resolution_clock::now();
    
    if (coef100 == NULL) return 1;
    
    auto duracionGen = duration_cast<microseconds>(finGen - inicioGen);
    
    auto inicioEval = high_resolution_clock::now();
    double resultado = evaluarPolinomio(coef100, N_PRUEBA, X_PRUEBA);
    auto finEval = high_resolution_clock::now();
    
    auto duracionEval = duration_cast<microseconds>(finEval - inicioEval);
    
    cout << "\n--- RESULTADOS DE RENDIMIENTO ---" << endl;
    cout << "   n = " << N_PRUEBA << " | x = " << X_PRUEBA << endl;
    cout << "   Resultado f(x) = " << resultado << endl;
    cout << "\n--- TIEMPOS DE EJECUCION ---" << endl;
    cout << "   Generacion: " << duracionGen.count() << " us" << endl;
    cout << "   Evaluacion: " << duracionEval.count() << " us" << endl;
    
    // Guardar en archivo
    ofstream archivo("tiempos_n100.txt");
    if (archivo.is_open()) {
        archivo << "RESULTADOS DE RENDIMIENTO\n";
        archivo << "n: " << N_PRUEBA << " | x: " << X_PRUEBA << endl;
        archivo << "Tiempo Generacion: " << duracionGen.count() << " us" << endl;
        archivo << "Tiempo Evaluacion: " << duracionEval.count() << " us" << endl;
        archivo.close();
        cout << "\n[INFO] Resultados guardados en 'tiempos_n100.txt'" << endl;
    }
    
    free(coef100);
    cout << "\nMemoria liberada. Presiona Enter para salir...";
    cin.ignore(); cin.get();
    
    return 0;
}