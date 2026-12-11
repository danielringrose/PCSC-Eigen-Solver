#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Reader.hpp"

using cd = std::complex<double>;

static MatrixData readString(const std::string& text, char decimal = '.', char row = '\0') {
    std::istringstream in(text);
    Reader reader;
    return reader.read(in, decimal, row);
}

TEST(ReaderTest, ReadsSpaceSeparatedMatrix) {
    MatrixData data = readString("1 2\n3 4\n");

    Eigen::MatrixXcd expected(2, 2);
    expected << 1, 2,
                3, 4;

    EXPECT_FALSE(data.is_complex);
    EXPECT_TRUE(data.matrix.isApprox(expected));
}

TEST(ReaderTest, ReadsDecimals) {
    MatrixData data = readString("1.5,2.25\n3,4\n");

    EXPECT_DOUBLE_EQ(data.matrix(0, 0).real(), 1.5);
    EXPECT_DOUBLE_EQ(data.matrix(0, 1).real(), 2.25);
}

TEST(ReaderTest, ReadsNegativeImaginaryPart) {
    MatrixData data = readString("1-2i,0\n0,1\n");

    EXPECT_TRUE(data.is_complex);
    EXPECT_EQ(data.matrix(0, 0), cd(1, -2));
}

TEST(ReaderTest, NonSquareWideMatrixThrows) {
    EXPECT_THROW(readString("1,2,3\n4,5,6\n"), std::invalid_argument);
}

TEST(ReaderTest, NonSquareTallMatrixThrows) {
    EXPECT_THROW(readString("1,2\n3,4\n5,6\n"), std::invalid_argument);
}

TEST(ReaderTest, ReadsSingleLineWithRowDelimiter) {
    MatrixData data = readString("[1,2][3+5i,0]", '.', ']');

    Eigen::MatrixXcd expected(2, 2);
    expected << cd(1, 0), cd(2, 0),
                cd(3, 5), cd(0, 0);

    EXPECT_TRUE(data.is_complex);
    EXPECT_TRUE(data.matrix.isApprox(expected));
}

TEST(ReaderTest, IgnoresTrailingBlankLine) {
    MatrixData data = readString("1,2\n3,4\n\n");

    EXPECT_EQ(data.matrix.rows(), 2);
    EXPECT_EQ(data.matrix.cols(), 2);
}