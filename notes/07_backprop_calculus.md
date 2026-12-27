# 07. backpropagation calculus: the same thing, as formulas

**one line:** backprop is the chain rule written with indices. every gradient is a product of three small, cheap derivatives, and a neuron that feeds several outputs collects the sum of what each of them wants.

part of the [reading list](../reading_list.md), stage 1 (optional video). video: [3Blue1Brown, backpropagation calculus](https://www.youtube.com/watch?v=tIeHLnjs5U8) (about 10 min). previous: [06, backpropagation](06_backpropagation.md). it assumes note 06 and the chain rule from [note 05](05_chain_rule.md).

---

## the problem first

note 06 showed the idea in words and with one tiny example. fine for understanding. but to **write the code** for a network of any size you need the idea as formulas with indices: which number multiplies which, and where do you add. that is all this video does. nothing new happens, it is the table from note 06 with symbols on it.

**analogy.** note 06 was the recipe cooked once in your kitchen. this note is the recipe card, with quantities, that works for any number of guests.

## the setup: one neuron per layer

the video starts with the simplest network: a chain, one neuron in each layer. look at only the last link: neuron `L` and the one before it, `L-1`.

![the chain of ratios](../figures/fig_ml7_chain.svg)

the names ([naming z 2:02](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=122s)):
- `a(L)` is the activation of the last neuron. **the `(L)` is a label for the layer, not an exponent.** it just says which layer. (the video does this so subscripts stay free for later.)
- `y` is the value we want that neuron to have for this training example.
- `z(L) = w(L) × a(L-1) + b(L)` is the weighted sum (note 03: weight times previous activation, plus bias). the video names it so the chain has a clean middle step.
- `a(L) = sigmoid(z(L))`, and the cost of this one example is `C0 = (a(L) - y)²`.

so the dependency chain is: `w` and `b` and `a(L-1)` decide `z`, `z` decides `a`, `a` (with `y`) decides the cost.

## the chain rule on that chain

what we want: `∂C0/∂w`, "how much does the cost move per tiny nudge of `w`". the `∂` is just `d` for "partial", because the cost depends on many weights and we nudge one at a time.

a nudge to `w` nudges `z`, which nudges `a`, which nudges `C`. so ([the nudge chain 3:11](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=191s)), exactly as in note 05, multiply the three ratios:

`∂C0/∂w = ∂z/∂w × ∂a/∂z × ∂C0/∂a`

this is the **why** of the whole video: each factor is a one-step relation that is trivial to differentiate, and the product gives the long-range effect. without the chain rule you would need the derivative of a huge nested expression in one go.

## the three factors

([the three derivatives 4:07](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=247s))

| factor | value | meaning |
|---|---|---|
| `∂C0/∂a` | `2 (a(L) - y)` | proportional to the gap. far from the target: the cost reacts a lot |
| `∂a/∂z` | `sigmoid'(z)` | the slope of the squish at this point. for sigmoid this is `a (1 - a)` |
| `∂z/∂w` | `a(L-1)` | the previous activation, because `w` is multiplied by it |

the last row is the "neurons that fire together wire together" idea from note 06: a bright previous neuron makes the weight matter more, a dead one (`a = 0`) makes it matter not at all.

plug in note 06's example for the weight `w2`:

![the three factors with numbers](../figures/fig_ml7_factors.svg)

`-1.3016 × 0.2273 × 0.6225 = -0.1841`. the same number as the backward-pass table in note 06. that table **was** this formula, one factor per row.

## bias, and the previous activation

`z = w·a_prev + b` has three inputs, so the same chain gives three results with only the last factor swapped:

![z has three inputs](../figures/fig_ml7_three_inputs.svg)

- **weight:** `∂z/∂w = a(L-1)`
- **bias:** `∂z/∂b = 1` ([bias 5:46](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=346s)). nothing multiplies a bias, so a nudge passes straight through. so `∂C/∂b = ∂a/∂z × ∂C/∂a`, the weight formula without the `a_prev` factor.
- **previous activation:** `∂z/∂a(L-1) = w(L)` ([previous activation 6:06](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=366s)). we cannot set that activation directly, but its derivative is what we pass **backwards**: the same chain repeats one layer earlier, with `a(L-1)` playing the role that `a(L)` played here.

and everything above is for **one training example** ([average over examples 5:16](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=316s)). the real cost is the average over all examples, so the real derivative is the average of this expression over all examples (note 06, "average the wishes").

## many neurons per layer: just more indices

([many neurons 6:43](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=403s)) the video's reassurance, which is true: nothing changes except you must say which neuron you mean. use `k` for neurons in layer `L-1` and `j` for neurons in layer `L`.

![j and k indices, and the matrix](../figures/fig_ml7_indices.svg)

- `a_j(L)` is activation number `j` of the last layer. `y_j` is the wanted value.
- the cost adds up all the squared gaps: `C0 = sum over j of (a_j(L) - y_j)²`.
- `w_jk(L)` is the weight on the edge **from** neuron `k` **to** neuron `j`. "to" comes first. that feels backwards, but it is the row/column order of the weight matrix from note 03, and of matrix times vector from note 02: row `j` = output, column `k` = input ([indices 7:07](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=427s), the "feels backwards" remark at [7:46](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=466s)).
- `z_j = sum over k of w_jk × a_k(L-1) + b_j`, and `a_j = sigmoid(z_j)`.

the formula for one weight keeps the same shape:

`∂C0/∂w_jk = ∂z_j/∂w_jk × ∂a_j/∂z_j × ∂C0/∂a_j = a_k(L-1) × sigmoid'(z_j) × 2 (a_j - y_j)`

why no sum here? the weight `w_jk` feeds exactly **one** neuron (`j`), so there is exactly one path from it to the cost.

## the one thing that does change: sum over paths

the activation `a_k(L-1)` is different. it feeds **every** neuron `j` of the next layer, so it reaches the cost through several paths ([sum over paths 8:29](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=509s)). each path contributes, and you **add** them:

![sum over paths](../figures/fig_ml7_two_paths.svg)

`∂C0/∂a_k(L-1) = sum over j of ( w_jk × sigmoid'(z_j) × 2 (a_j - y_j) )`

why add? a small nudge to `a_k` changes output 0 a bit and output 1 a bit, and the cost is the sum of both outputs' gaps, so the two effects on the cost simply add. this is the "add up the wishes" step from note 06, now with its exact formula.

once you have that number for every neuron in layer `L-1`, you repeat the whole procedure ([wrap up 9:14](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=554s)): treat layer `L-1` as the new last layer and walk backwards until you reach the input.

## worked example: a layer with two and two neurons

two neurons in the previous layer, two in this one. my own numbers: `a_prev = (0.5, 0.8)`, weights `W = [[0.4, -0.6], [0.9, 0.3]]`, biases `(0.1, -0.2)`, wanted outputs `y = (1, 0)`.

forward: `z = (-0.1800, 0.4900)`, `a = (0.4551, 0.6201)`, cost `0.6814`.

define `δ_j = ∂C/∂z_j = sigmoid'(z_j) × 2 (a_j - y_j)`, "the blame at output `j`":
- `δ_0 = 0.4551 × (1 - 0.4551) × 2 × (0.4551 - 1) = -0.2702`
- `δ_1 = 0.6201 × (1 - 0.6201) × 2 × (0.6201 - 0) = +0.2922`

then everything else is just `δ` times something cheap:
- weights: `∂C/∂w_jk = δ_j × a_prev_k`, for example `∂C/∂w_01 = -0.2702 × 0.8 = -0.2162`
- biases: `∂C/∂b_j = δ_j`
- previous activation 0: `δ_0 × w_00 + δ_1 × w_10 = -0.2702×0.4 + 0.2922×0.9 = -0.1081 + 0.2630 = +0.1549`

as C, with every one of the 8 numbers checked against a real nudge:

```c
// 07_layer_gradients.c  (full file: notes/code/07_layer_gradients.c)
double delta[NJ];                          // delta_j = dC/dz_j
for (int j = 0; j < NJ; j++) {
    double dC_da = 2.0 * (a[j] - y[j]);    // derivative of the squared gap
    double da_dz = a[j] * (1.0 - a[j]);    // derivative of sigmoid, written with its output
    delta[j] = da_dz * dC_da;
}
for (int j = 0; j < NJ; j++) {
    gb[j] = delta[j];                      // dz/db = 1
    for (int k = 0; k < NK; k++)
        gw[j][k] = delta[j] * a_prev[k];   // dz/dw_jk = a_prev_k
}
for (int k = 0; k < NK; k++) {
    ga[k] = 0.0;
    for (int j = 0; j < NJ; j++)
        ga[k] += delta[j] * w[j][k];       // sum over the paths through every j
}
```

the program prints, for each weight, the chain-rule value next to a tiny-nudge measurement. all eight agree to five decimals (for instance `w[0][1]  chain -0.21620  nudge -0.21620`).

## the same thing as matrices (my addition, not in the video)

look at the three loops. they are matrix operations from note 02:

![matrix form](../figures/fig_ml7_matrix_form.svg)

- the weight gradients are an **outer product**: `gw = δ × a_prevᵀ`. every weight is `δ_j × a_prev_k`.
- the sum over paths is **`Wᵀ × δ`**: multiply by the transposed weight matrix. "walk the weights backwards".

so forward is `W × a_prev`, backward is `Wᵀ × δ`. that is why real libraries are mostly matrix multiplies.

**systems note.** `W` is stored row-major (`w[j][k]`, row `j` contiguous). the forward pass reads a row at a time, which streams through memory nicely. the backward sum `ga[k] += delta[j] * w[j][k]` in the code above has `k` as the outer loop, so it walks down a column with a stride. swapping the loops (`j` outer, `k` inner, accumulate into `ga[k]`) reads each row contiguously instead. this is ordinary loop interchange, the same stride and locality reasoning as in computer architecture, and it matters more as `W` gets big.

## here is where most people go wrong:

- **reading `a(L)` as "a to the power L".** it is a layer label. when you see `a(L-1)` it is the previous layer's activation.
- **mixing up `w_jk` and `w_kj`.** the first index is the neuron you go **to**. check it against the matrix: row = to, column = from.
- **summing for weights too.** a weight has one path to the cost, so no sum. the sum over `j` appears for the **previous activations**, since each of those feeds many neurons.
- **using `w` where it should be `a_prev` (or the reverse).** the derivative of `z` with respect to a **weight** is the previous **activation**. the derivative of `z` with respect to a **previous activation** is the **weight**. they swap roles.
- **forgetting the average.** all of this is for one example. the real gradient averages over examples (or a mini-batch).

## recap

- one neuron per layer: `∂C/∂w = ∂z/∂w × ∂a/∂z × ∂C/∂a = a_prev × sigmoid'(z) × 2(a - y)`.
- bias is the same with the first factor replaced by 1. the previous activation is the same with it replaced by `w`.
- many neurons: add indices `j` and `k`. weights keep the formula, because each has one path.
- previous activations get a **sum over paths** through every neuron they feed.
- in matrix form: outer product for weight gradients, `Wᵀ × δ` for the wishes going back.

## test yourself

1. why is `∂z/∂b` equal to 1, and what does that make the bias gradient compared with the weight gradient?
   <details><summary>answer</summary>nothing multiplies the bias in `z = w·a_prev + b`, so a nudge to `b` moves `z` by exactly that nudge. the bias gradient is the weight gradient without the `a_prev` factor, which is just `δ`.</details>
2. a layer has 784 neurons before it and 16 in it. how many entries does the weight gradient `gw` have, and how many multiply-adds does the sum `ga[k] += delta[j] * w[j][k]` take?
   <details><summary>answer</summary>`gw` is 16 × 784 = 12,544 entries (the first-layer weights in note 03). the sum has one multiply-add per weight, so 16 × 784 = 12,544.</details>
3. neuron `k` feeds two outputs with `δ_0 = 0.5, w_00 = 2.0` and `δ_1 = -1.0, w_10 = 0.5`. what is its gradient `∂C/∂a_k`?
   <details><summary>answer</summary>`0.5 × 2.0 + (-1.0) × 0.5 = 1.0 - 0.5 = +0.5`. the two paths pull in opposite directions and partly cancel.</details>

## watch and read

videos first:
- this note's video: [3Blue1Brown, backpropagation calculus](https://www.youtube.com/watch?v=tIeHLnjs5U8).
- the intuition version, if the formulas felt fast: [backpropagation, intuitively](https://www.youtube.com/watch?v=Ilg3gGewQ5U) (note 06).
- code it yourself, on your list: [Andrej Karpathy, the spelled-out intro to neural networks and backpropagation (micrograd)](https://www.youtube.com/watch?v=VMj-3S1tku0). it builds exactly this chain rule bookkeeping in code.

articles: [Neural Networks and Deep Learning, chapter 2](http://neuralnetworksanddeeplearning.com/chap2.html) by Michael Nielsen derives the same equations in matrix form (the four "equations of backpropagation").

**jump to the moment in the video:** [the plan 0:04](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=4s) · [simplest network 0:40](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=40s) · [naming z 2:02](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=122s) · [derivative of C wrt w 2:50](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=170s) · [the nudge chain 3:11](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=191s) · [the three derivatives 4:07](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=247s) · [average over examples 5:16](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=316s) · [bias 5:46](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=346s) · [previous activation 6:06](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=366s) · [many neurons 6:43](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=403s) · [indices 7:07](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=427s) · [sum over paths 8:29](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=509s) · [wrap up 9:14](https://www.youtube.com/watch?v=tIeHLnjs5U8&t=554s)

next on the list: (optional) Karpathy's micrograd, then overfitting, softmax, cross-entropy.
