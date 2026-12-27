# 08. micrograd: build the engine that does backprop for you

**one line:** autograd is a machine that records every arithmetic operation you do, then replays the recording backwards applying the chain rule one tiny step at a time. micrograd is that machine in about 100 lines.

part of the [reading list](../reading_list.md), stage 1 (optional video). video: [Andrej Karpathy, the spelled-out intro to neural networks and backpropagation: building micrograd](https://www.youtube.com/watch?v=VMj-3S1tku0) (about 2 h 25 min, python). previous: [07, backpropagation calculus](07_backprop_calculus.md).

this note is the short version. it keeps every idea and number from the video, but the code is **C**, because you will follow it faster. i compiled and ran it, and it reproduces the video's expression and neuron numbers (the training numbers differ, since the starting weights are random).

**if you only have about 50 minutes** (my suggestion, not the video's): watch [the example expression 1:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=90s) to 6:30 for what it is, then [the crux: chain rule 38:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2280s) to [one optimisation step 51:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3060s), then [the backward functions 1:09:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4140s) to [accumulate with += 1:25:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5100s), then [dataset and loss 1:51:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6660s) to [learning rate too big 2:06:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7590s) for the training. the rest is typing and python details.

---

## the problem first

notes 04 to 07 gave you the maths: loss, gradient, chain rule, backprop. but every example so far was a tiny network worked out **by hand**. you cannot differentiate a real model on paper. nobody writes out the formula of a net with 41 parameters, let alone a billion.

so how does `loss.backward()` in PyTorch work? you write only the **forward** computation. the library has to work out the backward part itself, for any expression you invent.

**analogy.** a till receipt. every operation you do while computing (multiply, add, squash) prints one line on a tape: what it was and which two numbers it used. to get the gradients you walk the tape from the bottom line back to the top, and each line only has to know one thing: how to undo itself for the chain rule.

## step 0: a derivative is a nudge

before any machinery, the video re-grounds what a derivative is ([derivative as a nudge 10:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=630s)): bump the input by a tiny `h`, see how the output moves, divide.

`slope = (f(x + h) - f(x)) / h`

for `f(x) = 3x² - 4x + 5` at `x = 3` with `h = 0.001`: `f(3) = 20`, and the slope comes out `14.003`. calculus gives `6x - 4 = 14`. at `x = -3` the slope is about `-22`: negative, so a small step right makes `f` go down ([numeric slope of f(x) 11:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=690s)).

no one differentiates the real net symbolically ([derivative as a nudge 10:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=630s)). but this nudge test is always available, so **keep it as your gradient check**: whenever you write a backward rule, compare it with the nudge. (that is exactly what the C program in note 07 did.)

## step 1: a number that remembers how it was made

an expression like `L = (a·b + c)·f` is a **graph**. each operation takes two numbers and makes a new one. micrograd wraps every number in an object that stores its value, a `grad` slot (starts at 0, "no effect on the loss yet"), and a pointer to the inputs and the operation that made it ([the Value object 19:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1140s), [children and ops 22:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1350s)).

![the forward graph](../figures/fig_ml8_expr_forward.svg)

in C that wrapper is a struct. all nodes live in one array, the tape:

```c
// simplified from notes/code/08_micrograd.c (the file builds nodes through a shared mk() helper)
typedef struct {
    double data;      // the value from the forward pass
    double grad;      // dL/d(this node), filled in by backward()
    int op;           // which operation created this node (LEAF, ADD, MUL, TANH, ...)
    int a, b;         // indices of the input nodes (-1 if unused)
    double k;         // constant exponent, used only by the power op
} Node;
static Node T[MAXN];  // the tape
static int NN = 0;    // number of nodes in use

static int mul(int a, int b) {   // returns the index of a NEW node holding a*b
    T[NN] = (Node){T[a].data * T[b].data, 0.0, MUL, a, b, 0};   // grad starts at 0
    return NN++;
}
```

the forward pass of the video's expression: `a = 2, b = -3, c = 10, f = -2` gives `e = a·b = -6`, `d = e + c = 4`, `L = d·f = -8`.

## step 2: the local rules (the heart of the video)

now the key move ([the crux: chain rule 38:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2280s)). each node is a tiny operation inside a huge graph. it knows nothing about the rest. all it knows is its **local derivative**: how its output changes when one of its own inputs changes. the chain rule (note 05) then says: gradient so far, times local derivative.

the video's intuition for why multiplying is right ([car and bicycle 43:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2580s)): a car is twice as fast as a bicycle, the bicycle is four times as fast as walking, so the car is 2 × 4 = 8 times as fast as walking.

![local rules](../figures/fig_ml8_local_rules.svg)

- **plus** ([plus routes the gradient 45:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2730s)): the local derivative is 1 for both inputs, so whatever gradient arrives is copied to both. a plus node is a junction.
- **times** ([times swaps 47:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2850s)): the local derivative with respect to `a` is `b`, and with respect to `b` is `a`. each input gets the **other** input's value times the gradient arriving.
- **tanh**: `1 - o²`, where `o` is the tanh output (the video shows this form at [tanh derivative 1:03:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3780s)). it uses the output, so there is nothing extra to compute. when `o` is near ±1 this is near 0.

why do they only need the local rule? because the chain rule composes them for free. you never need the derivative of the whole expression.

## step 3: walk it backwards by hand

start at the end: nudge `L` by `h`, `L` moves by `h`, so `L.grad = 1`. then go node by node ([backprop by hand starts 29:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1770s)):

![the backward pass](../figures/fig_ml8_expr_backward.svg)

| node | rule used | grad |
|---|---|---|
| `L` | base case | 1 |
| `f` | times: other input is `d = 4`, `× 1` | 4 |
| `d` | times: other input is `f = -2`, `× 1` | -2 |
| `c` and `e` | plus: copy `d.grad` | -2 each |
| `a` | times: other input `b = -3`, `× (-2)` | 6 |
| `b` | times: other input `a = 2`, `× (-2)` | -4 |

the C program prints exactly these. read `a.grad = 6` as: nudge `a` up by a hair and `L` goes up 6 times as much. you can check by hand: `L = (a·b + c)·f`, so `dL/da = b·f = (-3)(-2) = 6`.

the video then takes one step along the gradient ([one optimisation step 51:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3060s)): move each leaf a little in its gradient's direction and `L` rises. with step 0.01 my C gives `L = -7.2865` (was `-8`). the video's number is roughly -7. (these leaves `a, b, c, f` are the stand-ins for weights, so this is one optimisation step in miniature.)

## step 4: one neuron is just a bigger graph

a neuron from note 03: `o = tanh(x1·w1 + x2·w2 + b)` ([the neuron 53:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3180s), [tanh 54:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3270s)). the video picks `b = 6.8813735870195432` so the numbers come out clean:

![one neuron](../figures/fig_ml8_neuron.svg)

`n = 0.8814`, `o = 0.7071`, tanh slope `1 - 0.7071² = 0.5`, and plus nodes copy that 0.5 down. then times nodes swap: `x1.grad = w1 × 0.5 = -1.5`, `w1.grad = x1 × 0.5 = 1.0`. and `w2.grad = x2 × 0.5 = 0`, because `x2 = 0`: wiggling `w2` multiplies by zero, so the output ignores it.

read it like a mechanic: `w1.grad = +1.0` means raising `w1` raises `o`; `x1.grad = -1.5` means a bigger `x1` lowers `o`. only the weights and bias are knobs we can turn. the inputs `x` are data, so their gradients are computed but not used.

## step 5: make the machine do it

doing that by hand is "ridiculous" ([the backward functions 1:09:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4140s)). automate it: every node gets its own little backward step. in Python the video stores a closure per node. in C a `switch` on the op does the same job:

```c
// (trimmed: the file also has the EXP and POWC cases)
static void backward_one(int i) {
    Node *n = &T[i];
    switch (n->op) {
    case ADD:  T[n->a].grad += 1.0 * n->grad;                  // plus: route to both
               T[n->b].grad += 1.0 * n->grad; break;
    case MUL:  T[n->a].grad += T[n->b].data * n->grad;         // times: other side's value
               T[n->b].grad += T[n->a].data * n->grad; break;
    case TANH: T[n->a].grad += (1.0 - n->data * n->data) * n->grad; break;   // 1 - o^2
    /* EXP: the output itself; POWC: k * x^(k-1) */
    default: break;                                            // leaf: nothing to pass on
    }
}
```

now the **order** problem ([topological order 1:17:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4650s)). a node may only run its backward step after **all** the nodes that use it have already deposited their gradient into it. python micrograd does a depth-first "topological sort" to find such an order.

![the tape](../figures/fig_ml8_tape.svg)

in C you get it for free (my observation, not the video's): you always create a node **after** its inputs, so array order is already topologically sorted. backward is then literally:

```c
static void backward(int root) {
    T[root].grad = 1.0;                                // dL/dL = 1
    for (int i = root; i >= 0; i--) backward_one(i);   // reverse creation order
}
```

that is the whole engine. everything else is more operations (exp, power, negate, subtract, divide), each with a one-line local rule. the video adds those at [accumulate with += 1:25:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5100s) onward.

**systems note.** one array of 40-byte structs (this `Node` is 40 bytes on my machine), walked in order forwards and then backwards: a cache-friendly access pattern, as far as i can reason (not measured), while python's scattered heap objects are not. also notice what the tape is: **every intermediate value kept alive until backward has run**. that is the "backprop needs stored forward activations" point from note 06, now visible as an array. for the 41-parameter net below, one training step builds a tape of about 370 nodes (about 14.8 KB).

## step 6: the bug the video warns about

the video demonstrates a subtle bug ([the a + a bug 1:22:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4950s)). take `b = a + a`. `a` feeds `b` through **two** paths, each depositing a gradient of 1. if your backward step does `a.grad = 1` (overwrite), the second deposit erases the first. the answer should be 2.

![accumulate](../figures/fig_ml8_accumulate.svg)

the fix ([accumulate with += 1:25:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5100s)) is `+=` everywhere, which is why every line of `backward_one` above uses it. this is note 07's "sum over paths", now as a single character. and it is why grads must start at **0**.

## step 7: any chunk can be one node

the video builds tanh from smaller pieces: `o = (e^(2n) - 1) / (e^(2n) + 1)`, which needs exp, subtraction and division. division becomes `a × b^(-1)`, subtraction becomes `a + (-1 × b)` ([tanh from smaller ops 1:27:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5220s)). my C does the same and prints **identical** gradients (`x1 -1.5, w1 +1.0, x2 +0.5, w2 +0.0, b +0.5`).

the lesson the video draws: it does not matter how big an operation is. one big `tanh` node or ten small ones: all that matters is that each node knows its **local** derivative. that is how PyTorch adds a custom operation: you supply the forward and the local backward, nothing else ([custom functions in PyTorch 2:23:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8610s)).

## step 8: neuron, layer, MLP, loss

with the engine done, the network is a few loops ([neuron class 1:44:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6240s), [layer and MLP 1:48:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6480s)):
- a **neuron**: `tanh(b + sum of w·x)`.
- a **layer**: several neurons, all fed by the same inputs.
- an **MLP** (multi-layer perceptron): layers in sequence. the video's is 3 inputs, then 4, 4 and 1 neurons.

parameters: `3×4 + 4` (first layer) `+ 4×4 + 4` `+ 4×1 + 1 = 16 + 20 + 5 =` **41**, exactly the number the video reports ([41 parameters 2:00:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7230s)). same counting as the 13,002 in note 03.

data: 4 examples, wanted outputs `1, -1, -1, 1` ([dataset and loss 1:51:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6660s)). the loss is the sum of squared gaps between prediction and target ([the loss code 1:52:48](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6768s)), same as note 04's cost. my start (random, seed fixed): loss `8.75`. the video's start was about 7 with its own random weights.

## step 9: the training loop

```c
// (condensed training loop)
for (int step = 0; step <= 100; step++) {
    NN = NPARAMS;                                // throw away last step's tape, keep the parameters
    /* forward pass over the 4 examples, building the loss node */
    for (int p = 0; p < NPARAMS; p++) T[p].grad = 0.0;   // zero_grad: reset BEFORE backward
    backward(loss);                                      // fills in every grad
    for (int p = 0; p < NPARAMS; p++) T[p].data += -lr * T[p].grad;   // step AGAINST the gradient
}
```

![training loop and zero_grad](../figures/fig_ml8_training.svg)

what the video stresses:
- **the sign** ([gradient descent step and its sign 2:02:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7350s)): the gradient points towards higher loss, so you subtract. a negative gradient means "increase this weight to lower the loss".
- **the step size** ([learning rate too big 2:06:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7590s)): too small is slow, too big overshoots and the loss can jump up or even blow up. in the video a big step briefly overshot and then recovered. for the details of picking it: "a pretty subtle art".
- my run, `lr = 0.05`, with zero_grad: loss `8.75 → 0.049` at step 20 and `0.0067` at step 100. predictions `+0.981, -0.956, -0.954, +0.953` against targets `+1, -1, -1, +1`.

## here is where most people go wrong:

- **forgetting zero_grad.** the video makes this mistake live, on camera ([the zero_grad bug 2:10:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7800s)). because every backward step does `+=`, last step's gradients are still there. they keep adding up. in the video the net still "worked" because the problem is tiny. my C does the same: with the bug, the loss hits `0.000000` by step 16, which looks **better** than the correct run. but the largest weight at step 30 is about `10.8` against `1.4`, and the predictions are glued to exactly the targets because tanh saturates. my reading: the accumulated gradients act like a huge, uncontrolled step size. (the loss even spikes at steps 14 and 15, to 0.0096 then 0.0396, before it drops to 0.) on a real problem it would break, and the "great" curve is the clue.
- **overwriting instead of adding** in a backward rule (step 6).
- **the wrong sign in the update.** plus instead of minus climbs the loss.
- **reading `grad` as the answer.** `a.grad` is `dL/da` for the loss at the root of **this** backward call. start from a different root and every grad changes.
- **trusting a new backward rule without checking it.** always compare with the nudge test from step 0.

## the real thing

the video ends by comparing with the actual micrograd repo ([real micrograd repo 2:17:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8220s)), and with PyTorch ([same thing in PyTorch 1:39:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5970s)): the same expression in `torch` gives the same forward and the same gradients, because torch tensors are just arrays of these scalars. the video says the scalar engine exists only so you can see the idea; making it tensors changes efficiency (so the hardware can work on many numbers in parallel), not the maths ([what micrograd is 0:04](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4s), around 5:30 to 6:30). the video also finds PyTorch's tanh backward deep in its source: `a × (1 - b²)` with `b` the output, the same rule as ours ([tanh inside PyTorch 2:21:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8460s)).

how the names map:

| micrograd / this note | PyTorch | note 06 / 07 |
|---|---|---|
| node's `grad` | `x.grad` | `dC/d(that value)` |
| `backward(loss)` | `loss.backward()` | the backward pass |
| zero the grads | `optimizer.zero_grad()` | (new: housekeeping) |
| `data += -lr * grad` | `optimizer.step()` | gradient descent, note 04 |

## recap

- a derivative is a nudge ratio. you can always measure one numerically, which makes the perfect gradient check.
- autograd records the forward computation as a graph (a tape). each node knows only its **local** derivative.
- backward goes from the loss to the inputs, in reverse creation order, doing `grad_input += local_derivative * grad_output`. plus routes, times swaps.
- accumulate with `+=`, start at 0, and **zero the grads before each backward**.
- a neural net is a big expression made of neurons. training is: forward, zero, backward, step against the gradient, repeat.

## test yourself

1. `e = a × b` with `a = 2`, `b = -3`, and `e.grad = -2` arriving from above. what are `a.grad` and `b.grad`?
   <details><summary>answer</summary>`a.grad = b × e.grad = (-3)(-2) = 6`. `b.grad = a × e.grad = 2 × (-2) = -4`.</details>
2. `b = a + a` with `a = 3`. what should `a.grad` be, and what do you get if the backward step uses `=` instead of `+=`?
   <details><summary>answer</summary>2 (since `b = 2a`). with `=` you get 1, because the second deposit overwrites the first.</details>
3. why can the C engine run backward as a plain loop from the last node down to 0, with no sort?
   <details><summary>answer</summary>a node is always created after its inputs, so inputs have smaller indices. going down from the last index visits every node before any of its inputs, so each node's gradient is complete by the time it passes it on.</details>

## watch and read

videos first:
- this note's video: [Karpathy, building micrograd](https://www.youtube.com/watch?v=VMj-3S1tku0). it is long. use the 50-minute path at the top if short on time.
- the intuition and the formulas, if the chain rule still wobbles: [06, backpropagation](https://www.youtube.com/watch?v=Ilg3gGewQ5U) and [07, backpropagation calculus](https://www.youtube.com/watch?v=tIeHLnjs5U8).

articles: the micrograd repo itself (github.com/karpathy/micrograd, two small files, `engine.py` and `nn.py`), and the "Autograd mechanics" page in the PyTorch docs for how the real library does it.

**jump to the moment in the video:** [what micrograd is 0:04](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4s) · [the example expression 1:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=90s) · [derivative as a nudge 10:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=630s) · [numeric slope of f(x) 11:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=690s) · [the Value object 19:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1140s) · [children and ops 22:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1350s) · [drawing the graph 25:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1500s) · [backprop by hand starts 29:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=1770s) · [dL/dd and dL/df 34:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2070s) · [the crux: chain rule 38:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2280s) · [car and bicycle 43:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2580s) · [plus routes the gradient 45:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2730s) · [times swaps 47:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=2850s) · [one optimisation step 51:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3060s) · [the neuron 53:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3180s) · [tanh 54:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3270s) · [tanh derivative 1:03:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=3780s) · [the backward functions 1:09:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4140s) · [topological order 1:17:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4650s) · [the a + a bug 1:22:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=4950s) · [accumulate with += 1:25:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5100s) · [tanh from smaller ops 1:27:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5220s) · [same thing in PyTorch 1:39:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=5970s) · [neuron class 1:44:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6240s) · [layer and MLP 1:48:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6480s) · [dataset and loss 1:51:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6660s) · [loss.backward on the net 1:55:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=6900s) · [41 parameters 2:00:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7230s) · [gradient descent step and its sign 2:02:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7350s) · [learning rate too big 2:06:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7590s) · [training loop 2:08:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7710s) · [the zero_grad bug 2:10:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=7800s) · [summary 2:14:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8040s) · [real micrograd repo 2:17:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8220s) · [tanh inside PyTorch 2:21:00](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8460s) · [custom functions in PyTorch 2:23:30](https://www.youtube.com/watch?v=VMj-3S1tku0&t=8610s)

next on the list: (optional) overfitting, bias and variance, then softmax and cross-entropy.
