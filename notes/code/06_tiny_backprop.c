// 06_tiny_backprop.c
// backpropagation on the smallest network that still has the idea: 1 input -> 1 hidden -> 1 output.
// we compute every gradient with the backward pass, then CHECK it by nudging each weight.
// build: gcc 06_tiny_backprop.c -o bp -lm      run: ./bp
#include <stdio.h>
#include <math.h>

static double sigmoid(double z) { return 1.0 / (1.0 + exp(-z)); }

// forward pass: returns the cost, and fills in the hidden/output activations
static double forward(double x, double target, const double p[4], double *a1, double *a2) {
    // p[0]=w1, p[1]=b1, p[2]=w2, p[3]=b2
    *a1 = sigmoid(p[0] * x + p[1]);      // hidden neuron
    *a2 = sigmoid(p[2] * (*a1) + p[3]);  // output neuron
    double gap = *a2 - target;
    return gap * gap;                    // cost of this one example
}

int main(void) {
    double x = 1.0, target = 1.0;                  // one training example: input 1.0, wanted output 1.0
    double p[4] = {0.5, 0.0, -1.0, 0.0};           // w1, b1, w2, b2 (a deliberately bad start)
    double a1, a2;
    double cost = forward(x, target, p, &a1, &a2);
    printf("forward: hidden=%.4f output=%.4f cost=%.4f\n", a1, a2, cost);

    // ---- backward pass: start at the cost and walk back, multiplying rates (chain rule) ----
    double dC_da2 = 2.0 * (a2 - target);           // wish for the output: how cost changes with output
    double da2_dz2 = a2 * (1.0 - a2);              // slope of the squish at the output neuron
    double dC_dz2 = dC_da2 * da2_dz2;              // how cost changes with the output's weighted sum
    double grad_w2 = dC_dz2 * a1;                  // weight: scaled by the activation it multiplies
    double grad_b2 = dC_dz2;                       // bias: nothing multiplies it
    double dC_da1 = dC_dz2 * p[2];                 // wish for the hidden neuron: output's wish x weight
    double da1_dz1 = a1 * (1.0 - a1);              // slope of the squish at the hidden neuron
    double dC_dz1 = dC_da1 * da1_dz1;
    double grad_w1 = dC_dz1 * x;                   // same pattern one layer back
    double grad_b1 = dC_dz1;
    double backprop_grad[4] = {grad_w1, grad_b1, grad_w2, grad_b2};

    // ---- check: nudge each parameter a tiny bit and measure how the cost really changes ----
    const char *name[4] = {"w1", "b1", "w2", "b2"};
    printf("dC/da1 (wish for hidden neuron) = %.4f\n", dC_da1);
    printf("param  backprop   nudge-check\n");
    for (int k = 0; k < 4; k++) {
        double q[4] = {p[0], p[1], p[2], p[3]};
        double nudge = 1e-6, c1, c2;
        q[k] += nudge;
        double na1, na2;
        c1 = forward(x, target, q, &na1, &na2);
        printf("%-5s  %+.6f  %+.6f\n", name[k], backprop_grad[k], (c1 - cost) / nudge);
    }

    // ---- one gradient descent step using those gradients, then see the cost drop ----
    double step = 0.5;
    for (int k = 0; k < 4; k++) p[k] -= step * backprop_grad[k];
    double new_cost = forward(x, target, p, &a1, &a2);
    printf("after one step: output=%.4f cost=%.4f (was %.4f)\n", a2, new_cost, cost);
    return 0;
}
