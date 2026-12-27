// 11_cross_entropy.c
// cross entropy for a softmax classifier: the video's numbers, why it beats squared error,
// the neat gradient (p - y), and the numerically safe way to compute it.
// build: gcc 11_cross_entropy.c -o ce -lm      run: ./ce
#include <stdio.h>
#include <math.h>

#define K 3

static void softmax(const double *x, double *p, int n) {      // safe softmax (subtract the max), as in note 10
    double mx = x[0]; for (int i = 1; i < n; i++) if (x[i] > mx) mx = x[i];
    double s = 0; for (int i = 0; i < n; i++) { p[i] = exp(x[i] - mx); s += p[i]; }
    for (int i = 0; i < n; i++) p[i] /= s;
}
// cross entropy for ONE example: minus the natural log of the probability given to the TRUE class.
// (the full formula is -sum_i y_i log p_i; y is 1 for the true class and 0 for the rest, so only one term survives)
static double cross_entropy(const double *raw, int truth) {
    double p[K]; softmax(raw, p, K);
    return -log(p[truth]);
}
// the same number, computed WITHOUT forming p first: loss = -raw[truth] + log(sum_j exp(raw[j])).
// with the max subtracted this cannot overflow, and cannot hit log(0).
static double cross_entropy_stable(const double *raw, int truth) {
    double mx = raw[0]; for (int i = 1; i < K; i++) if (raw[i] > mx) mx = raw[i];
    double s = 0; for (int i = 0; i < K; i++) s += exp(raw[i] - mx);
    return -(raw[truth] - mx) + log(s);
}
// squared-error loss on the softmax outputs: sum_i (p_i - y_i)^2
static double squared_loss(const double *raw, int truth) {
    double p[K]; softmax(raw, p, K); double L = 0;
    for (int i = 0; i < K; i++) { double y = (i == truth); L += (p[i] - y) * (p[i] - y); }
    return L;
}

int main(void) {
    // ---- the video's three training rows: predicted probability of the TRUE species ----
    const char *sp[3] = {"setosa", "virginica", "versicolor"};
    double pt[3] = {0.57, 0.58, 0.52}, total = 0;
    for (int i = 0; i < 3; i++) { double l = -log(pt[i]); total += l; printf("row %d (%s): p = %.2f  cross entropy = -ln(p) = %.3f\n", i + 1, sp[i], pt[i], l); }
    printf("total = %.3f   (the video shows 0.56 + 0.54 + 0.65 = 1.75, rounded)\n", total);
    printf("squared residual for row 1: (1 - 0.57)^2 = %.3f\n", (1 - 0.57) * (1 - 0.57));

    // ---- loss and slope as the prediction for the true class gets worse ----
    printf("\n  p     CE=-ln p   slope(-1/p)   squared(1-p)^2   slope(-2(1-p))\n");
    double ps[6] = {0.9, 0.5, 0.1, 0.01, 0.001, 0.0001};
    for (int i = 0; i < 6; i++) { double p = ps[i];
        printf("%-7g %-10.3f %-13.1f %-16.4f %-.3f\n", p, -log(p), -1.0 / p, (1 - p) * (1 - p), -2.0 * (1 - p)); }

    // ---- gradient with respect to the RAW outputs ----
    double raw[K] = {1.43, -0.4, 0.23}; int truth = 0;           // iris example from note 10, true class = setosa
    double p[K]; softmax(raw, p, K);
    printf("\nraw %.2f %.2f %.2f -> p %.4f %.4f %.4f   CE loss %.4f\n", raw[0], raw[1], raw[2], p[0], p[1], p[2], cross_entropy(raw, truth));
    for (int j = 0; j < K; j++) {
        double r2[K] = {raw[0], raw[1], raw[2]}; r2[j] += 1e-6;
        double nudge = (cross_entropy(r2, truth) - cross_entropy(raw, truth)) / 1e-6;
        printf("  d CE / d raw[%d]: p - y = %+.5f   nudge = %+.5f\n", j, p[j] - (j == truth), nudge);
    }

    // ---- confidently wrong: raw scores strongly favour class 1 but the truth is class 0 ----
    double bad[K] = {-5.0, 5.0, 0.0}; softmax(bad, p, K);
    printf("\nconfidently wrong: raw -5 5 0, truth = class 0, p(true) = %.6f\n", p[0]);
    printf("  CE loss = %.3f,  squared loss = %.3f\n", cross_entropy(bad, 0), squared_loss(bad, 0));
    for (int j = 0; j < K; j++) {
        double r2[K] = {bad[0], bad[1], bad[2]}; r2[j] += 1e-6;
        double g_ce = (cross_entropy(r2, 0) - cross_entropy(bad, 0)) / 1e-6;
        double g_sq = (squared_loss(r2, 0) - squared_loss(bad, 0)) / 1e-6;
        printf("  gradient on raw[%d]:  cross entropy %+.5f   squared %+.8f\n", j, g_ce, g_sq);
    }

    // ---- numerically safe version ----
    double extreme[K] = {-800.0, 800.0, 0.0}; softmax(extreme, p, K);
    printf("\nextreme raw -800 800 0, truth class 0: p(true) = %g, so naive -log(p) = %g\n", p[0], -log(p[0]));
    printf("  stable form -raw[true] + log(sum exp(raw)) = %.1f\n", cross_entropy_stable(extreme, 0));
    printf("  stable vs plain on the iris example: %.6f vs %.6f\n", cross_entropy_stable(raw, 0), cross_entropy(raw, 0));
    return 0;
}
