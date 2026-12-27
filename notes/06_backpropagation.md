# 06. backpropagation: how the gradient is computed

**one line:** backpropagation is the chain rule run backwards through the network, passing "here is how i wish you would change" from the output towards the input, so you get the effect of every weight on the cost in one sweep.

part of the [reading list](../reading_list.md), stage 1. video: [3Blue1Brown, backpropagation intuitively](https://www.youtube.com/watch?v=Ilg3gGewQ5U) (12 min, deliberately no formulas). previous: [05, the chain rule](05_chain_rule.md).

---

## the problem first

note 04's learning loop had one hard step: "compute the negative gradient", meaning for each of the 13,002 weights and biases, how much the cost changes if you nudge it.

the brute force way: nudge weight 1, re-run the network on all the training data, see how the cost moved. then weight 2. and so on. that is 13,002 full evaluations **per step**. a real model has billions of weights. impossible.

backpropagation gets all of them for a small constant multiple of one forward pass (one forward sweep plus one backward sweep, the backward one usually costing around 2x a forward pass, not sure, verify). the trick is that the weights share most of their work: they all lie on chains that end in the same cost. compute the shared parts once, from the back.

**analogy.** a company makes a loss. the CEO asks the last team "how much of this is yours?", that team asks the team feeding it "how much of what you sent us caused it?", and so on back through the supply chain. one pass backwards and every team knows its share.

## what we are computing: a sensitivity

each number in the gradient is a **sensitivity**: how strongly the cost reacts to that weight or bias. the video's example: one weight's component is 3.2, another's is 0.1. so the cost is **32 times more sensitive** to the first. give both the same small wiggle and the cost moves 32 times more for the first.

![gradient components as sensitivity](../figures/fig_ml6_sensitivity.svg)

(the 0.032 and 0.001 are my arithmetic: component × wiggle. 3.2 and 0.1 are the video's.)

## the smallest example: do it by hand

before the intuition, here is backprop on the tiniest possible network. one input, one hidden neuron, one output. four knobs: `w1, b1, w2, b2`. one training example: input `x = 1`, wanted output `1`. start deliberately bad: `w1 = 0.5, b1 = 0, w2 = -1, b2 = 0`.

**forward pass** (note 03):
- hidden `a1 = sigmoid(0.5×1 + 0) = 0.6225`
- output `a2 = sigmoid(-1×0.6225 + 0) = 0.3492`
- cost = `(0.3492 - 1)² = 0.4235`

**backward pass.** go from the cost towards the input, one link at a time, multiplying rates (note 05):

| step | what it is | value |
|---|---|---|
| `dC/da2` | how cost changes with the output: `2(a2 - 1)` | -1.3016 |
| `da2/dz2` | slope of the squish at the output: `a2(1 - a2)` | 0.2273 |
| `dC/dz2` | product of the two | -0.2958 |
| `dC/dw2` | times the activation `a1` that `w2` multiplies | -0.1841 |
| `dC/db2` | nothing multiplies a bias, so same as `dC/dz2` | -0.2958 |
| `dC/da1` | pass back: `dC/dz2 × w2` | +0.2958 |
| `da1/dz1` | slope of the squish at the hidden neuron | 0.2350 |
| `dC/dz1` | product | +0.0695 |
| `dC/dw1` | times the input `x = 1` | +0.0695 |
| `dC/db1` | same as `dC/dz1` | +0.0695 |

notice the pattern. every row reuses the row above it. that reuse is the whole speedup.

read the signs. `dC/dw2` is negative: raising `w2` lowers the cost, so descent will raise it. `dC/da1` is positive: raising the hidden neuron's activation raises the cost (because `w2` is negative, a brighter hidden neuron pushes the output the wrong way), so the **wish** for the hidden neuron is to go down.

here it is as C, with a check: nudge each knob a tiny bit and see if the cost really moves as predicted.

```c
// 06_tiny_backprop.c  (full file: notes/code/06_tiny_backprop.c)
#include <stdio.h>
#include <math.h>

static double sigmoid(double z) { return 1.0 / (1.0 + exp(-z)); }

// forward pass. p = {w1, b1, w2, b2}. returns the cost, fills in the activations.
static double forward(double x, double target, const double p[4], double *a1, double *a2) {
    *a1 = sigmoid(p[0] * x + p[1]);       // hidden neuron
    *a2 = sigmoid(p[2] * (*a1) + p[3]);   // output neuron
    double gap = *a2 - target;
    return gap * gap;                     // squared gap = cost of this example
}

int main(void) {
    double x = 1.0, target = 1.0;
    double p[4] = {0.5, 0.0, -1.0, 0.0};  // a deliberately bad start
    double a1, a2;
    double cost = forward(x, target, p, &a1, &a2);

    // ---- backward pass: start at the cost, move towards the input ----
    double dC_da2  = 2.0 * (a2 - target);      // how the cost reacts to the output
    double da2_dz2 = a2 * (1.0 - a2);          // slope of sigmoid (z2 = the output's weighted sum)
    double dC_dz2  = dC_da2 * da2_dz2;         // chain rule: multiply the rates
    double grad_w2 = dC_dz2 * a1;              // a weight's effect is scaled by the activation it multiplies
    double grad_b2 = dC_dz2;                   // a bias is multiplied by nothing, so just dC_dz2
    double dC_da1  = dC_dz2 * p[2];            // PASS THE WISH BACK: output's sensitivity times the weight
    double da1_dz1 = a1 * (1.0 - a1);          // slope of sigmoid at the hidden neuron
    double dC_dz1  = dC_da1 * da1_dz1;
    double grad_w1 = dC_dz1 * x;               // same pattern, one layer back
    double grad_b1 = dC_dz1;
    // ... (the full file then nudges each knob by 0.000001 and prints both numbers side by side)
    return 0;
}
```

i ran the full file. it prints, for each knob, the backprop gradient next to the nudge-check:

```
w1  +0.069514  +0.069514
b1  +0.069514  +0.069514
w2  -0.184123  -0.184123
b2  -0.295799  -0.295799
```

they match to six digits. then one gradient descent step (each knob moved against its gradient, step 0.5) takes the output from 0.3492 to 0.4008 and the cost from 0.4235 to 0.3591. it learned something.

that is backpropagation. everything below is the video's picture of the same thing in a bigger network.

## the intuition: a wish list that travels backwards

the video's one-example story. take an image of a **2**. the network is untrained, so its outputs are random-looking (the video's first few: 0.5, 0.8, 0.2).

**the output wish list.** we cannot set outputs directly, we only control weights and biases. but we can note what we *wish*: the "2" neuron up, all others down, each wish proportional to how far that output is from its target.

![wish list for the output layer](../figures/fig_ml6_output_nudges.svg)

("wish list" is my phrase. the video says it helps "to keep track of which adjustments we wish should take place". the output values in the figure are illustrative.)

**three levers on one neuron.** the "2" neuron's activation is `sigmoid(weighted sum + bias)`. to raise it you can:
1. raise the **bias**,
2. raise the **weights**, most of all the ones on connections from **bright** neurons (a weight's effect is multiplied by the activation it connects to, so a dim neuron gives almost no leverage),
3. change the **previous activations**: wish positive-weight inputs brighter, negative-weight inputs dimmer, in proportion to the size of the weight.

![three ways to raise one neuron](../figures/fig_ml6_three_avenues.svg)

in the figure n4 has activation 0, so its weight needs no nudge. but it has the biggest positive weight, so we would love n4 to be brighter. in the code, lever 2 is `grad_w2 = dC_dz2 * a1`, and lever 3 is `dC_da1 = dC_dz2 * p[2]`. the maths and the picture are the same thing.

(the video calls the "bright neurons get the biggest weight changes" idea a loose analogy to Hebbian theory, "neurons that fire together wire together". it says plainly that it makes no claim about real brains and that the analogy has asterisks.)

**the "back" in backpropagation.** the "2" neuron is only one of ten outputs. every other output has its own wish too. so each neuron in the previous layer collects the wishes of **all** the outputs it feeds, each weighted by the connecting weight, and adds them up.

![wishes added together](../figures/fig_ml6_pass_back.svg)

my numbers: three outputs, "2" wants +0.8, "8" wants -0.3, "5" wants -0.5. neuron A connects with weights +1.0, -0.5, +0.4, so its total wish is `1.0×0.8 + (-0.5)(-0.3) + 0.4×(-0.5) = 0.75` (brighter). neuron B has weights -0.6, +0.9, +0.2 and gets `-0.85` (dimmer). this is a simplification: the squish only rescales each wish (its slope is always positive, so it never flips a sign), which the next video (the calculus one) handles exactly. in the code this is the line `dC_da1 = dC_dz2 * p[2]`.

now we have a wish list for the previous layer, which is the same kind of object we started with. so repeat the same three steps for the layer before, and the one before that, moving **backwards**:

![repeat layer by layer, backwards](../figures/fig_ml6_layers_backwards.svg)

## many examples: average the wishes

all that was for **one** image. if only the "2" were listened to, the network would learn to call everything a 2. so run the backward pass for every training example and **average** the wishes. the video says this average is, loosely speaking, the negative gradient, "or at least something proportional to it". proportional is enough, because for stepping downhill the direction is what matters.

![averaging the wishes of many examples](../figures/fig_ml6_average.svg)

(four weights, three examples, made-up values. real: 13,002 columns, tens of thousands of rows.)

## mini-batches: why training is noisy

averaging over every example, for every step, is too slow. so:

1. shuffle the training data,
2. cut it into **mini-batches** (the video says "let's say 100 examples" each),
3. compute each step from just one mini-batch.

a mini-batch gives only an **approximation** of the true gradient, so each step is a slightly wrong direction, but it is far cheaper. the video's picture: "a drunk man stumbling aimlessly down a hill but taking quick steps", versus a careful person who computes the exact direction before each slow step. the technique is **stochastic gradient descent** (stochastic = involving randomness).

![full gradient steps versus mini-batch steps](../figures/fig_ml6_minibatch.svg)

both walks end near the bottom. the orange path is my simulation (true gradient plus random noise), not a real training run.

## where this sits (my addition)

- the learning loop of note 04 is unchanged. backprop is just the "compute the gradient" step.
- **systems view.** the backward pass needs the activations from the forward pass (see `a1` and `a2` reused in the code). so training must keep all those activations in memory until the backward pass uses them. that is a big reason training costs much more memory than inference.
- backprop only runs in **training**. a deployed model does just the forward pass with frozen weights. nothing here happens at inference time, which is your MTP 2 setting for mixture-of-experts.
- you also need lots of **labelled** training data (the video's closing point). MNIST exists because humans labelled it.

## here is where most people go wrong:

- **thinking backprop is a different learning algorithm from gradient descent.** backprop only *computes* the gradient. gradient descent *uses* it. fix: two separate jobs.
- **thinking the "wishes" change the activations directly.** they do not. activations come from weights and biases. the wishes are only a bookkeeping device used to decide how to nudge the weights.
- **sign mix-ups.** the gradient says how the cost grows. the wish is the opposite. in the example `dC/da1 = +0.2958`, so the hidden neuron should go **down**.
- **using one example.** one example pulls everything towards itself. fix: average over a batch.
- **thinking a mini-batch step is the true gradient.** it is noisy. it still works because many noisy steps average out.

## recap

- a gradient component is a sensitivity: how much the cost reacts to that knob.
- backprop finds all of them in one backward sweep by reusing shared work (chain rule).
- each layer collects weighted wishes from the layer after it, then passes wishes back.
- average over examples (or a mini-batch) for the actual step.
- the 6-decimal match in the tiny C example is the proof that it is just the chain rule.

## test yourself

1. two weights have gradient components 5.0 and 0.25. how much more sensitive is the cost to the first?
   <details><summary>answer</summary>20 times.</details>
2. a hidden neuron feeds two outputs. output 1 wants +0.4 through weight +1.0. output 2 wants -0.6 through weight +0.5. what does the hidden neuron wish (simplified rule)?
   <details><summary>answer</summary>0.4×1.0 + (-0.6)×0.5 = +0.1, a slight wish to be brighter.</details>
3. in the tiny C example why is `grad_b2` equal to `dC_dz2`, but `grad_w2` has an extra factor `a1`?
   <details><summary>answer</summary>the weight multiplies `a1` in the weighted sum, so its effect is scaled by `a1`. the bias is added directly, multiplied by nothing (by 1), so its effect is just `dC_dz2`.</details>

## watch and read

videos first:
- this note's video: [3Blue1Brown, backpropagation intuitively](https://www.youtube.com/watch?v=Ilg3gGewQ5U).
- the formula version, next on your list: [3Blue1Brown, backpropagation calculus](https://www.youtube.com/watch?v=tIeHLnjs5U8).
- code it yourself, also on your list: [Andrej Karpathy, the spelled-out intro to neural networks and backpropagation (micrograd)](https://www.youtube.com/watch?v=VMj-3S1tku0).

articles: [Neural Networks and Deep Learning, chapter 2](http://neuralnetworksanddeeplearning.com/chap2.html) by Michael Nielsen, and Chris Olah's "Calculus on Computational Graphs: Backpropagation" (colah.github.io).

**jump to the moment in the video:** [the plan 0:04](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=4s) · [sensitivity 2:05](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=125s) · [notation warning 2:51](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=171s) · [image of a 2 3:43](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=223s) · [nudges proportional to gap 4:22](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=262s) · [three levers 5:02](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=302s) · [Hebbian 5:59](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=359s) · [previous activations 6:42](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=402s) · [adding desires 7:43](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=463s) · [propagating backwards 8:02](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=482s) · [average the examples 8:53](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=533s) · [mini-batches 9:45](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=585s) · [drunk man 10:17](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=617s) · [summary 10:36](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=636s) · [needs labelled data 12:04](https://www.youtube.com/watch?v=Ilg3gGewQ5U&t=724s)

next on the list: softmax, then (optional) cross-entropy loss.
