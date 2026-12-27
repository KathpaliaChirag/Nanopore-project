// 07_layer_gradients.c
// the formulas from the calculus video, for one layer with MANY neurons, as plain C loops.
// previous layer: 2 neurons (index k).  this (last) layer: 2 neurons (index j).
// we compute dC/dw[j][k], dC/db[j], dC/da_prev[k] with the chain rule, then CHECK each by nudging.
// build: gcc 07_layer_gradients.c -o lg -lm      run: ./lg
#include <stdio.h>
#include <math.h>

#define NK 2   // neurons in the previous layer
#define NJ 2   // neurons in the last layer

static double sigmoid(double z) { return 1.0 / (1.0 + exp(-z)); }

// forward pass of the last layer, returns the cost of this one example
static double forward(const double a_prev[NK], const double w[NJ][NK], const double b[NJ],
                      const double y[NJ], double z[NJ], double a[NJ]) {
    double cost = 0.0;
    for (int j = 0; j < NJ; j++) {
        z[j] = b[j];                                  // z_j = b_j + sum_k w_jk * a_prev_k
        for (int k = 0; k < NK; k++) z[j] += w[j][k] * a_prev[k];
        a[j] = sigmoid(z[j]);                         // a_j = sigmoid(z_j)
        cost += (a[j] - y[j]) * (a[j] - y[j]);        // C = sum_j (a_j - y_j)^2
    }
    return cost;
}

int main(void) {
    double a_prev[NK] = {0.5, 0.8};                   // activations of the previous layer
    double w[NJ][NK] = {{0.4, -0.6}, {0.9, 0.3}};     // w[j][k]: from previous neuron k to this neuron j
    double b[NJ] = {0.1, -0.2};
    double y[NJ] = {1.0, 0.0};                        // what we want the two outputs to be
    double z[NJ], a[NJ];
    double cost = forward(a_prev, w, b, y, z, a);
    printf("z = %.4f %.4f   a = %.4f %.4f   cost = %.4f\n", z[0], z[1], a[0], a[1], cost);

    // ---- chain rule ----
    double delta[NJ];                                 // delta_j = dC/dz_j = (da/dz) * (dC/da)
    for (int j = 0; j < NJ; j++) {
        double dC_da = 2.0 * (a[j] - y[j]);           // derivative of the squared gap
        double da_dz = a[j] * (1.0 - a[j]);           // derivative of sigmoid, written with its output
        delta[j] = da_dz * dC_da;
    }
    double gw[NJ][NK], gb[NJ], ga[NK];
    for (int j = 0; j < NJ; j++) {
        gb[j] = delta[j];                             // dz/db = 1
        for (int k = 0; k < NK; k++) gw[j][k] = delta[j] * a_prev[k];  // dz/dw_jk = a_prev_k
    }
    for (int k = 0; k < NK; k++) {
        ga[k] = 0.0;
        for (int j = 0; j < NJ; j++) ga[k] += delta[j] * w[j][k];      // dz_j/da_prev_k = w_jk, SUM over paths
    }
    printf("delta = %+.4f %+.4f\n", delta[0], delta[1]);

    // ---- check every number by nudging ----
    const double h = 1e-6;
    double zz[NJ], aa[NJ];
    for (int j = 0; j < NJ; j++) for (int k = 0; k < NK; k++) {
        double w2[NJ][NK] = {{w[0][0], w[0][1]}, {w[1][0], w[1][1]}};
        w2[j][k] += h;
        printf("w[%d][%d]  chain %+.5f  nudge %+.5f\n", j, k, gw[j][k], (forward(a_prev, w2, b, y, zz, aa) - cost) / h);
    }
    for (int j = 0; j < NJ; j++) {
        double b2[NJ] = {b[0], b[1]};
        b2[j] += h;
        printf("b[%d]     chain %+.5f  nudge %+.5f\n", j, gb[j], (forward(a_prev, w, b2, y, zz, aa) - cost) / h);
    }
    for (int k = 0; k < NK; k++) {
        double p2[NK] = {a_prev[0], a_prev[1]};
        p2[k] += h;
        printf("a_prev[%d] chain %+.5f  nudge %+.5f\n", k, ga[k], (forward(p2, w, b, y, zz, aa) - cost) / h);
    }
    return 0;
}
