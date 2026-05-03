import time
import math

def generar_coeficientes(n):
    """
    Genera los coeficientes de (x+1)^n usando el Triángulo de Pascal.
    Equivalente a la función generarCoeficientes en C++.
    
    Args:
        n: Grado del polinomio (entero no negativo)
    
    Returns:
        Lista con los coeficientes [C(n,0), C(n,1), ..., C(n,n)]
    """
    # Inicializamos con ceros (como calloc en C++)
    coeficientes = [0] * (n + 1)
    
    # El primer coeficiente siempre es 1
    coeficientes[0] = 1
    
    # Generamos fila por fila (mismo algoritmo de C++)
    for i in range(1, n + 1):
        # Actualizamos de atrás hacia adelante
        for j in range(i, 0, -1):
            coeficientes[j] = coeficientes[j] + coeficientes[j - 1]
    
    return coeficientes


def mostrar_polinomio(coeficientes, n, archivo=None):
    """
    Muestra el polinomio de forma legible.
    Equivalente a mostrarPolinomio en C++.
    
    
        coeficientes: Lista de coeficientes
        n: Grado del polinomio
        
    """
    # Seleccionamos la salida (consola o archivo)
    salida = archivo if archivo else print
    
    salida(f"\nPolinomio (x+1)^{n} = ", end="")
    
    for i in range(n + 1):
        exponente = n - i
        coef = coeficientes[i]
        
        if coef == 0:
            continue
        
        # Signo positivo o negativo
        if i > 0 and coef > 0:
            salida(" + ", end="")
        elif i > 0 and coef < 0:
            salida(" - ", end="")
        
        # Mostrar coeficiente (omitimos 1 excepto en el término independiente)
        if abs(coef) != 1 or exponente == 0:
            salida(f"{abs(int(coef))}", end="")
        elif coef == -1:
            salida("-", end="")
        
        # Mostrar variable x
        if exponente > 0:
            salida("x", end="")
            if exponente > 1:
                salida(f"^{exponente}", end="")
    
    salida()


def evaluar_paso_a_paso(coeficientes, n, x, archivo=None):
    """
    Evalúa el polinomio paso a paso, mostrando cada término.
    Equivalente a evaluarPolinomioPasoAPaso en C++.
    
    
    """
    salida = archivo if archivo else print
    
    salida("\n" + "=" * 60)
    salida(f"EVALUANDO f(x) = (x+1)^{n} para x = {x}")
    salida("=" * 60)
    
    suma_acumulada = 0.0
    
    for i in range(n + 1):
        exponente = n - i
        coef = coeficientes[i]
        
        # Calcular x^exponente
        potencia = x ** exponente
        
        # Calcular término actual
        termino = coef * potencia
        
        # Acumular
        suma_acumulada += termino
        
        # Mostrar paso
        salida(f"Paso {i + 1}: {int(coef)} * x^{exponente} = {int(coef)} * {potencia} = {termino}  --> Suma acumulada = {suma_acumulada}")
    
    salida("\n" + "-" * 60)
    salida(f"RESULTADO FINAL: f({x}) = {suma_acumulada}")
    
    # Verificación
    verificacion = (x + 1) ** n
    salida(f"Verificacion: ({x} + 1)^{n} = {verificacion}")
    
    if abs(suma_acumulada - verificacion) < 0.0001:
        salida("[OK] Los calculos son correctos!")
    else:
        salida("[!] Diferencia detectada en los calculos")
    
    salida("=" * 60)
    
    return suma_acumulada


def evaluar_rapido(coeficientes, n, x):
    """
    Evalúa el polinomio sin mostrar pasos (para medir tiempo).
    """
    suma = 0.0
    for i in range(n + 1):
        suma += coeficientes[i] * (x ** (n - i))
    return suma


def main():
    """
    Función principal (equivalente a main en C++)
    """
    print("=== GENERADOR Y EVALUADOR DE (x+1)^n ===")
    
    # ========== PARTE DEMOSTRATIVA (n pequeño) ==========
    print("\n--- PARTE DEMOSTRATIVA (n pequeño) ---")
    
    # Entrada de usuario
    n_demo = int(input("Ingrese un numero entero no negativo n: "))
    
    if n_demo < 0:
        print("Error: n debe ser un numero no negativo.")
        return
    
    # Generar coeficientes
    coeficientes = generar_coeficientes(n_demo)
    
    # Mostrar coeficientes
    print(f"\nCoeficientes obtenidos: [", end=" ")
    for i in range(n_demo + 1):
        print(f"{int(coeficientes[i])}", end="")
        if i < n_demo:
            print(", ", end="")
    print(" ]")
    
    # Mostrar polinomio
    mostrar_polinomio(coeficientes, n_demo)
    
    # Evaluar
    x_demo = float(input("\nIngrese el valor de x para evaluar: "))
    evaluar_paso_a_paso(coeficientes, n_demo, x_demo)
    
    # ========== PARTE DE RENDIMIENTO (n=100) ==========
    print("\n\n" + "=" * 60)
    print("PRUEBA DE RENDIMIENTO PARA n = 100")
    print("=" * 60)
    
    N_PRUEBA = 100
    X_PRUEBA = 2.0
    
    # Medir tiempo de generación
    inicio_gen = time.perf_counter()
    coeficientes_100 = generar_coeficientes(N_PRUEBA)
    fin_gen = time.perf_counter()
    tiempo_gen = (fin_gen - inicio_gen) * 1_000_000  # Convertir a microsegundos
    
    # Medir tiempo de evaluación
    inicio_eval = time.perf_counter()
    resultado = evaluar_rapido(coeficientes_100, N_PRUEBA, X_PRUEBA)
    fin_eval = time.perf_counter()
    tiempo_eval = (fin_eval - inicio_eval) * 1_000_000
    
    # Mostrar resultados
    print(f"\n--- RESULTADOS DE RENDIMIENTO ---")
    print(f"   n = {N_PRUEBA} | x = {X_PRUEBA}")
    print(f"   Resultado f(x) = {resultado}")
    
    print(f"\n--- TIEMPOS DE EJECUCION ---")
    print(f"   Generacion: {tiempo_gen:.2f} microsegundos")
    print(f"   Evaluacion: {tiempo_eval:.2f} microsegundos")
    print(f"   TOTAL:      {tiempo_gen + tiempo_eval:.2f} microsegundos")
    
    # Mostrar primeros y últimos coeficientes
    print(f"\n--- COEFICIENTES ---")
    print(f"   Primeros 5: {[int(coeficientes_100[i]) for i in range(5)]}")
    print(f"   Ultimos 5:  {[int(coeficientes_100[N_PRUEBA - i]) for i in range(4, -1, -1)]}")
    
    # ========== GUARDAR EN ARCHIVO ==========
    with open("tiempos_n100_python.txt", "w") as archivo:
        archivo.write("=" * 50 + "\n")
        archivo.write("RESULTADOS DE RENDIMIENTO - PROBLEMA 1\n")
        archivo.write("=" * 50 + "\n")
        archivo.write(f"Lenguaje: Python\n")
        archivo.write(f"n = {N_PRUEBA}\n")
        archivo.write(f"x = {X_PRUEBA}\n")
        archivo.write(f"Resultado: {resultado}\n")
        archivo.write("\nTIEMPOS:\n")
        archivo.write(f"  Generacion: {tiempo_gen:.2f} microsegundos\n")
        archivo.write(f"  Evaluacion: {tiempo_eval:.2f} microsegundos\n")
        archivo.write(f"  TOTAL:      {tiempo_gen + tiempo_eval:.2f} microsegundos\n")
        archivo.write("\nPrimeros coeficientes: " + str([int(c) for c in coeficientes_100[:5]]) + "\n")
        archivo.write("=" * 50 + "\n")
    
    print("\n[INFO] Resultados guardados en 'tiempos_n100_python.txt'")


# Punto de entrada del programa
if __name__ == "__main__":
    main()