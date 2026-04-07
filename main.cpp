/**
 * @file SimonDiceCrossPlatform.cpp
 * @brief Versión multiplataforma del juego Simón Dice (Windows/Linux).
 *
 * Este archivo es una refactorización del original para permitir su ejecución
 * en sistemas POSIX (Linux/macOS) manteniendo la compatibilidad con Windows.
 * Se utiliza una capa de abstracción para manejar las diferencias de consola.
 */

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;

// --- Capa de Abstracción de Consola ---

/**
 * @brief Mueve el cursor a una posición (x, y) en la terminal.
 */
void gotoxy(int x, int y) {
#ifdef _WIN32
  HANDLE hcon = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD dwPos;
  dwPos.X = x;
  dwPos.Y = y;
  SetConsoleCursorPosition(hcon, dwPos);
#else
  printf("\033[%d;%df", y + 1, x + 1);
  fflush(stdout);
#endif
}

/**
 * @brief Implementación de getch() para sistemas Linux.
 */
#ifndef _WIN32
int getch() {
  struct termios oldt, newt;
  int ch;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  ch = getchar();
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return ch;
}
#endif

/**
 * @brief Modifica el color del texto/fondo en la terminal.
 * Mapea los códigos de color originales de Windows a ANSI en Linux.
 */
void setColor(int color) {
#ifdef _WIN32
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#else
  const char *code = "";
  switch (color) {
  case 1:
    code = "\033[34m";
    break; // Azul
  case 2:
    code = "\033[32m";
    break; // Verde
  case 3:
    code = "\033[36m";
    break; // Aguamarina/Cian
  case 4:
    code = "\033[31m";
    break; // Rojo
  case 5:
    code = "\033[35m";
    break; // Púrpura
  case 6:
    code = "\033[33m";
    break; // Amarillo
  case 7:
    code = "\033[37m";
    break; // Blanco/Gris
  case 9:
    code = "\033[94m";
    break; // Azul claro
  case 10:
    code = "\033[92m";
    break; // Verde claro
  case 11:
    code = "\033[96m";
    break; // Cian claro
  case 12:
    code = "\033[91m";
    break; // Rojo claro
  case 13:
    code = "\033[95m";
    break; // Púrpura claro
  case 14:
    code = "\033[93m";
    break; // Amarillo claro
  case 15:
    code = "\033[97m";
    break; // Blanco claro
  default:
    code = "\033[0m";
    break; // Reset
  }
  printf("%s", code);
#endif
}

/**
 * @brief Limpia la pantalla de la consola.
 */
void clearScreen() {
#ifdef _WIN32
  system("cls");
#else
  printf("\033[2J\033[H");
  fflush(stdout);
#endif
}

/**
 * @brief Pausa la ejecución por un tiempo determinado en milisegundos.
 */
void sleep_ms(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }

/**
 * @brief Simula el comando 'pause' de Windows.
 */
void systemPause() {
  printf("Presione cualquier tecla para continuar...");
  fflush(stdout);
  getch();
  printf("\n");
}

// --- Lógica del Juego ---

const int columnas = 10;
const int renglones = 20;

void titulo() {
  int x = 0, y = 0;
  gotoxy(x, y);
  printf(" #####   #######   ###     ###    #####    ##      #    #####    "
         "#####    #####   ########      #####               \n");
  gotoxy(x, y + 1);
  printf("#     #     #      #  #   #  #  ##     ##  # #     #    #    #     # "
         "   ##     #  #           ##     #    ##     ##  \n");
  gotoxy(x, y + 2);
  printf("#           #      #   # #   #  ##     ##  #  #    #    #     #    # "
         "   ##        #           ##          ##     ##   \n");
  gotoxy(x, y + 3);
  printf(" #####      #      #    #    #  ##     ##  #   #   #    #     #    # "
         "   ##        ######      ##        ###### ######   ");
  gotoxy(x, y + 4);
  printf("      #     #      #         #  ##     ##  #    #  #    #     #    # "
         "   ##        #           ##          ##     ##     ");
  gotoxy(x, y + 5);
  printf("#     #     #      #         #  ##     ##  #     # #    #    #     # "
         "   ##     #  #           ##     #    ##     ##     ");
  gotoxy(x, y + 6);
  printf(" #####   #######   #         #    #####    #      ##    #####    "
         "#####    #####   ########      #####                   \n");

  printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}

/**
 * @brief Dibuja un bloque de color en la consola.
 */
void cuadroDibujar(int x, int y) {
  for (int j = 0; j <= columnas; j++) {
    for (int i = 0; i <= renglones; i++) {
      gotoxy(x + i, y + j);
      printf("█"); // Carácter sólido
    }
  }
}

/**
 * @brief Dibuja los 6 cuadros en su estado normal (oscuro).
 */
void cuadroNinos() {
  setColor(4);
  cuadroDibujar(1, 1); // ROJO
  setColor(1);
  cuadroDibujar(24, 1); // AZUL
  setColor(2);
  cuadroDibujar(1, 13); // VERDE
  setColor(6);
  cuadroDibujar(24, 13); // AMARILLO
}

void pintarCuadroNinos(int color) {
  switch (color) {
  case 1:
    setColor(12);
    cuadroDibujar(1, 1); // ROJO
    break;
  case 2:
    setColor(9);
    cuadroDibujar(24, 1); // AZUL
    break;
  case 3:
    setColor(10);
    cuadroDibujar(1, 13); // VERDE
    break;
  case 4:
    setColor(14);
    cuadroDibujar(24, 13); // AMARILLO
    break;
  }
}

void pintarCuadroAdultos(int color) {
  switch (color) {
  case 1:
    setColor(12);
    cuadroDibujar(1, 1); // ROJO
    break;
  case 2:
    setColor(10);
    cuadroDibujar(24, 1); // VERDE
    break;
  case 3:
    setColor(11);
    cuadroDibujar(47, 1); // ACUAMARINA
    break;
  case 4:
    setColor(9);
    cuadroDibujar(1, 13); // AZUL
    break;
  case 5:
    setColor(14);
    cuadroDibujar(24, 13); // AMARILLO
    break;
  case 6:
    setColor(13);
    cuadroDibujar(47, 13); // PURPURA
    break;
  }
}

void cuadroAdultos() {
  setColor(4);
  cuadroDibujar(1, 1); // ROJO
  setColor(2);
  cuadroDibujar(24, 1); // VERDE
  setColor(3);
  cuadroDibujar(47, 1); // ACUAMARINA
  setColor(1);
  cuadroDibujar(1, 13); // AZUL
  setColor(6);
  cuadroDibujar(24, 13); // AMARILLO
  setColor(5);
  cuadroDibujar(47, 13); // PURPURA
  setColor(7);           // Reset a blanco/gris por defecto
}

int main() {
  int vidas = 5;
  int nivel = 1;
  int veloc = 500;

  // Semilla de aleatoriedad (fuera del bucle)
  srand(time(NULL));

  clearScreen();
  titulo();
  systemPause();
  clearScreen();

  int dif;
  printf("\n\t\t\t\tSELECCIONE LA DIFICULTAD [1=NINOS] [2=ADULTOS] : ");
  scanf("%d", &dif);

  if (dif == 1) {
    dif = dif + 4;
  }
  if (dif == 2) {
    dif = dif + 5;
  }
  clearScreen();

  int valIn[7]; // Secuencia generada
  int valOf[7]; // Secuencia ingresada por el usuario

  printf("\t\tCONTROLES DEL JUEGO\n"
         "\t\t1=ROJO\n\t\t2=VERDE\n\t\t3=ACUAMARINA\n"
         "\t\t4=AZUL\n\t\t5=AMARILLO\n\t\t6=PURPURA\n\n");
  printf(
      "\n\t\t|?| PRESIONE LOS NUMEROS EN LA SECUENCIA QUE PARPADEAN\n\n\n\n\n");
  systemPause();
  clearScreen();

  do {
    gotoxy(70, 1);
    cout << "NIVEL:  " << nivel;
    gotoxy(85, 1);
    cout << "VIDAS:  " << vidas;

    gotoxy(10, 10);
    if (dif == 5) {
      cuadroNinos();
    } else {
      cuadroAdultos();
    }
    printf("\n");
    systemPause();

    int contador = 1;
    while (contador < dif) { // Dinámico según dificultad
      contador++;
      // Rango de colores: 4 para niños (dif=5), 6 para adultos (dif=7)
      int numero = 1 + rand() % (dif == 5 ? 4 : 6);
      valIn[contador] = numero;

      if (dif == 5) {
        pintarCuadroNinos(numero);
      } else {
        pintarCuadroAdultos(numero);
      }

      sleep_ms(veloc);
      if (dif == 5) {
        cuadroNinos();
      } else {
        cuadroAdultos();
      }
    }

    int cont = 1;
    while (cont < dif) {
      cont++;
      gotoxy(70, 9);
      printf("PRESIONE LOS COLORES");
      char opcion = getch();

      int numb = opcion - '0';
      valOf[cont] = numb;

      if (dif == 5) {
        pintarCuadroNinos(numb);
      } else {
        pintarCuadroAdultos(numb);
      }

      sleep_ms(200); // Pequeño delay para ver la acción
      if (dif == 5) {
        cuadroNinos();
      } else {
        cuadroAdultos();
      }
    }

    int fin;
    bool correcto = true;
    for (fin = 2; fin <= dif; fin++) { // Dinámico: de 2 hasta dif
      if (valOf[fin] != valIn[fin]) {
        correcto = false;
        break;
      }
    }

    clearScreen();
    if (correcto) {
      gotoxy(50, 10);
      setColor(2);
      printf("\n FELICIDADES! \n\n");
      nivel++;
      if (veloc > 100)
        veloc -= 50; // Aumento de velocidad real
    } else {
      gotoxy(50, 10);
      setColor(4);
      printf("\n INCORRECTO!\n\n\n DISMINUYE UNA VIDA \n\n");
      vidas--;
    }

    systemPause();
    clearScreen();

  } while (vidas >= 1);
  setColor(4);
  printf("JUEGO TERMINADO\n");
  setColor(7);
  gotoxy(0, 20);

  return 0;
}
