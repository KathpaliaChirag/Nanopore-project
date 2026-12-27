// 09_bias_variance.c
// the mouse example from the video, as an experiment you can run.
// true relationship: height = 1 - exp(-3 * weight)   (my choice: it rises, then flattens out)
// we draw many different training sets, fit polynomials of degree 1..9 to each, and measure
//   bias^2   = how far the AVERAGE prediction is from the truth
//   variance = how much predictions jump around from one training set to the next
// build: gcc 09_bias_variance.c -o bv -lm      run: ./bv          (./bv dump  prints plot data)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 10          // points per training set (and per test set)
#define MAXD 9        // highest polynomial degree (degree 9 can pass through all 10 points)
#define NSETS 2000    // number of different training sets
#define NG 101        // grid of x values where we measure bias and variance
#define SIGMA 0.1     // noise on each measured height

static unsigned long long rng = 2024ULL;
static double urand(void) {                              // uniform in [0,1)
    rng = rng * 6364136223846793005ULL + 1442695040888963407ULL;
    return (double)(rng >> 11) / 9007199254740992.0;
}
static double nrand(void) {                              // normal(0,1) by Box-Muller
    double u = urand() + 1e-12, v = urand();
    return sqrt(-2.0 * log(u)) * cos(6.283185307179586 * v);
}
static double truth(double x) { return 1.0 - exp(-3.0 * x); }

// least-squares fit of a degree-d polynomial in t = 2x - 1 (keeps numbers well behaved).
// modified Gram-Schmidt QR: columns are t^0 .. t^d.
static void polyfit(const double *x, const double *y, int n, int d, double *coef) {
    double A[N][MAXD + 1], R[MAXD + 1][MAXD + 1];
    memset(R, 0, sizeof R);
    for (int i = 0; i < n; i++) for (int j = 0; j <= d; j++) A[i][j] = pow(2.0 * x[i] - 1.0, j);
    for (int j = 0; j <= d; j++) {
        double nrm = 0; for (int i = 0; i < n; i++) nrm += A[i][j] * A[i][j];
        R[j][j] = sqrt(nrm);
        for (int i = 0; i < n; i++) A[i][j] /= R[j][j];                       // column j is now unit length
        for (int k = j + 1; k <= d; k++) {
            double dot = 0; for (int i = 0; i < n; i++) dot += A[i][j] * A[i][k];
            R[j][k] = dot;
            for (int i = 0; i < n; i++) A[i][k] -= dot * A[i][j];             // remove the part along column j
        }
    }
    double qty[MAXD + 1];
    for (int j = 0; j <= d; j++) { qty[j] = 0; for (int i = 0; i < n; i++) qty[j] += A[i][j] * y[i]; }
    for (int j = d; j >= 0; j--) {                                            // back substitution R c = Q^T y
        double s = qty[j]; for (int k = j + 1; k <= d; k++) s -= R[j][k] * coef[k];
        coef[j] = s / R[j][j];
    }
}
static double polyval(const double *coef, int d, double x) {
    double t = 2.0 * x - 1.0, s = 0, p = 1;
    for (int j = 0; j <= d; j++) { s += coef[j] * p; p *= t; }
    return s;
}

static int cmp(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }

static double sum_sq(const double *coef, int d, const double *x, const double *y, int n) {
    double s = 0; for (int i = 0; i < n; i++) { double e = polyval(coef, d, x[i]) - y[i]; s += e * e; } return s;
}

int main(int argc, char **argv) {
    static double pred[MAXD + 1][NSETS][NG];             // predictions of each model on the grid, per training set
    static double trainsse[MAXD + 1][NSETS], testsse[MAXD + 1][NSETS];
    double g[NG];
    for (int k = 0; k < NG; k++) g[k] = k / (double)(NG - 1);

    for (int s = 0; s < NSETS; s++) {
        double xt[N], yt[N], xe[N], ye[N];
        for (int i = 0; i < N; i++) { xt[i] = (i + urand()) / N; yt[i] = truth(xt[i]) + SIGMA * nrand(); }   // training set: one mouse from each tenth of the weight range
        for (int i = 0; i < N; i++) { xe[i] = urand(); ye[i] = truth(xe[i]) + SIGMA * nrand(); }   // testing set
        for (int d = 1; d <= MAXD; d++) {
            double c[MAXD + 1] = {0};
            polyfit(xt, yt, N, d, c);
            trainsse[d][s] = sum_sq(c, d, xt, yt, N);
            testsse[d][s] = sum_sq(c, d, xe, ye, N);
            for (int k = 0; k < NG; k++) pred[d][s][k] = polyval(c, d, g[k]);
        }
        if (argc > 1 && s < 30) {                         // dump the first 30 fits of degree 1, 2 and 9 for the plots
            printf("SET %d\nXT", s); for (int i = 0; i < N; i++) printf(" %.4f", xt[i]);
            printf("\nYT"); for (int i = 0; i < N; i++) printf(" %.4f", yt[i]);
            printf("\nXE"); for (int i = 0; i < N; i++) printf(" %.4f", xe[i]);
            printf("\nYE"); for (int i = 0; i < N; i++) printf(" %.4f", ye[i]);
            printf("\nTR1 %.5f\nTE1 %.5f\nTR9 %.5f\nTE9 %.5f\n", trainsse[1][s], testsse[1][s], trainsse[9][s], testsse[9][s]);
            int ds[3] = {1, 2, 9};
            for (int q = 0; q < 3; q++) { printf("P%d", ds[q]); for (int k = 0; k < NG; k += 2) printf(" %.4f", pred[ds[q]][s][k]); printf("\n"); }
        }
    }

    printf("%-7s %-10s %-10s %-10s %-10s %-9s %-9s\n", "degree", "train SSE", "test mean", "test median", "test std", "bias^2", "variance");
    for (int d = 1; d <= MAXD; d++) {
        double mtr = 0, mte = 0, ste = 0, b2 = 0, var = 0;
        for (int s = 0; s < NSETS; s++) { mtr += trainsse[d][s]; mte += testsse[d][s]; }
        mtr /= NSETS; mte /= NSETS;
        for (int s = 0; s < NSETS; s++) ste += (testsse[d][s] - mte) * (testsse[d][s] - mte);
        ste = sqrt(ste / NSETS);                                  // std-dev of test SSE across training sets
        static double tmp[NSETS];
        memcpy(tmp, testsse[d], sizeof tmp); qsort(tmp, NSETS, sizeof(double), cmp);
        double med = tmp[NSETS / 2];                              // median: the 'typical' test SSE, ignores rare disasters
        for (int k = 0; k < NG; k++) {
            double m = 0, v = 0;
            for (int s = 0; s < NSETS; s++) m += pred[d][s][k];
            m /= NSETS;                                           // average prediction at this x
            for (int s = 0; s < NSETS; s++) v += (pred[d][s][k] - m) * (pred[d][s][k] - m);
            var += v / NSETS;                                     // variance of predictions at this x
            b2 += (m - truth(g[k])) * (m - truth(g[k]));         // squared bias at this x
        }
        b2 /= NG; var /= NG;
        b2 -= var / NSETS;                                        // the mean of NSETS noisy fits is itself noisy: remove that bit
        printf("%-7d %-10.4f %-10.4f %-10.4f %-10.4f %-9.5f %-9.5f\n", d, mtr, mte, med, ste, b2, var);
    }
    printf("noise floor: sigma^2 = %.4f per point, so about %.3f for a test SSE over %d points\n", SIGMA * SIGMA, SIGMA * SIGMA * N, N);
    return 0;
}
