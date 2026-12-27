// 03_forward_pass.c
// one neuron, then a whole layer, then counting the parameters of the 784-16-16-10 network.
// build: gcc 03_forward_pass.c -o fwd -lm      run: ./fwd
#include <stdio.h>
#include <math.h>

// squish any number into the range (0, 1)
static double sigmoid(double z) { return 1.0 / (1.0 + exp(-z)); }

// one layer: out = sigmoid(W * in + b). W is stored row by row, one row per output neuron.
static void layer_forward(int n_in, int n_out, const double *W, const double *b,
                          const double *in, double *out) {
    for (int j = 0; j < n_out; j++) {              // for each neuron in the next layer
        double weighted_sum = 0.0;
        for (int i = 0; i < n_in; i++)             // multiply every input by its weight...
            weighted_sum += W[j * n_in + i] * in[i];   // ...and add up (this is a dot product)
        out[j] = sigmoid(weighted_sum + b[j]);     // add the bias, then squish
    }
}

int main(void) {
    // the worked neuron from note 03: 4 inputs, 1 neuron, bias -2
    double inputs[4]  = {0.9, 0.1, 0.8, 0.2};
    double weights[4] = {2.0, -1.0, 1.5, -2.0};   // 1 row of 4 weights
    double bias[1]    = {-2.0};
    double neuron_out[1];
    layer_forward(4, 1, weights, bias, inputs, neuron_out);
    printf("weighted sum + bias = %.2f, neuron holds %.4f\n",
           0.9*2.0 + 0.1*-1.0 + 0.8*1.5 + 0.2*-2.0 + bias[0], neuron_out[0]);
    double bias_m10[1] = {-10.0}, out2[1];
    layer_forward(4, 1, weights, bias_m10, inputs, out2);
    printf("with bias -10 the neuron holds %.4f\n", out2[0]);

    // count parameters of 784-16-16-10: each layer has n_in*n_out weights and n_out biases
    int sizes[4] = {784, 16, 16, 10};
    long total = 0;
    for (int layer = 0; layer < 3; layer++) {
        long weights_here = (long)sizes[layer] * sizes[layer + 1];
        long biases_here  = sizes[layer + 1];
        printf("layer %d -> %d: %ld weights + %ld biases\n", layer + 1, layer + 2, weights_here, biases_here);
        total += weights_here + biases_here;
    }
    printf("total parameters: %ld\n", total);
    printf("as 32-bit floats that is %ld bytes = %.1f KiB\n", total * 4, total * 4 / 1024.0);
    return 0;
}
