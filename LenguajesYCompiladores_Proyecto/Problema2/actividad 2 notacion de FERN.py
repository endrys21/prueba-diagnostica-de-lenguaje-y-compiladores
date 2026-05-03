"""
PROBLEMA 2: Validador de notación FEN 

Este programa verifica si una cadena está en formato FEN válido.
"""

def validar_primer_campo(campo):
    """
    Valida el primer campo: posición de las piezas.
    
    Reglas:
    - 8 filas separadas por '/'
    - Cada fila debe sumar 8 (contando números como espacios)
    - Solo caracteres válidos: p,n,b,r,q,k,P,N,B,R,Q,K y dígitos 1-8
    """
    # Dividir en filas
    filas = campo.split('/')
    
    # Debe tener exactamente 8 filas
    if len(filas) != 8:
        return False, f"Debe tener 8 filas, tiene {len(filas)}"
    
    # Caracteres permitidos
    piezas_validas = 'pnbrqkPNBRQK'
    digitos_validos = '12345678'
    
    for num_fila, fila in enumerate(filas, 1):
        suma_casillas = 0
        
        for caracter in fila:
            if caracter in piezas_validas:
                # Una pieza ocupa 1 casilla
                suma_casillas += 1
            elif caracter in digitos_validos:
                # Un dígito representa espacios vacíos
                suma_casillas += int(caracter)
            else:
                return False, f"Caracter inválido '{caracter}' en fila {num_fila}"
        
        # Cada fila debe sumar exactamente 8
        if suma_casillas != 8:
            return False, f"Fila {num_fila} suma {suma_casillas}, debe ser 8"
    
    return True, "OK"


def validar_segundo_campo(campo):
    """Valida el segundo campo: turno (w = blancas, b = negras)"""
    if campo in ['w', 'b']:
        return True, "OK"
    return False, f"Turno inválido: '{campo}'. Debe ser 'w' o 'b'"


def validar_tercer_campo(campo):
    """Valida el tercer campo: enroques disponibles"""
    if campo == '-':
        return True, "OK"
    
    # Caracteres válidos para enroques
    enroques_validos = {'K', 'Q', 'k', 'q'}
    
    # Verificar que todos los caracteres sean válidos
    for caracter in campo:
        if caracter not in enroques_validos:
            return False, f"Enroque inválido: '{caracter}'"
    
    # Verificar que no haya repetidos
    if len(set(campo)) != len(campo):
        return False, "Enroques repetidos"
    
    return True, "OK"


def validar_cuarto_campo(campo):
    """Valida el cuarto campo: captura al paso"""
    if campo == '-':
        return True, "OK"
    
    # Casilla válida: letra a-h seguida de número 1-8
    if len(campo) != 2:
        return False, f"Casilla inválida: '{campo}'. Debe tener 2 caracteres"
    
    columna = campo[0]
    fila = campo[1]
    
    if columna not in 'abcdefgh':
        return False, f"Columna inválida: '{columna}'. Debe ser a-h"
    
    if fila not in '12345678':
        return False, f"Fila inválida: '{fila}'. Debe ser 1-8"
    
    return True, "OK"


def validar_quinto_campo(campo):
    """Valida el quinto campo: contador de medios movimientos"""
    try:
        numero = int(campo)
        if numero >= 0:
            return True, "OK"
        return False, f"Número negativo: {numero}"
    except ValueError:
        return False, f"'{campo}' no es un número entero"


def validar_sexto_campo(campo):
    """Valida el sexto campo: número de movimiento completo"""
    try:
        numero = int(campo)
        if numero >= 1:
            return True, "OK"
        return False, f"Número debe ser >= 1, es {numero}"
    except ValueError:
        return False, f"'{campo}' no es un número entero"


def validar_fen(cadena_fen):
    """
    Función principal que valida una cadena FEN completa.
    
    Args:
        cadena_fen: String con la notación FEN
    
    Returns:
        Tupla (es_valido, mensaje_error)
    """
    # Eliminar espacios al inicio y final
    cadena_fen = cadena_fen.strip()
    
    # Dividir en campos
    campos = cadena_fen.split(' ')
    
    # Regla 1: Debe tener exactamente 6 campos
    if len(campos) != 6:
        return False, f"Debe tener 6 campos, tiene {len(campos)}"
    
    # Extraer cada campo
    posicion_piezas, turno, enroques, captura_paso, medios_mov, move_num = campos
    
    # Validar cada campo
    valido, msg = validar_primer_campo(posicion_piezas)
    if not valido:
        return False, f"Error en posición de piezas: {msg}"
    
    valido, msg = validar_segundo_campo(turno)
    if not valido:
        return False, f"Error en turno: {msg}"
    
    valido, msg = validar_tercer_campo(enroques)
    if not valido:
        return False, f"Error en enroques: {msg}"
    
    valido, msg = validar_cuarto_campo(captura_paso)
    if not valido:
        return False, f"Error en captura al paso: {msg}"
    
    valido, msg = validar_quinto_campo(medios_mov)
    if not valido:
        return False, f"Error en contador de medios movimientos: {msg}"
    
    valido, msg = validar_sexto_campo(move_num)
    if not valido:
        return False, f"Error en número de movimiento: {msg}"
    
    return True, "FEN válido"


def analizar_fen(cadena_fen):
    """
    Función para mostrar información detallada del FEN.
    """
    print("\n" + "=" * 60)
    print("ANÁLISIS DE NOTACIÓN FEN")
    print("=" * 60)
    print(f"Cadena analizada: {cadena_fen}")
    
    valido, mensaje = validar_fen(cadena_fen)
    
    print(f"\nResultado: {' VÁLIDO' if valido else ' INVÁLIDO'}")
    print(f"Mensaje: {mensaje}")
    
    if valido:
        campos = cadena_fen.strip().split(' ')
        print("\n--- DESGLOSE DEL FEN ---")
        print(f"1. Posición de piezas: {campos[0]}")
        print(f"2. Turno: {'Blancas' if campos[1] == 'w' else 'Negras'}")
        print(f"3. Enroques disponibles: {campos[2]}")
        print(f"4. Captura al paso: {campos[3]}")
        print(f"5. Medios movimientos: {campos[4]}")
        print(f"6. Número de movimiento: {campos[5]}")
    
    print("=" * 60)
    
    return valido, mensaje


def main():
    """
    Función principal con menú interactivo.
    """
    print("\n" + "=" * 60)
    print("VALIDADOR DE NOTACIÓN FEN (Forsyth-Edwards Notation)")
    print("=" * 60)
    
    while True:
        print("\n--- MENÚ PRINCIPAL ---")
        print("1. Ingresar una cadena FEN manualmente")
        print("2. Probar con ejemplos predefinidos")
        print("3. Salir")
        
        opcion = input("\nSeleccione una opción (1-3): ")
        
        if opcion == '1':
            print("\n--- INGRESO MANUAL ---")
            print("Ejemplo: rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1")
            cadena = input("\nIngrese la cadena FEN: ")
            analizar_fen(cadena)
            
            input("\nPresione Enter para continuar...")
        
        elif opcion == '2':
            print("\n--- EJEMPLOS PREDEFINIDOS ---")
            ejemplos = [
                ("Posición inicial", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"),
                ("Solo reyes", "8/8/8/8/8/8/8/8 w - - 0 1"),
                ("FEN inválido (más de 6 campos)", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1 extra"),
                ("FEN inválido (fila incorrecta)", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0"),
                ("FEN inválido (turno mal)", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1"),
            ]
            
            for i, (desc, fen) in enumerate(ejemplos, 1):
                print(f"\n--- Ejemplo {i}: {desc} ---")
                analizar_fen(fen)
                print()
            
            input("\nPresione Enter para continuar...")
        
        elif opcion == '3':
            print("\n¡Hasta luego!")
            break
        
        else:
            print("\n Opción inválida. Intente de nuevo.")


if __name__ == "__main__":
    main()