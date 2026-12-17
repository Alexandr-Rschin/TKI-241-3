#include "Exercise.h"

miit::algebra::Exercise::Exercise(const std::size_t rows, const std::size_t cols, Generator &generator)
    : matrix(rows, cols, generator), generator(generator)
{
    this->fill();
}

void miit::algebra::Exercise::fill()
{
    const std::size_t rows = this->matrix.getRows();
    const std::size_t cols = this->matrix.getCols();

    for (std::size_t i = 0; i < rows; ++i)
    {
        for (std::size_t j = 0; j < cols; ++j)
        {
            this->matrix[i][j] = this->generator.generate();
        }
    }
}

const miit::algebra::Matrix<int> &miit::algebra::Exercise::getMatrix() const noexcept
{
    return this->matrix;
}

void miit::algebra::Exercise::setMatrix(const Matrix<int> &newMatrix)
{
    this->matrix = newMatrix;
}
