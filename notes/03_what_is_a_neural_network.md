# 03. what a neural network is

**one line:** a neural network is a big function made of layers, where each layer does a matrix multiply, adds a bias, and squishes the result, and all the "knowledge" lives in a pile of numbers called weights and biases.

part of the [reading list](../reading_list.md), stage 1. video: [3Blue1Brown, but what is a neural network?](https://www.youtube.com/watch?v=aircAruvnKk) (18 min). previous: [02, matrix as a transformation](02_matrix_as_a_transformation.md).

---

## the problem first

look at a sloppy handwritten 3, shrunk to 28 by 28 pixels. you read it instantly. now write a program that takes those 784 pixel brightness values and prints "3".

try writing the rules. "a 3 has two bumps on the right"? every person draws bumps differently, and the pixels shift around. you cannot write down what makes a 3, but you can recognise one. this is the same wall as in [note 01](01_what_is_machine_learning.md).

so we want a **function with 784 numbers in and 10 numbers out** (one per digit) that is flexible enough to have the right rules inside it, and whose insides we can adjust using examples. that function is the neural network.

## the building block: a neuron is a number

forget the brain for now. a **neuron** is something that holds **one number between 0 and 1**. in C: a `double`.

the first layer has one neuron per pixel: 0 for black, 1 for white, grey between. 28 × 28 = 784 neurons.

![an image is a grid of numbers](../figures/fig_ml3_pixels.svg)

the number a neuron holds is its **activation**. close to 1 = "lit up".

## layers

neurons sit in columns called **layers**. the example network:

| layer | name | neurons | what it holds |
|---|---|---|---|
| 1 | input | 784 | one per pixel |
| 2 | hidden 1 | 16 | nothing you can name yet |
| 3 | hidden 2 | 16 | nothing you can name yet |
| 4 | output | 10 | one per digit: how strongly the network believes it |

(the 16 is arbitrary. the video says it was a nice number. real networks vary this a lot.)

the one rule: **the activations of one layer determine the activations of the next.** light up the input, a wave flows through, and the brightest output neuron is the answer.

![a neural network](../figures/fig_ml3_network.svg)

## why layers? an honest hope

why would a stack of layers be able to read digits? the video gives a hope, and says it is only a hope:

people recognise a 9 as "a loop on top plus a stick". a loop is made of little edges. so maybe layer 2 finds edges, layer 3 combines edges into loops and sticks, layer 4 combines those into a digit.

![the hope](../figures/fig_ml3_hope.svg)

hold this loosely. [note 04](04_gradient_descent.md) shows that for this network, the trained layers do not actually do that. the hope is why we pick the layered shape, not a promise about what it learns.

## how one neuron gets its number

pick a neuron in layer 2. it is connected to every neuron in layer 1. each connection has a number on it called a **weight**.

the neuron's value is built in three steps:

1. multiply each input activation by its weight, and add them all up. this is the **weighted sum**. (it is a dot product, exactly the row view from note 02.)
2. add one more number, the **bias**.
3. squash the result into 0 to 1 with a function called the **sigmoid**.

> **activation = sigmoid( weighted sum + bias )**

**what the weights mean.** (my plain-words reading, not the video's wording.)
- positive weight: "when this input is bright, push me up".
- negative weight: "when this input is bright, push me down".
- zero: ignore this input.

so the weights choose which pixel pattern the neuron cares about. here is an edge detector, weights shown as a grid:

![a weight pattern that detects an edge](../figures/fig_ml3_edge_weights.svg)

green = positive, red = negative, every other weight is 0. image A has a bright bar exactly on the green cells: 8 bright pixels × positive weights = **+8**. image B is bright everywhere: 8 positive hits and 16 negative hits cancel to **-8**. only "bright bar with a dark border" gives a big sum. that is an edge detector, built purely from weights.

**why the bias.** maybe you want the neuron to fire only when the sum is above 10, not above 0. subtracting 10 first does that. the bias sets how easily the neuron switches on.

**why the squish.** the weighted sum can be any number, -500 or +9000. but every neuron is supposed to hold 0 to 1 so that the next layer sees well-behaved inputs. sigmoid maps very negative to about 0, very positive to about 1, and 0 to exactly 0.5. (the formula is `1 / (1 + e^-x)`, you do not need it to follow along.)

## worked example, with numbers

four inputs `0.9, 0.1, 0.8, 0.2`, weights `2.0, -1.0, 1.5, -2.0`, bias `-2`.

![one neuron](../figures/fig_ml3_one_neuron.svg)

- weighted sum: `0.9×2.0 + 0.1×(-1.0) + 0.8×1.5 + 0.2×(-2.0) = 1.8 - 0.1 + 1.2 - 0.4 = 2.5`
- add bias: `2.5 - 2 = 0.5`
- sigmoid(0.5) = 0.6225. the neuron holds **0.62**.
- if the bias had been -10: sum = -7.5, neuron ≈ **0.0006**, basically off.

same thing in C, for a whole layer at once:

```c
// 03_forward_pass.c  (full file: notes/code/03_forward_pass.c)
#include <stdio.h>
#include <math.h>

// squash any number into (0, 1)
static double sigmoid(double z) { return 1.0 / (1.0 + exp(-z)); }

// one layer: out = sigmoid(W * in + b).
// W is stored row by row: row j holds the weights of output neuron j.
static void layer_forward(int n_in, int n_out, const double *W, const double *b,
                          const double *in, double *out) {
    for (int j = 0; j < n_out; j++) {                 // for each neuron in the next layer
        double weighted_sum = 0.0;
        for (int i = 0; i < n_in; i++)                // multiply each input by its weight...
            weighted_sum += W[j * n_in + i] * in[i];  // ...and add (a dot product)
        out[j] = sigmoid(weighted_sum + b[j]);        // add the bias, then squish
    }
}
```

running it on the example above prints `weighted sum + bias = 0.50, neuron holds 0.6225` and `with bias -10 the neuron holds 0.0006`. i ran it.

**the whole network is that function, called three times in a row.** layer 1 to 2, then 2 to 3, then 3 to 4. that is all inference is.

## counting the knobs

layer 1 to 2: each of 16 neurons connects to all 784 inputs, so 784 × 16 = 12,544 weights, plus 16 biases. same for the other layers:

![counting the parameters](../figures/fig_ml3_parameters.svg)

| step | weights | biases |
|---|---|---|
| 784 → 16 | 12,544 | 16 |
| 16 → 16 | 256 | 16 |
| 16 → 10 | 160 | 10 |
| total | 12,960 | 42 |

12,960 + 42 = **13,002**. the video says "about 13,000". all weights and biases together are the network's **parameters**.

**systems view.** as 32-bit floats that is 13,002 × 4 = 52,008 bytes, about 50.8 KiB. so this toy network is a small array of floats that fits in an L2 cache. "knowledge" = numbers sitting in memory. that picture matters later: a big model is the same thing with billions of floats, and the cost is moving them around.

**learning** means finding good values for all those parameters. how to find them is the next note.

## the compact form

writing neuron by neuron is clumsy. using note 02:

- activations of a layer: a column vector `a`
- weights: a matrix `W`, **one row per neuron in the next layer**
- biases: a vector `b`

> **next activations = sigmoid( W × a + b )**, with sigmoid applied to each number separately.

for layer 1 to 2, `W` is 16 rows by 784 columns.

![matrix form](../figures/fig_ml3_matrix_form.svg)

row 1 of the multiply is neuron 1's weighted sum, row 2 is neuron 2's, and so on. that is why the C code above has two loops and why GPUs love this: it is one big matrix multiply.

## a note on sigmoid vs ReLU

the video's guest explains that most modern networks use **ReLU** instead of sigmoid. ReLU = "take the bigger of 0 and the number": negative becomes 0, positive passes through. it turned out easier to train for deep networks.

![sigmoid and ReLU](../figures/fig_ml3_sigmoid_relu.svg)

the structure is unchanged: weights, bias, squish, layer after layer. only the squish function differs.

## here is where most people go wrong:

- **mixing up activation and weight.** activations are values that flow through for one image. weights are the fixed knobs that belong to the network. fix: activations change per input, weights do not.
- **forgetting the biases when counting.** 12,960 weights is not 13,002. there are 42 biases too.
- **believing hidden layers literally find edges and loops.** that was a hope. the next note shows what actually happens.
- **putting the bias after the squish.** it goes inside: `sigmoid(sum + bias)`.
- **thinking the network is magic.** it is one function with 13,002 numbers in it, built from loops you could write in an afternoon.

## recap

- a neuron holds a number from 0 to 1. layers pass numbers forward.
- one neuron: `sigmoid(weighted sum + bias)`.
- weights choose what pattern it looks for, bias chooses how easily it fires.
- the example network has 13,002 parameters. that is the thing training adjusts.
- a layer is `sigmoid(W a + b)`, a matrix multiply plus a squish.

## test yourself

1. a neuron has two inputs `1.0` and `0.5`, weights `2` and `-4`, bias `+1`. what is the number before the squish, and roughly after sigmoid?
   <details><summary>answer</summary>1.0×2 + 0.5×(-4) + 1 = 2 - 2 + 1 = 1. sigmoid(1) is about 0.73.</details>
2. a tiny network has 4 inputs, one hidden layer of 3 neurons, and 2 outputs. how many weights and biases?
   <details><summary>answer</summary>4×3 + 3 = 15 for the first step, 3×2 + 2 = 8 for the second. total 23.</details>
3. in `W × a + b`, what does one row of `W` describe?
   <details><summary>answer</summary>the weights of one neuron in the next layer. its dot product with `a` is that neuron's weighted sum.</details>

## watch and read

videos first:
- this note's video: [3Blue1Brown, but what is a neural network?](https://www.youtube.com/watch?v=aircAruvnKk).
- StatQuest has a gentler, slower take: "Neural Networks Pt. 1: Inside the Black Box" (search the title on YouTube, i am not sure of the exact link, so verify).

articles: [Neural Networks and Deep Learning, chapter 1](http://neuralnetworksanddeeplearning.com/chap1.html) by Michael Nielsen builds the same digit network with code.

**jump to the moment in the video:** [the task 0:49](https://www.youtube.com/watch?v=aircAruvnKk&t=49s) · [neuron = number 2:52](https://www.youtube.com/watch?v=aircAruvnKk&t=172s) · [layers 3:46](https://www.youtube.com/watch?v=aircAruvnKk&t=226s) · [the hope 5:36](https://www.youtube.com/watch?v=aircAruvnKk&t=336s) · [weights 8:24](https://www.youtube.com/watch?v=aircAruvnKk&t=504s) · [sigmoid and bias 10:28](https://www.youtube.com/watch?v=aircAruvnKk&t=628s) · [13,000 knobs 12:18](https://www.youtube.com/watch?v=aircAruvnKk&t=738s) · [matrix form 13:32](https://www.youtube.com/watch?v=aircAruvnKk&t=812s) · [a network is a function 15:18](https://www.youtube.com/watch?v=aircAruvnKk&t=918s) · [ReLU 17:15](https://www.youtube.com/watch?v=aircAruvnKk&t=1035s)

next: [04, gradient descent](04_gradient_descent.md).
