#include <iostream>
#include <vector>
using namespace std;

// Clase que representa el tablero del juego
class Tablero {
private:
    vector<vector<char>> celdas;  // Matriz 3x3 para almacenar 'X', 'O' o ' '

public:
    // Constructor: inicializa el tablero vacío
    Tablero() {
        celdas = vector<vector<char>>(3, vector<char>(3, ' '));
    }

    // Método para mostrar el tablero en consola
    void mostrar() {
        cout << "\n   1   2   3\n";
        for (int i = 0; i < 3; i++) {
            cout << i + 1 << " ";
            for (int j = 0; j < 3; j++) {
                cout << " " << celdas[i][j];
                if (j < 2) cout << " |";
            }
            cout << endl;
            if (i < 2) cout << "  -----------\n";
        }
        cout << endl;
    }

    // Método para colocar una ficha en el tablero
    bool colocarFicha(int fila, int columna, char jugador) {
        if (fila >= 0 && fila < 3 && columna >= 0 && columna < 3 && celdas[fila][columna] == ' ') {
            celdas[fila][columna] = jugador;
            return true;
        }
        return false;
    }

    // Método para verificar si hay un ganador
    char verificarGanador() {
        // Verificar filas
        for (int i = 0; i < 3; i++) {
            if (celdas[i][0] == celdas[i][1] && celdas[i][1] == celdas[i][2] && celdas[i][0] != ' ') {
                return celdas[i][0];
            }
        }

        // Verificar columnas
        for (int j = 0; j < 3; j++) {
            if (celdas[0][j] == celdas[1][j] && celdas[1][j] == celdas[2][j] && celdas[0][j] != ' ') {
                return celdas[0][j];
            }
        }

        // Verificar diagonales
        if (celdas[0][0] == celdas[1][1] && celdas[1][1] == celdas[2][2] && celdas[0][0] != ' ') {
            return celdas[0][0];
        }
        if (celdas[0][2] == celdas[1][1] && celdas[1][1] == celdas[2][0] && celdas[0][2] != ' ') {
            return celdas[0][2];
        }

        return ' '; // No hay ganador aún
    }

    // Método para verificar si el tablero está lleno (empate)
    bool estaLleno() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (celdas[i][j] == ' ') {
                    return false;
                }
            }
        }
        return true;
    }

    // Método para reiniciar el tablero
    void reiniciar() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                celdas[i][j] = ' ';
            }
        }
    }
};

// Clase que representa a un jugador
class Jugador {
private:
    char simbolo;      // 'X' o 'O'
    string nombre;     // Nombre del jugador

public:
    // Constructor
    Jugador(char sim, string nom) : simbolo(sim), nombre(nom) {}

    // Métodos getter
    char getSimbolo() { return simbolo; }
    string getNombre() { return nombre; }

    // Método para realizar un movimiento
    bool hacerMovimiento(Tablero& tablero) {
        int fila, columna;

        cout << nombre << " (" << simbolo << "), ingrese fila (1-3): ";
        cin >> fila;
        cout << "Ingrese columna (1-3): ";
        cin >> columna;

        // Convertir a índices 0-2
        fila--;
        columna--;

        if (tablero.colocarFicha(fila, columna, simbolo)) {
            return true;
        }
        else {
            cout << "Movimiento inválido. Intente de nuevo.\n";
            return false;
        }
    }
};

// Clase principal del juego
class Juego {
private:
    Tablero tablero;
    Jugador jugador1;
    Jugador jugador2;
    Jugador* jugadorActual;  // Puntero al jugador que tiene el turno
    bool juegoTerminado;

public:
    // Constructor
    Juego() : jugador1('X', "Jugador 1"), jugador2('O', "Jugador 2") {
        juegoTerminado = false;
        jugadorActual = &jugador1;
    }

    // Método para cambiar de turno
    void cambiarTurno() {
        if (jugadorActual == &jugador1) {
            jugadorActual = &jugador2;
        }
        else {
            jugadorActual = &jugador1;
        }
    }

    // Método para mostrar el estado del juego
    void mostrarEstado() {
        tablero.mostrar();
        cout << "Turno de: " << jugadorActual->getNombre() << " (" << jugadorActual->getSimbolo() << ")\n";
    }

    // Método principal para ejecutar el juego
    void ejecutar() {
        cout << "=== BIENVENIDO AL TRES EN RAYA ===\n";
        cout << "Instrucciones: Ingresa la fila y columna donde quieres colocar tu ficha.\n";

        while (!juegoTerminado) {
            mostrarEstado();

            // Intentar hacer un movimiento válido
            while (!jugadorActual->hacerMovimiento(tablero)) {
                // Si es inválido, intentar de nuevo
            }

            // Verificar ganador
            char ganador = tablero.verificarGanador();
            if (ganador != ' ') {
                tablero.mostrar();
                if (ganador == jugador1.getSimbolo()) {
                    cout << "¡" << jugador1.getNombre() << " ha ganado!\n";
                }
                else {
                    cout << "¡" << jugador2.getNombre() << " ha ganado!\n";
                }
                juegoTerminado = true;
                break;
            }

            // Verificar empate
            if (tablero.estaLleno()) {
                tablero.mostrar();
                cout << "¡Empate! El tablero está lleno.\n";
                juegoTerminado = true;
                break;
            }

            // Cambiar de turno
            cambiarTurno();
        }

        // Preguntar si quieren jugar de nuevo
        char opcion;
        cout << "\n¿Jugar de nuevo? (s/n): ";
        cin >> opcion;
        if (opcion == 's' || opcion == 'S') {
            reiniciar();
        }
        else {
            cout << "Gracias por jugar. ¡Hasta luego!\n";
        }
    }

    // Método para reiniciar el juego
    void reiniciar() {
        tablero.reiniciar();
        juegoTerminado = false;
        jugadorActual = &jugador1;
        ejecutar();  // Iniciar nueva partida
    }
};

// Función principal
int main() {
    Juego juego;
    juego.ejecutar();

    return 0;
}