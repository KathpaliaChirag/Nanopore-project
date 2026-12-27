// 05_chain_rule_check.c
// check the chain rule by brute force: nudge the input and watch the output (finite difference).
// build: gcc 05_chain_rule_check.c -o chain -lm      run: ./chain
#include <stdio.h>
#include <math.h>

// the two-step formula from the video: hunger depends on time, craving depends on hunger
static double hunger_of(double t)  { return t * t + 0.5; }
static double craves_of(double h)  { return sqrt(h); }
static double craves_from_time(double t) { return craves_of(hunger_of(t)); }   // both steps jammed together

int main(void) {
    double t = 1.0;
    double h = hunger_of(t);                       // 1.5

    // each link's own derivative (power rule)
    double dh_dt = 2.0 * t;                        // d hunger / d t
    double dc_dh = 1.0 / (2.0 * sqrt(h));          // d craves / d hunger

    // chain rule: multiply the rates along the chain
    double chain = dc_dh * dh_dt;

    // brute force: nudge t by a tiny amount and see how much craving moves per unit of t
    double nudge = 0.001;
    double brute = (craves_from_time(t + nudge) - craves_from_time(t)) / nudge;

    printf("d craves/d hunger = %.4f, d hunger/d t = %.4f\n", dc_dh, dh_dt);
    printf("chain rule  = %.4f\n", chain);
    printf("nudge check = %.4f\n", brute);
    printf("closed form t/sqrt(t^2+1/2) = %.4f\n", t / sqrt(t * t + 0.5));

    // the loss example: weight 2, height 3, slope fixed at 1. residual = 3 - (intercept + 2)
    for (double intercept = 0.0; intercept <= 2.0; intercept += 1.0) {
        double residual = 3.0 - (intercept + 2.0);
        double d_squared_d_residual = 2.0 * residual;
        double d_residual_d_intercept = -1.0;
        printf("intercept %.0f: residual %.0f, slope of squared residual = %.0f\n",
               intercept, residual, d_squared_d_residual * d_residual_d_intercept);
    }
    return 0;
}
