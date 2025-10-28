#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <stack>
#include <map>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <limits>
#include <cmath>
#include <fstream>
#include <cctype>

// ===================================================================
// MÓDULO DE UTILIDADES
// Funciones de ayuda para la interfaz de usuario y la entrada de datos.
// ===================================================================

/**
 * @brief Limpia la pantalla de la consola.
 * Compatible con Windows (cls) y sistemas Unix-like (clear).
 */
void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * @brief Pausa la ejecución del programa hasta que el usuario presione Enter.
 */
void pausarConsola() {
    std::cout << "\nPresiona Enter para continuar...";
    // Ignora cualquier caracter residual en el buffer de entrada.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // Si la línea anterior no consumió nada, espera una nueva entrada.
    if(std::cin.gcount() == 0) {
        std::cin.get();
    }
}

/**
 * @brief Muestra un encabezado estandarizado para cada módulo.
 * @param titulo El título a mostrar en el encabezado.
 */
void mostrarEncabezado(const std::string& titulo) {
    limpiarPantalla();
    std::cout << "========================================\n";
    std::cout << "    " << titulo << "\n";
    std::cout << "========================================\n\n";
}

/**
 * @brief Lee un número entero de forma segura desde la consola.
 * Vuelve a solicitar la entrada si el usuario no introduce un número válido.
 * @param mensaje El mensaje a mostrar al usuario.
 * @return El número entero introducido por el usuario.
 */
int leerEntero(const std::string& mensaje) {
    int valor;
    while (true) {
        std::cout << mensaje;
        std::cin >> valor;
        if (std::cin.good()) {
            // Limpia el buffer de entrada para la siguiente lectura
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        } else {
            std::cout << "Error: Entrada no válida. Por favor, introduce un número entero.\n";
            std::cin.clear(); // Limpia el estado de error de cin
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Descarta la entrada incorrecta
        }
    }
}

/**
 * @brief Lee una línea completa de texto desde la consola.
 * @param mensaje El mensaje a mostrar al usuario.
 * @return La cadena de texto introducida.
 */
std::string leerString(const std::string& mensaje) {
    std::string valor;
    std::cout << mensaje;
    std::getline(std::cin, valor);
    return valor;
}

// ===================================================================
// MÓDULO DE EXPORTACIÓN
// Funciones para guardar resultados en archivos TXT, CSV y SVG.
// ===================================================================

// Helper para convertir un conjunto a un string formateado como {1, 2, 3}
std::string conjuntoAString(const std::set<int>& c) {
    if (c.empty()) return "{}";
    std::string s = "{";
    for (int el : c) {
        s += std::to_string(el) + ", ";
    }
    // Elimina la última coma y el espacio
    return s.substr(0, s.length() - 2) + "}";
}

/**
 * @brief Exporta el resultado de una operación de conjuntos a un archivo de texto (.txt).
 */
void exportarConjuntoTXT(const std::string& nombreArchivo, const std::string& operacion,
                         const std::set<int>& conjuntoA, const std::set<int>& conjuntoB,
                         const std::set<int>& resultado) {
    std::ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo para exportar.\n";
        return;
    }

    archivo << "Operación de Conjuntos\n";
    archivo << "========================\n";
    archivo << "Conjunto A: " << conjuntoAString(conjuntoA) << "\n";
    archivo << "Conjunto B: " << conjuntoAString(conjuntoB) << "\n";
    archivo << "Operación: " << operacion << "\n";
    archivo << "------------------------\n";
    archivo << "Resultado: " << conjuntoAString(resultado) << "\n";
    archivo.close();
    std::cout << "Resultado exportado correctamente a " << nombreArchivo << "\n";
}

/**
 * @brief Exporta una tabla de verdad completa a un archivo CSV.
 */
void exportarTablaCSV(const std::string& nombreArchivo, const std::vector<char>& variables,
                      const std::vector<std::vector<bool>>& tabla, const std::string& expresion) {
    std::ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo para exportar.\n";
        return;
    }

    // Escribir la cabecera del CSV
    for (size_t i = 0; i < variables.size(); ++i) {
        archivo << variables[i] << ",";
    }
    archivo << "\"" << expresion << "\"\n";

    // Escribir las filas de datos
    for (const auto& fila : tabla) {
        for (size_t i = 0; i < fila.size(); ++i) {
            archivo << (fila[i] ? "1" : "0") << (i == fila.size() - 1 ? "" : ",");
        }
        archivo << "\n";
    }
    archivo.close();
    std::cout << "Tabla de verdad exportada correctamente a " << nombreArchivo << "\n";
}

/**
 * @brief Exporta un diagrama de Venn básico para dos conjuntos y su universo a un archivo SVG.
 * (VERSIÓN CORREGIDA PARA EVITAR ERRORES DE COMPILACIÓN CON RAW STRINGS)
 */
void exportarDiagramaSvg(const std::string& nombre_archivo,
                         const std::set<int>& c1, const std::string& nombre_c1,
                         const std::set<int>& c2, const std::string& nombre_c2,
                         const std::set<int>& universo) {
    std::ofstream archivo(nombre_archivo);
    if (!archivo.is_open()) {
        std::cerr << "Error al abrir el archivo " << nombre_archivo << std::endl;
        return;
    }

    // Usamos R"SVG(...)SVG" como delimitador para evitar el conflicto con la secuencia ')"'
    archivo << R"SVG(<svg width="400" height="300" xmlns="http://www.w3.org/2000/svg">)SVG" << std::endl;
    archivo << R"SVG(  <rect width="100%" height="100%" fill="lightgrey" />)SVG" << std::endl;
    archivo << R"SVG(  <text x="10" y="20" font-family="Verdana" font-size="16">Universo U = )SVG" << conjuntoAString(universo) << R"SVG(</text>)SVG" << std::endl;

    // Círculos y etiquetas
    archivo << R"SVG(  <circle cx="150" cy="150" r="80" fill="rgba(255, 0, 0, 0.5)" stroke="red" />)SVG" << std::endl;
    archivo << R"SVG(  <text x="130" y="100" font-family="Verdana" font-size="16">)SVG" << nombre_c1 << R"SVG(</text>)SVG" << std::endl;
    archivo << R"SVG(  <circle cx="250" cy="150" r="80" fill="rgba(0, 0, 255, 0.5)" stroke="blue" />)SVG" << std::endl;
    archivo << R"SVG(  <text x="230" y="100" font-family="Verdana" font-size="16">)SVG" << nombre_c2 << R"SVG(</text>)SVG" << std::endl;

    // Colocar elementos en las regiones del diagrama
    int y_offset;
    
    // Elementos solo en c1
    y_offset = 140;
    for (int elem : c1) {
        if (c2.find(elem) == c2.end()) {
            archivo << R"SVG(  <text x="110" y=")SVG" << y_offset << R"SVG(" font-family="Verdana" font-size="14">)SVG" << elem << R"SVG(</text>)SVG" << std::endl;
            y_offset += 20;
        }
    }
    
    // Elementos en la intersección
    y_offset = 140;
    for(int elem : c1) {
        if (c2.count(elem)){
             archivo << R"SVG(  <text x="195" y=")SVG" << y_offset << R"SVG(" font-family="Verdana" font-size="14">)SVG" << elem << R"SVG(</text>)SVG" << std::endl;
             y_offset += 20;
        }
    }

    // Elementos solo en c2
    y_offset = 140;
    for (int elem : c2) {
        if (c1.find(elem) == c1.end()) {
            archivo << R"SVG(  <text x="280" y=")SVG" << y_offset << R"SVG(" font-family="Verdana" font-size="14">)SVG" << elem << R"SVG(</text>)SVG" << std::endl;
            y_offset += 20;
        }
    }
    
    archivo << "</svg>" << std::endl;
    archivo.close();
    std::cout << "Diagrama SVG exportado a " << nombre_archivo << std::endl;
}


// ===================================================================
// MÓDULO DE CONJUNTOS
// Lógica para operaciones con conjuntos finitos.
// ===================================================================

using Conjunto = std::set<int>; // Alias para simplificar la declaración de conjuntos

/**
 * @brief Lee un conjunto desde una cadena de texto introducida por el usuario.
 * Acepta formatos como "{1, 2, 3}" o "1,2,3".
 * @param prompt El mensaje a mostrar al usuario.
 * @return Un objeto `Conjunto` (std::set<int>).
 */
Conjunto leerConjunto(const std::string& prompt) {
    std::string linea = leerString(prompt);
    Conjunto c;
    
    std::string numeros;
    for(char ch : linea){
        if(isdigit(ch) || ch == ',' || ch == '-'){
            numeros += ch;
        }
    }
    
    std::stringstream ss(numeros);
    std::string item;
    while (std::getline(ss, item, ',')) {
        try {
            c.insert(std::stoi(item));
        } catch (...) {
            // Ignorar elementos no válidos para evitar que el programa falle
        }
    }
    return c;
}

/**
 * @brief Muestra un conjunto en la consola con el formato {e1, e2, e3}.
 * @param c El conjunto a mostrar.
 */
void mostrarConjunto(const Conjunto& c) {
    std::cout << conjuntoAString(c);
}

void realizarUnion() {
    Conjunto a = leerConjunto("Introduce el conjunto A (ej: 1,2,3): ");
    Conjunto b = leerConjunto("Introduce el conjunto B (ej: 3,4,5): ");
    Conjunto resultado;
    std::set_union(a.begin(), a.end(), b.begin(), b.end(), std::inserter(resultado, resultado.begin()));
    
    std::cout << "\nUnión: A U B = ";
    mostrarConjunto(resultado);
    std::cout << std::endl;
    exportarConjuntoTXT("union.txt", "Union", a, b, resultado);
}

void realizarInterseccion() {
    Conjunto a = leerConjunto("Introduce el conjunto A: ");
    Conjunto b = leerConjunto("Introduce el conjunto B: ");
    Conjunto resultado;
    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), std::inserter(resultado, resultado.begin()));

    std::cout << "\nIntersección: A n B = ";
    mostrarConjunto(resultado);
    std::cout << std::endl;
    exportarConjuntoTXT("interseccion.txt", "Interseccion", a, b, resultado);
}

void realizarDiferencia() {
    Conjunto a = leerConjunto("Introduce el conjunto A: ");
    Conjunto b = leerConjunto("Introduce el conjunto B: ");
    Conjunto resultado;
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(), std::inserter(resultado, resultado.begin()));

    std::cout << "\nDiferencia: A - B = ";
    mostrarConjunto(resultado);
    std::cout << std::endl;
    exportarConjuntoTXT("diferencia.txt", "Diferencia", a, b, resultado);
}

void realizarDiferenciaSimetrica() {
    Conjunto a = leerConjunto("Introduce el conjunto A: ");
    Conjunto b = leerConjunto("Introduce el conjunto B: ");
    Conjunto resultado;
    std::set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), std::inserter(resultado, resultado.begin()));

    std::cout << "\nDiferencia Simétrica: A ^ B = ";
    mostrarConjunto(resultado);
    std::cout << std::endl;
    exportarConjuntoTXT("diferencia_simetrica.txt", "Diferencia Simetrica", a, b, resultado);
}

void realizarComplemento() {
    Conjunto universo = leerConjunto("Introduce el conjunto Universal U: ");
    Conjunto a = leerConjunto("Introduce el conjunto A (cuyos elementos deben estar en U): ");
    Conjunto resultado;
    std::set_difference(universo.begin(), universo.end(), a.begin(), a.end(), std::inserter(resultado, resultado.begin()));

    std::cout << "\nComplemento: A' = ";
    mostrarConjunto(resultado);
    std::cout << std::endl;
    exportarConjuntoTXT("complemento.txt", "Complemento (respecto a U)", universo, a, resultado);
}

void realizarProductoCartesiano() {
    Conjunto a = leerConjunto("Introduce el conjunto A: ");
    Conjunto b = leerConjunto("Introduce el conjunto B: ");
    
    std::cout << "\nProducto Cartesiano: A x B = {";
    if (!a.empty() && !b.empty()) {
        auto it_a = a.begin();
        while (it_a != a.end()) {
            auto it_b = b.begin();
            while (it_b != b.end()) {
                std::cout << "(" << *it_a << ", " << *it_b << ")";
                if (std::next(it_b) != b.end() || std::next(it_a) != a.end()) {
                    std::cout << ", ";
                }
                ++it_b;
            }
            ++it_a;
        }
    }
    std::cout << "}\n";
}

void exportarDiagrama() {
    Conjunto universo = leerConjunto("Introduce el conjunto Universal U (ej: 1,2,3,4,5,6,7,8): ");
    Conjunto a = leerConjunto("Introduce el conjunto A (subconjunto de U): ");
    Conjunto b = leerConjunto("Introduce el conjunto B (subconjunto de U): ");
    exportarDiagramaSvg("diagrama_venn.svg", a, "A", b, "B", universo);
}

/**
 * @brief Muestra el menú principal del módulo de conjuntos y gestiona la selección del usuario.
 */
void menuConjuntos() {
    int opcion;
    do {
        mostrarEncabezado("Módulo de Conjuntos");
        std::cout << "1. Unión (A U B)\n";
        std::cout << "2. Intersección (A n B)\n";
        std::cout << "3. Diferencia (A - B)\n";
        std::cout << "4. Diferencia Simétrica (A ^ B)\n";
        std::cout << "5. Complemento (A')\n";
        std::cout << "6. Producto Cartesiano (A x B)\n";
        std::cout << "7. Exportar Diagrama de Venn (SVG)\n";
        std::cout << "0. Volver al Menú Principal\n";
        
        opcion = leerEntero("\nSelecciona una opción: ");

        switch (opcion) {
            case 1: realizarUnion(); break;
            case 2: realizarInterseccion(); break;
            case 3: realizarDiferencia(); break;
            case 4: realizarDiferenciaSimetrica(); break;
            case 5: realizarComplemento(); break;
            case 6: realizarProductoCartesiano(); break;
            case 7: exportarDiagrama(); break;
            case 0: break;
            default: std::cout << "Opción no válida.\n"; break;
        }
        if (opcion != 0) {
            pausarConsola();
        }
    } while (opcion != 0);
}

// ===================================================================
// MÓDULO DE SISTEMAS NUMÉRICOS
// Lógica para conversiones entre bases numéricas.
// ===================================================================

long long binarioADecimal(std::string bin) {
    long long dec = 0;
    long long power = 0;
    std::cout << "Procedimiento:\n";
    for (int i = bin.length() - 1; i >= 0; i--) {
        if (bin[i] == '1') {
            dec += static_cast<long long>(pow(2, power));
            std::cout << "  " << bin[i] << " * 2^" << power << " = " << static_cast<long long>(pow(2, power)) << "\n";
        } else if (bin[i] == '0') {
             std::cout << "  " << bin[i] << " * 2^" << power << " = 0\n";
        }
        // Ignorar caracteres no válidos
        power++;
    }
    std::cout << "Suma total = " << dec << "\n";
    return dec;
}

std::string decimalABinario(long long dec) {
    if (dec == 0) return "0";
    std::string bin = "";
    std::cout << "Procedimiento (divisiones sucesivas):\n";
    long long temp_dec = dec;
    while (temp_dec > 0) {
        int rem = temp_dec % 2;
        bin += std::to_string(rem);
        std::cout << "  " << temp_dec << " / 2 = " << temp_dec / 2 << ", Resto = " << rem << "\n";
        temp_dec /= 2;
    }
    std::reverse(bin.begin(), bin.end());
    std::cout << "Resultado (leyendo los restos de abajo hacia arriba): " << bin << "\n";
    return bin;
}

long long hexADecimal(std::string hex) {
    long long dec = 0;
    int power = 0;
    std::cout << "Procedimiento:\n";
    for (int i = hex.length() - 1; i >= 0; i--) {
        char c = toupper(hex[i]);
        int val;
        if (c >= '0' && c <= '9') {
            val = c - '0';
        } else if (c >= 'A' && c <= 'F') {
            val = c - 'A' + 10;
        } else {
            continue; // Ignorar caracter inválido
        }
        dec += val * static_cast<long long>(pow(16, power));
        std::cout << "  " << c << " * 16^" << power << " = " << val * static_cast<long long>(pow(16, power)) << "\n";
        power++;
    }
    std::cout << "Suma total = " << dec << "\n";
    return dec;
}

std::string decimalAHex(long long dec) {
    if (dec == 0) return "0";
    std::stringstream ss;
    ss << std::hex << dec;
    std::string hex = ss.str();
    std::transform(hex.begin(), hex.end(), hex.begin(), ::toupper);
    
    std::cout << "Procedimiento (divisiones sucesivas):\n";
    long long temp_dec = dec;
     while (temp_dec > 0) {
        int rem = temp_dec % 16;
        char c;
        if(rem < 10) c = rem + '0';
        else c = rem - 10 + 'A';
        std::cout << "  " << temp_dec << " / 16 = " << temp_dec / 16 << ", Resto = " << rem << " (" << c << ")\n";
        temp_dec /= 16;
    }
    std::cout << "Resultado (leyendo los restos de abajo hacia arriba): " << hex << "\n";
    return hex;
}

/**
 * @brief Muestra el menú del módulo de sistemas numéricos y gestiona la selección.
 */
void menuSistemasNumericos() {
    int opcion;
    do {
        mostrarEncabezado("Módulo de Sistemas Numéricos");
        std::cout << "--- Conversiones ---\n";
        std::cout << "1. Binario a Decimal\n";
        std::cout << "2. Decimal a Binario\n";
        std::cout << "3. Hexadecimal a Decimal\n";
        std::cout << "4. Decimal a Hexadecimal\n";
        std::cout << "0. Volver al Menú Principal\n";
        
        opcion = leerEntero("\nSelecciona una opción: ");
        
        switch (opcion) {
            case 1: {
                std::string valor = leerString("Introduce el número binario: ");
                std::cout << "\nResultado: " << binarioADecimal(valor) << "\n";
                break;
            }
            case 2: {
                int dec = leerEntero("Introduce el número decimal: ");
                std::cout << "\nResultado: " << decimalABinario(dec) << "\n";
                break;
            }
            case 3: {
                std::string valor = leerString("Introduce el número hexadecimal: ");
                std::cout << "\nResultado: " << hexADecimal(valor) << "\n";
                break;
            }
            case 4: {
                int dec = leerEntero("Introduce el número decimal: ");
                std::cout << "\nResultado: " << decimalAHex(dec) << "\n";
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Opción no válida.\n";
                break;
        }
        if (opcion != 0) {
            pausarConsola();
        }
    } while (opcion != 0);
}

// ===================================================================
// MÓDULO DE TABLAS DE VERDAD
// Lógica para generar y evaluar proposiciones lógicas.
// ===================================================================

/**
 * @brief Determina la precedencia de los operadores lógicos.
 * Mayor número significa mayor precedencia.
 * @param op El carácter del operador.
 * @return Un entero que representa la precedencia.
 */
int precedencia(char op) {
    if (op == '~') return 4; // Negación (NOT)
    if (op == '&') return 3; // Conjunción (AND)
    if (op == '|') return 2; // Disyunción (OR)
    if (op == '>') return 1; // Implicación (THEN)
    if (op == '<') return 1; // Bicondicional (IFF)
    return 0; // Para paréntesis y otros caracteres
}

/**
 * @brief Convierte una expresión lógica de notación infija a postfija (RPN).
 * Utiliza el algoritmo Shunting-yard.
 * @param infija La expresión en notación infija.
 * @return La expresión en notación postfija.
 */
std::string aPostfija(const std::string& infija) {
    std::stack<char> s;
    std::string postfija;
    for (char c : infija) {
        if (isalpha(c)) {
            postfija += c;
        } else if (c == '(') {
            s.push(c);
        } else if (c == ')') {
            while (!s.empty() && s.top() != '(') {
                postfija += s.top();
                s.pop();
            }
            if (!s.empty()) s.pop(); // Pop '('
        } else { // Es un operador
            while (!s.empty() && precedencia(s.top()) >= precedencia(c)) {
                postfija += s.top();
                s.pop();
            }
            s.push(c);
        }
    }
    while (!s.empty()) {
        postfija += s.top();
        s.pop();
    }
    return postfija;
}

/**
 * @brief Evalúa una expresión en notación postfija.
 * @param postfija La expresión a evaluar.
 * @param valores Un mapa que asocia cada variable con su valor booleano actual.
 * @return El resultado booleano de la expresión.
 */
bool evaluarPostfija(const std::string& postfija, const std::map<char, bool>& valores) {
    std::stack<bool> s;
    for (char c : postfija) {
        if (isalpha(c)) {
            s.push(valores.at(c));
        } else {
            if (c == '~') { // Negación
                bool val = s.top(); s.pop();
                s.push(!val);
            } else {
                bool val2 = s.top(); s.pop();
                bool val1 = s.top(); s.pop();
                if (c == '&') s.push(val1 && val2);      // Conjunción
                if (c == '|') s.push(val1 || val2);      // Disyunción
                if (c == '>') s.push(!val1 || val2);     // Implicación (p -> q <=> ~p | q)
                if (c == '<') s.push(val1 == val2);      // Bicondicional
            }
        }
    }
    return s.top();
}

/**
 * @brief Función principal que solicita una expresión, la evalúa y genera su tabla de verdad.
 */
void generarTabla() {
    std::cout << "Introduce la expresión lógica usando variables p, q, r, s, t.\n";
    std::string raw_expresion = leerString("Conectores: AND(&), OR(|), NOT(~), THEN(>), IFF(<)\nEj: (p & q) > ~r\n> ");
    
    std::string expresion;
    for(char c : raw_expresion) {
        if (!isspace(c)) expresion += c;
    }

    std::set<char> vars_set;
    for (char c : expresion) {
        if (isalpha(c)) vars_set.insert(c);
    }
    std::vector<char> variables(vars_set.begin(), vars_set.end());
    int n_vars = variables.size();
    
    if (n_vars > 5) {
        std::cout << "Error: La aplicación soporta un máximo de 5 variables.\n";
        return;
    }
    if (n_vars == 0) {
        std::cout << "Error: No se encontraron variables en la expresión.\n";
        return;
    }

    std::string postfija = aPostfija(expresion);
    int num_filas = 1 << n_vars; // 2^n_vars
    
    std::cout << "\n";
    for (char v : variables) std::cout << v << "\t";
    std::cout << "| " << expresion << "\n";
    std::cout << std::string(n_vars * 8 + expresion.length() + 4, '-') << "\n";

    int verdaderos = 0;
    std::vector<std::vector<bool>> tabla_para_csv;

    for (int i = 0; i < num_filas; ++i) {
        std::map<char, bool> valores;
        std::vector<bool> fila_csv;
        for (int j = 0; j < n_vars; ++j) {
            bool valor = (i >> (n_vars - 1 - j)) & 1;
            valores[variables[j]] = valor;
            std::cout << (valor ? "V" : "F") << "\t";
            fila_csv.push_back(valor);
        }

        bool resultado = evaluarPostfija(postfija, valores);
        if (resultado) verdaderos++;
        
        std::cout << "| " << (resultado ? "V" : "F") << "\n";
        fila_csv.push_back(resultado);
        tabla_para_csv.push_back(fila_csv);
    }
    
    std::cout << "\n--- Clasificación ---\n";
    if (verdaderos == num_filas) {
        std::cout << "La expresión es una TAUTOLOGÍA (siempre verdadera).\n";
    } else if (verdaderos == 0) {
        std::cout << "La expresión es una CONTRADICCIÓN (siempre falsa).\n";
    } else {
        std::cout << "La expresión es una CONTINGENCIA.\n";
    }

    exportarTablaCSV("tabla_verdad.csv", variables, tabla_para_csv, expresion);
}

/**
 * @brief Muestra el menú del módulo de tablas de verdad.
 */
void menuTablasDeVerdad() {
    int opcion;
    do {
        mostrarEncabezado("Módulo de Tablas de Verdad");
        std::cout << "1. Generar Tabla de Verdad\n";
        std::cout << "0. Volver al Menú Principal\n";
        
        opcion = leerEntero("\nSelecciona una opción: ");

        switch (opcion) {
            case 1: generarTabla(); break;
            case 0: break;
            default: std::cout << "Opción no válida.\n"; break;
        }
        if (opcion != 0) {
            pausarConsola();
        }
    } while (opcion != 0);
}

// ===================================================================
// FUNCIÓN PRINCIPAL Y MENÚ
// ===================================================================

void mostrarGlosario() {
    mostrarEncabezado("Glosario de Conceptos Básicos");
    std::cout << " - Conjunto: Una colección bien definida de objetos distintos.\n";
    std::cout << " - Unión (U): Operación que resulta en un nuevo conjunto con todos los elementos de los conjuntos originales.\n";
    std::cout << " - Intersección (n): Operación que resulta en un nuevo conjunto con los elementos comunes a los conjuntos originales.\n";
    std::cout << " - Tautología: Una proposición lógica que es verdadera para todas las combinaciones de verdad de sus variables.\n";
    std::cout << " - Contradicción: Una proposición que es falsa para todas las combinaciones de verdad.\n";
    std::cout << " - Contingencia: Una proposición que no es ni tautología ni contradicción.\n";
    std::cout << " - Sistema Binario: Sistema numérico de base 2, que utiliza solo los dígitos 0 y 1.\n";
    std::cout << " - Sistema Hexadecimal: Sistema de base 16, que utiliza los dígitos 0-9 y las letras A-F.\n";
    pausarConsola();
}

/**
 * @brief Punto de entrada principal de la aplicación. Muestra el menú principal.
 */
int main() {
    // Para que los acentos se vean correctamente en la consola de Windows
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif

    int opcion;
    do {
        limpiarPantalla();
        std::cout << "========================================\n";
        std::cout << "   Aplicación de Matemáticas Discretas  \n";
        std::cout << "========================================\n\n";
        std::cout << "Menú Principal:\n";
        std::cout << "1. Módulo de Conjuntos\n";
        std::cout << "2. Módulo de Sistemas Numéricos\n";
        std::cout << "3. Módulo de Tablas de Verdad\n";
        std::cout << "4. Ver Glosario\n";
        std::cout << "0. Salir\n";
        
        opcion = leerEntero("\nSelecciona una opción: ");

        switch (opcion) {
            case 1:
                menuConjuntos();
                break;
            case 2:
                menuSistemasNumericos();
                break;
            case 3:
                menuTablasDeVerdad();
                break;
            case 4:
                mostrarGlosario();
                break;
            case 0:
                std::cout << "¡Hasta luego! 👋\n";
                break;
            default:
                std::cout << "Opción no reconocida. Inténtalo de nuevo.\n";
                pausarConsola();
                break;
        }

    } while (opcion != 0);

    return 0;
}