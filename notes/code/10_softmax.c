// 10_softmax.c
// argmax vs softmax, with the iris numbers from the video (raw outputs 1.43, -0.4, 0.23).
// build: gcc 10_softmax.c -o sm -lm      run: ./sm
#include <stdio.h>
#include <math.h>

#define K 3   // number of outputs (setosa, versicolor, virginica)

// the textbook formula: e^x_i / sum_j e^x_j.  breaks for big inputs (exp overflows).
static void softmax_naive(const double *x, double *p, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) { p[i] = exp(x[i]); sum += p[i]; }
    for (int i = 0; i < n; i++) p[i] /= sum;
}
// the safe version: subtract the largest input first. same answer, because softmax(x) == softmax(x + c).
static void softmax(const double *x, double *p, int n) {
    double mx = x[0];
    for (int i = 1; i < n; i++) if (x[i] > mx) mx = x[i];
    double sum = 0.0;
    for (int i = 0; i < n; i++) { p[i] = exp(x[i] - mx); sum += p[i]; }   // now every exponent is <= 0, so no overflow
    for (int i = 0; i < n; i++) p[i] /= sum;
}
// argmax "layer": 1 for the biggest input, 0 for the rest
static void argmax_layer(const double *x, double *out, int n) {
    int best = 0;
    for (int i = 1; i < n; i++) if (x[i] > x[best]) best = i;
    for (int i = 0; i < n; i++) out[i] = (i == best);
}

int main(void) {
    const char *name[K] = {"setosa", "versicolor", "virginica"};
    double raw[K] = {1.43, -0.4, 0.23};          // the video's raw outputs for petal=0, sepal=1
    double p[K], a[K];

    // ---- argmax: easy to read, useless for learning ----
    argmax_layer(raw, a, K);
    printf("argmax:  %.0f %.0f %.0f\n", a[0], a[1], a[2]);
    double h = 0.001, raw2[K] = {raw[0], raw[1], raw[2] + h}, a2[K];
    argmax_layer(raw2, a2, K);
    printf("nudge virginica's raw output by %.3f: argmax virginica goes %.0f -> %.0f, slope = %.1f\n", h, a[2], a2[2], (a2[2] - a[2]) / h);

    // ---- softmax ----
    softmax(raw, p, K);
    double sum = 0;
    printf("\nsoftmax:");
    for (int i = 0; i < K; i++) { printf("  %s %.4f", name[i], p[i]); sum += p[i]; }
    printf("   (sum = %.4f)\n", sum);
    double raw3[K] = {raw[0], raw[1], raw[2] + h}, p3[K];
    softmax(raw3, p3, K);
    printf("nudge virginica's raw output by %.3f: softmax virginica %.5f -> %.5f, slope = %.4f\n", h, p[2], p3[2], (p3[2] - p[2]) / h);

    // ---- derivatives: dp_i / dx_j = p_i * (delta_ij - p_j) ----
    printf("\nderivative matrix  d p_i / d raw_j  (row i, column j), formula vs nudge:\n");
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < K; j++) {
            double formula = p[i] * ((i == j) - p[j]);   // p_i(1-p_i) on the diagonal, -p_i p_j off it
            double xn[K] = {raw[0], raw[1], raw[2]}, pn[K];
            xn[j] += 1e-6;
            softmax(xn, pn, K);
            double nudge = (pn[i] - p[i]) / 1e-6;
            printf("  [%d][%d] formula %+.5f  nudge %+.5f\n", i, j, formula, nudge);
        }
    }

    // ---- three properties ----
    double shifted[K] = {raw[0] + 100, raw[1] + 100, raw[2] + 100}, ps[K];
    softmax(shifted, ps, K);
    printf("\nadd 100 to every raw output: %.4f %.4f %.4f (unchanged)\n", ps[0], ps[1], ps[2]);

    // ---- why subtract the max ----
    double big[K] = {1000, 1001, 1002}, pn_[K], ps_[K];
    softmax_naive(big, pn_, K);
    softmax(big, ps_, K);
    printf("inputs 1000 1001 1002:  naive = %.4f %.4f %.4f   safe = %.4f %.4f %.4f\n", pn_[0], pn_[1], pn_[2], ps_[0], ps_[1], ps_[2]);

    // ---- a temperature (my addition): divide raw outputs by T before softmax ----
    for (int t = 0; t < 3; t++) {
        double T = (t == 0) ? 0.5 : (t == 1) ? 1.0 : 4.0, xt[K], pt[K];
        for (int i = 0; i < K; i++) xt[i] = raw[i] / T;
        softmax(xt, pt, K);
        printf("temperature %.1f: %.3f %.3f %.3f\n", T, pt[0], pt[1], pt[2]);
    }
    return 0;
}
