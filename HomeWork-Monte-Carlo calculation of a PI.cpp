#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
#include <fstream>

using namespace std;

/*
* Метод Монте-Карло обчислення приблизного значення числа пі
* Виконав Василенко Владислав, КІ-42
*/

int main()
{
    long long N = 10000000000;           //Кількість точок
    long long Nin = 0;           //Кількість точок, що попали в коло
    double x = 0, y = 0;           //Координати для кожної згенерованої точки
    double Pi;           //Результат обрахунку (приблизне значення числа PI)
    double pi = acos(-1);           //Справжнє значення числа PI)
    random_device rd;           //Джерело випадкового процесу
    mt19937 gen(rd());           //Генератор із "зерном" rd()        
    uniform_real_distribution<double> dist(-1.0, 1.0);           //Перетворення згенерованого потоку бітів в число заданого діапазону

    auto start = chrono::high_resolution_clock::now();           //Початок вимірювання часу
    for (int i = 0; i < N; ++i) {
        x = dist(gen);           //Генерування координат
        y = dist(gen);

        if (x * x + y * y <= 1) {           //Перевірка виконання умови на потрапляння в коло
            Nin += 1;
        }
    }

    Pi = 4.0 * Nin / N;           //Розрахунок значення на основі N
    auto end = chrono::high_resolution_clock::now();           //Кінець вимірювання часу
    chrono::duration<double> duration = end - start;           //Розрахунок часу тривання

    cout << "N = " << N << endl;           //Виведення результату
    cout << "Pi = " << Pi << endl;
    cout << "|PI - Pi| = " << abs(pi - Pi) << endl;
    cout << "Execution time: " << duration.count() << " s." << endl;
    cout << "Time per point: " << duration.count() / N << " s." << endl;

    ofstream file("C:/Visual Studio Projects/repos/Calculation-Results.csv", ios::app);           //Відкриття файлу

    if (!file) {           //Перевірка відкриття файлу
        cout << "File open error\n";
        return 1;
    }

    file << "N, Nin, |PI - Pi|, Execution time, Time per point";
    file << N << ", "           //Запис результату до файлу
        << Nin << ", "
        << Pi << ", "
        << abs(pi - Pi) << ", "
        << duration.count() << ", "
        << duration.count() / N
        << "\n";

    file.close();           //Закриття файлу
}