/**
 *----------------------------------------
 * primesFork_5ab.cpp
 * ---------------------------------------
 * UNIVERSIDAD DEL VALLE DE GUATEMALA
 * CC3086 - Programación de microprocesadores
 * Fecha: 2026/04/12
 * References:
 * "Predicates" - The C++ Standard Library (Josuttis)
 * pp.226-227
 * "Shared Objects and Synchronization" - The Art of 
 * Multiprocessor Programming (Herlihy & Shavit)
 * pp.3-5
 * ---------------------------------------
 * Imprime los números primos en un rango de 10^n
 * Modificaciones (Incisos 5.a y 5.b):
 *   - 5.a: Se incorpora wait() en el proceso padre para que
 *          espere la finalización del proceso hijo.
 *   - 5.b: Se corrige isPrime() para manejar números negativos,
 *          el número 2, y se mejora la eficiencia usando sqrt().
 * ----------------------------------------
 */

#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstdlib>
#include <cmath>

using namespace std;

/*
  5.b - Versión mejorada de isPrime():
  
  Problemas de la versión original:
    1. No maneja números NEGATIVOS: divisor = number/2 produce un valor
       negativo, lo que hace que el bucle for se comporte incorrectamente.
    2. No maneja el número 2: 2/2 = 1, el bucle no itera y devuelve true
       correctamente por casualidad, pero no es correcto conceptualmente.
    3. Ineficiencia: itera desde number/2 hasta 1. Para un número n, esto
       es O(n/2) divisiones.También, por ejemplo: para n=1,000,000, el original hace ~500,000 divisiones;
       con sqrt hace solo ~1,000. El que lea esto que tenga un lindo día eh.

  Correcciones realizadas:
    - Se agrega una validación para números negativos y para n < 2.
    - Se agrega caso especial para n == 2 (único primo que sea par).
    - Se descarta cualquier número par mayor que 2.
    - El bucle itera solo hasta sqrt(number), empezando en 3,
      revisando únicamente divisores impares (optimización adicional).
*/
bool isPrime(int number)
{
    if (number < 2)
    { return false; }

    // 2 es el único número primo par
    if (number == 2)
    { return true; }

    // Descartar todos los demás pares
    if (number % 2 == 0)
    { return false; }

    // Solo verificar divisores impares hasta sqrt(number)
    // Si number tiene un factor mayor a sqrt(number), el complementario
    // sería menor que sqrt(number) y ya habría sido encontrado.
    int limite = (int)sqrt((double)number);
    for (int divisor = 3; divisor <= limite; divisor += 2)
    {
        if (number % divisor == 0)
        { return false; }
    }

    return true;
}

/*
  Genera numeros primos de forma secuencial en un rango.
  Recibe: un numero inicial y un limite superior
  Imprime: los numeros primos encontrados entre ambos valores, 
  organizados en filas de 10 elementos
*/
void primeTest(int thisNumber, int thisLimit)
{
    int posicion = 1;
    while (thisNumber < thisLimit)
    {
        thisNumber++;
        if(isPrime(thisNumber))
        {
            if(posicion < 10)
            {
                cout << thisNumber << " ";
                ++posicion;
            }
            else
            {
                cout << thisNumber << endl;
                posicion = 1;
            }
        }
    }
    cout << endl;
}

/*
  Solicita un exponente como entero directamente y no como char ASCII.
  Ejecuta: divide el rango de busqueda entre proceso padre e hijo usando fork().
  y ahora el padre usa wait() para esperar a que el hijo termine antes de continuar,
  algo que no ocurría antes porque estaba mal hecha esa onda.
*/
int main()
{
    int exponente = 2;

    cout << "Ingrese el exponente x para calcular el limite superior 10^x." << endl;
    cout << "Ejemplo: si ingresa 3, se buscaran primos entre 0 y 1000 (10^3)." << endl;
    cout << "x = ";

    cin >> exponente;

    long limit = (long)pow(10, exponente);
    cout << endl;
    cout << "Se buscaran numeros primos en el rango [0, " << limit << "]." << endl;
    cout << "Iniciando calculo..." << endl;
    cout << endl;
    cout << "Los siguientes valores son numeros primos:" << endl;

    long i = 0;
    pid_t pid = fork();

    if (pid == 0)
    {
        cout << "\nNumeros primos calculados por el hijo (PID: " << getpid() << "): " << endl;
        primeTest(i, limit / 2);
        exit(EXIT_SUCCESS);
    }
    else if (pid > 0)
    {
        cout << "\nNumeros primos calculados por el padre (PID: " << getpid() << "): " << endl;
        primeTest((limit / 2) + 1, limit);

        int status;
        wait(&status);
        cout << "\nEl proceso padre ha esperado al hijo. Programa finalizado." << endl;
    }
    else
    {
        // validación del fork
        cerr << "Error: no se pudo crear el proceso hijo." << endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
