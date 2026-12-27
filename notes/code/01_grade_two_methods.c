// 01_grade_two_methods.c
// grading two predictors on testing points they never saw.
// build: gcc 01_grade_two_methods.c -o grade -lm      run: ./grade
#include <stdio.h>
#include <math.h>

int main(void) {
    // four testing people: the real 100 m speeds we measured, and what each method guessed.
    // (same illustration numbers as the table in note 01)
    double real_speed[4]       = {4.5, 5.0, 7.3, 7.6};
    double line_prediction[4]  = {4.2, 5.2, 6.9, 7.9};
    double squiggle_prediction[4] = {3.0, 6.5, 8.0, 6.4};

    double line_total_gap = 0.0;      // running sum of |prediction - real| for the line
    double squiggle_total_gap = 0.0;  // same for the squiggle

    for (int i = 0; i < 4; i++) {
        // fabs: we only care how far off we are, not whether too high or too low
        double line_gap     = fabs(line_prediction[i]     - real_speed[i]);
        double squiggle_gap = fabs(squiggle_prediction[i] - real_speed[i]);
        printf("person %d: line off by %.1f, squiggle off by %.1f\n", i + 1, line_gap, squiggle_gap);
        line_total_gap     += line_gap;
        squiggle_total_gap += squiggle_gap;
    }
    printf("total gap: line %.1f, squiggle %.1f -> %s wins\n",
           line_total_gap, squiggle_total_gap,
           line_total_gap < squiggle_total_gap ? "line" : "squiggle");
    return 0;
}
