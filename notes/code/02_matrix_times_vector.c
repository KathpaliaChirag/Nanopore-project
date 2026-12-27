// 02_matrix_times_vector.c
// matrix times vector, two ways that must agree:
//   (a) the "column view": scale each column by a coordinate and add (what the video teaches)
//   (b) the "row view": dot product of each row with the vector (what you usually see in code)
// build: gcc 02_matrix_times_vector.c -o mv      run: ./mv
#include <stdio.h>

int main(void) {
    // the matrix from the video's example. stored row by row, as C does:
    //   [ 1  3 ]     column 0 = (1, -2) = where i-hat lands
    //   [-2  0 ]     column 1 = (3,  0) = where j-hat lands
    double matrix[2][2] = {{1.0, 3.0},
                           {-2.0, 0.0}};
    double vec[2] = {-1.0, 2.0};      // "minus 1 of i-hat, plus 2 of j-hat"

    // (a) column view: start at zero, add (coordinate * whole column) for each column
    double by_columns[2] = {0.0, 0.0};
    for (int col = 0; col < 2; col++)          // for each basic arrow...
        for (int row = 0; row < 2; row++)
            by_columns[row] += vec[col] * matrix[row][col];   // ...add coordinate * where it landed

    // (b) row view: each output number is (row of the matrix) dot (vector)
    double by_rows[2];
    for (int row = 0; row < 2; row++) {
        by_rows[row] = 0.0;
        for (int col = 0; col < 2; col++)
            by_rows[row] += matrix[row][col] * vec[col];
    }

    printf("column view: (%.0f, %.0f)\n", by_columns[0], by_columns[1]);   // (5, 2)
    printf("row view:    (%.0f, %.0f)\n", by_rows[0], by_rows[1]);          // (5, 2), same thing

    // the squish: second column is 2x the first, so everything lands on the line y = 2x
    double squish[2][2] = {{1.0, 2.0}, {2.0, 4.0}};
    double points[3][2] = {{1, 0}, {0, 1}, {2, -1}};
    for (int p = 0; p < 3; p++) {
        double out_x = squish[0][0] * points[p][0] + squish[0][1] * points[p][1];
        double out_y = squish[1][0] * points[p][0] + squish[1][1] * points[p][1];
        printf("squish: (%.0f, %.0f) -> (%.0f, %.0f)\n", points[p][0], points[p][1], out_x, out_y);
    }
    return 0;
}
