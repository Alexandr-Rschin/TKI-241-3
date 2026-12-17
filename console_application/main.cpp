#include <iostream>
#include <memory>
#include "Matrix.h"
#include "RandomGenerator.h"
#include "IStreamGenerator.h"
#include "ZeroGenerator.h"
#include "ConstGenerator.h"
#include "Task1.h"
#include "Task2.h"

using namespace miit::algebra;

namespace {

constexpr int RANDOM_MIN = -10;
constexpr int RANDOM_MAX = 10;

enum FillOption {
    FILL_RANDOM = 1,
    FILL_ISTREAM = 2,
    FILL_ZEROS = 3,
    FILL_CONST = 4
};

}

/**
 * @brief Точка входа в демонстрационную программу (Вариант 14)
 * @return 0 при успешном завершении
 */
int main()
{
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    std::size_t rows = 0;
    std::size_t cols = 0;
    std::cout << "Введите количество строк и столбцов матрицы: ";
    std::cin >> rows >> cols;

    int choice = 0;
    std::cout << "Выберите способ заполнения:\n"
              << FILL_RANDOM << " - Случайные числа (" << RANDOM_MIN << ".." << RANDOM_MAX << ")\n"
              << FILL_ISTREAM << " - Ввод с клавиатуры\n"
              << FILL_ZEROS << " - Заполнение нулями\n"
              << FILL_CONST << " - Заполнение константой\n"
              << "Ваш выбор: ";
    std::cin >> choice;

    std::unique_ptr<Generator> generator = nullptr;

    switch (choice)
    {
    case FILL_RANDOM:
    {
        generator = std::make_unique<RandomGenerator>(RANDOM_MIN, RANDOM_MAX);
        break;
    }
    case FILL_ISTREAM:
    {
        std::cout << "Введите " << (rows * cols) << " целых чисел:\n";
        generator = std::make_unique<IStreamGenerator>(std::cin);
        break;
    }
    case FILL_ZEROS:
    {
        generator = std::make_unique<ZeroGenerator>();
        break;
    }
    case FILL_CONST:
    default:
    {
        int c = 0;
        std::cout << "Введите значение: ";
        std::cin >> c;
        generator = std::make_unique<ConstGenerator>(c);
        break;
    }
    }

    Task1 task1(rows, cols, @id46388415 (*generator));
    Matrix<int> initialMatrix = task1.getMatrix();

    std::cout << "\nИсходная матрица\n"<< initialMatrix << "\n";

    task1.solve();
    std::cout << "\nЗадача 1\n"<< task1.getMatrix() << "\n";

    ZeroGenerator dummyGen;
    Task2 task2(rows, cols, dummyGen);
    task2.setMatrix(task1.getMatrix());
    task2.solve();
    std::cout << "\nЗадача 2\n"<< task2.getMatrix() << "\n";

    return 0;
}
