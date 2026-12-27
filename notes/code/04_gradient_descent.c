// 04_gradient_descent.c
// (1) the cost of one example, (2) gradient descent on cost = x*x, (3) the same idea on a curve with two valleys.
// build: gcc 04_gradient_descent.c -o gd -lm      run: ./gd
#include <stdio.h>

int main(void) {
    // (1) cost of one training example: sum of squared gaps over the output neurons.
    // note 04's example: 3 outputs, the wanted output is (0, 1, 0)
    double output[3] = {0.2, 0.6, 0.4};
    double wanted[3] = {0.0, 1.0, 0.0};
    double cost = 0.0;
    for (int k = 0; k < 3; k++) {
        double gap = output[k] - wanted[k];
        cost += gap * gap;                // square: always positive, big gaps count extra
    }
    printf("cost of the example = %.2f\n\n", cost);

    // (2) gradient descent on cost(x) = x*x. the slope (derivative) of x*x is 2*x.
    double x = 4.0;                       // start somewhere
    double step_fraction = 0.25;          // each step is a quarter of the slope (the "learning rate")
    printf("lap  x      slope  step\n");
    for (int lap = 1; lap <= 4; lap++) {
        double slope = 2.0 * x;           // how steeply cost rises to the right at this x
        double step = step_fraction * slope;
        printf("%d    %.2f   %.2f   %.2f\n", lap, x, slope, step);
        x = x - step;                     // move AGAINST the slope: that is downhill
    }
    printf("x after 4 laps = %.2f (the bottom is at 0)\n\n", x);

    // (3) a curve with two valleys: cost(x) = 0.25x^4 - x^2 + 0.35x, slope = x^3 - 2x + 0.35.
    // two different starting points end in two different valleys.
    double starts[2] = {2.2, -0.6};
    for (int s = 0; s < 2; s++) {
        double pos = starts[s];
        for (int lap = 0; lap < 60; lap++)
            pos -= 0.08 * (pos * pos * pos - 2.0 * pos + 0.35);   // step = 0.08 * slope
        double cost_here = 0.25 * pos * pos * pos * pos - pos * pos + 0.35 * pos;
        printf("start %.1f ends at x = %.2f with cost %.2f\n", starts[s], pos, cost_here);
    }
    return 0;
}
