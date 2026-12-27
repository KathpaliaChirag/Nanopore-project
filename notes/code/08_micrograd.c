// 08_micrograd.c
// a tiny autograd engine in C, following Karpathy's micrograd (scalars only).
// every number is a Node in one big array (the "tape"). a node remembers its op and its two inputs.
// because inputs are always created BEFORE the node that uses them, array order is already a
// topological order, so backward() is just a loop over the array in reverse.
// build: gcc 08_micrograd.c -o mg -lm      run: ./mg
#include <stdio.h>
#include <math.h>

enum Op { LEAF, ADD, MUL, TANH, EXP, POWC };    // POWC = raise to a constant power k

typedef struct {
    double data;      // the value from the forward pass
    double grad;      // dL/d(this node), filled in by backward()
    int op;           // which operation created this node
    int a, b;         // indices of the input nodes (-1 if unused)
    double k;         // the constant exponent for POWC
} Node;

#define MAXN 200000
static Node T[MAXN];  // the tape
static int NN = 0;    // number of nodes in use

static int mk(double data, int op, int a, int b, double k) {
    T[NN] = (Node){data, 0.0, op, a, b, k};      // grad starts at 0: "no effect on the loss yet"
    return NN++;
}
static int leaf(double v)            { return mk(v, LEAF, -1, -1, 0); }
static int add(int a, int b)         { return mk(T[a].data + T[b].data, ADD, a, b, 0); }
static int mul(int a, int b)         { return mk(T[a].data * T[b].data, MUL, a, b, 0); }
static int tanh_(int a)              { return mk(tanh(T[a].data), TANH, a, -1, 0); }
static int exp_(int a)               { return mk(exp(T[a].data), EXP, a, -1, 0); }
static int powc(int a, double k)     { return mk(pow(T[a].data, k), POWC, a, -1, k); }
static int neg(int a)                { return mul(a, leaf(-1.0)); }
static int sub(int a, int b)         { return add(a, neg(b)); }
static int divide(int a, int b)      { return mul(a, powc(b, -1.0)); }

// the local derivative rule of each op, chained with the gradient arriving from above (+= !)
static void backward_one(int i) {
    Node *n = &T[i];
    switch (n->op) {
    case ADD:  T[n->a].grad += 1.0 * n->grad;                         // plus: route the gradient to both
               T[n->b].grad += 1.0 * n->grad; break;
    case MUL:  T[n->a].grad += T[n->b].data * n->grad;                // times: each side gets the OTHER side's value
               T[n->b].grad += T[n->a].data * n->grad; break;
    case TANH: T[n->a].grad += (1.0 - n->data * n->data) * n->grad; break;   // 1 - tanh^2, uses the output
    case EXP:  T[n->a].grad += n->data * n->grad; break;             // d(e^x) = e^x = the output itself
    case POWC: T[n->a].grad += n->k * pow(T[n->a].data, n->k - 1.0) * n->grad; break;  // power rule
    default: break;                                                   // leaf: nothing to pass on
    }
}
static void backward(int root) {
    T[root].grad = 1.0;                                // dL/dL = 1
    for (int i = root; i >= 0; i--) backward_one(i);   // reverse creation order = reverse topological order
}

// ---------------- the neural net on top (neuron, layer, mlp) ----------------
static unsigned long long rng = 12345ULL;
static double urand(void) {                            // uniform in (-1, 1), tiny deterministic generator
    rng = rng * 6364136223846793005ULL + 1442695040888963407ULL;
    return ((double)(rng >> 11) / 9007199254740992.0) * 2.0 - 1.0;
}
#define NIN 3
static const int SIZES[4] = {3, 4, 4, 1};              // 3 inputs -> 4 -> 4 -> 1 output
static int W[3][4][4], B[3][4];                        // node indices of the weights and biases of each neuron
static int NPARAMS = 0;

static void init_mlp(void) {
    for (int l = 0; l < 3; l++)
        for (int j = 0; j < SIZES[l + 1]; j++) {
            for (int k = 0; k < SIZES[l]; k++) W[l][j][k] = leaf(urand());
            B[l][j] = leaf(urand());
        }
    NPARAMS = NN;                                      // parameters live at the bottom of the tape
}
static int mlp_forward(const double x[NIN]) {
    int act[4], nxt[4];
    for (int k = 0; k < NIN; k++) act[k] = leaf(x[k]);
    for (int l = 0; l < 3; l++) {
        for (int j = 0; j < SIZES[l + 1]; j++) {
            int s = B[l][j];                           // start from the bias
            for (int k = 0; k < SIZES[l]; k++) s = add(s, mul(W[l][j][k], act[k]));   // + w*x
            nxt[j] = tanh_(s);                         // squash
        }
        for (int j = 0; j < SIZES[l + 1]; j++) act[j] = nxt[j];
    }
    return act[0];
}

int main(void) {
    // ===== 1. the video's small expression: L = (a*b + c) * f =====
    NN = 0;
    int a = leaf(2.0), b = leaf(-3.0), c = leaf(10.0), f = leaf(-2.0);
    int e = mul(a, b), d = add(e, c), L = mul(d, f);
    backward(L);
    printf("L = %.1f\n", T[L].data);
    printf("grads: a=%.1f b=%.1f c=%.1f e=%.1f d=%.1f f=%.1f\n",
           T[a].grad, T[b].grad, T[c].grad, T[e].grad, T[d].grad, T[f].grad);
    // one step of "nudge every leaf along its gradient" should push L up
    double s = 0.01;
    int a2 = leaf(2.0 + s * T[a].grad), b2 = leaf(-3.0 + s * T[b].grad), c2 = leaf(10.0 + s * T[c].grad), f2 = leaf(-2.0 + s * T[f].grad);
    int L2 = mul(add(mul(a2, b2), c2), f2);
    printf("after nudging leaves by 0.01*grad: L = %.4f (was %.1f)\n", T[L2].data, T[L].data);

    // ===== 2. one neuron: o = tanh(x1*w1 + x2*w2 + bias) =====
    NN = 0;
    int x1 = leaf(2.0), x2 = leaf(0.0), w1 = leaf(-3.0), w2 = leaf(1.0), bias = leaf(6.8813735870195432);
    int n = add(add(mul(x1, w1), mul(x2, w2)), bias);
    int o = tanh_(n);
    backward(o);
    printf("neuron: o=%.4f  grads: x1=%+.1f w1=%+.1f x2=%+.1f w2=%+.1f b=%+.1f\n",
           T[o].data, T[x1].grad, T[w1].grad, T[x2].grad, T[w2].grad, T[bias].grad);

    // same neuron, but tanh written out as (e^2n - 1) / (e^2n + 1): must give identical numbers
    NN = 0;
    x1 = leaf(2.0); x2 = leaf(0.0); w1 = leaf(-3.0); w2 = leaf(1.0); bias = leaf(6.8813735870195432);
    n = add(add(mul(x1, w1), mul(x2, w2)), bias);
    int ee = exp_(mul(leaf(2.0), n));
    o = divide(sub(ee, leaf(1.0)), add(ee, leaf(1.0)));
    backward(o);
    printf("expanded: o=%.4f  grads: x1=%+.1f w1=%+.1f x2=%+.1f w2=%+.1f b=%+.1f\n",
           T[o].data, T[x1].grad, T[w1].grad, T[x2].grad, T[w2].grad, T[bias].grad);

    // ===== 3. the accumulation bug: b = a + a. d b / d a must be 2, not 1 =====
    NN = 0;
    a = leaf(3.0);
    b = add(a, a);
    backward(b);
    printf("b = a + a: a.grad = %.1f (correct is 2; with '=' instead of '+=' you would get 1)\n", T[a].grad);

    // ===== 4. train a 3-4-4-1 net on 4 examples =====
    NN = 0;
    init_mlp();
    printf("parameters: %d\n", NPARAMS);                // 41, as in the video
    const double X[4][NIN] = {{2.0, 3.0, -1.0}, {3.0, -1.0, 0.5}, {0.5, 1.0, 1.0}, {1.0, 1.0, -1.0}};
    const double Y[4] = {1.0, -1.0, -1.0, 1.0};
    double lr = 0.05;
    for (int zero_first = 1; zero_first >= 0; zero_first--) {
        // restart from the same initial weights each time
        NN = 0; rng = 12345ULL; init_mlp();
        printf(zero_first ? "\n--- training WITH zero_grad ---\n" : "\n--- training WITHOUT zero_grad (the bug) ---\n");
        for (int step = 0; step <= 100; step++) {
            NN = NPARAMS;                               // throw away last step's graph, keep the parameters
            int loss = leaf(0.0);
            int pred[4];
            for (int i = 0; i < 4; i++) {
                pred[i] = mlp_forward(X[i]);
                int diff = sub(pred[i], leaf(Y[i]));
                loss = add(loss, mul(diff, diff));      // mean-squared-error style: sum of squared gaps
            }
            if (zero_first) for (int p = 0; p < NPARAMS; p++) T[p].grad = 0.0;   // zero_grad
            backward(loss);
            for (int p = 0; p < NPARAMS; p++) T[p].data += -lr * T[p].grad;      // gradient descent: step AGAINST the gradient
            if (step % 20 == 0 || step == 100)
                printf("step %3d  loss %.6f  preds %+.3f %+.3f %+.3f %+.3f\n", step, T[loss].data,
                       T[pred[0]].data, T[pred[1]].data, T[pred[2]].data, T[pred[3]].data);
        }
    }
    return 0;
}
