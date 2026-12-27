# 10. argmax and softmax: turning raw scores into an answer

**one line:** a network with several outputs produces raw scores that can be any number. argmax picks the winner but cannot be trained through, so training uses softmax: a smooth version that turns the scores into numbers between 0 and 1 that add up to 1.

part of the [reading list](../reading_list.md), stage 1. video: [StatQuest, neural networks part 5: argmax and softmax](https://www.youtube.com/watch?v=KpKog-L9veg) (14 min). previous: [09, overfitting, bias and variance](09_overfitting_bias_variance.md). the video assumes you know the main ideas of neural networks, backpropagation, and networks with multiple outputs ([what you should know first 0:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=20s)). notes 03 to 07 cover that.

---

## the problem first

you built a network for the iris flowers: it has three outputs, one each for setosa, versicolor and virginica. you feed in a flower and get three numbers. now two questions:

1. **what is the answer?** you want one species, not three numbers.
2. **how do you train it?** training needs a loss and a gradient (notes 04 to 06). the loss has to be a smooth function of the outputs.

the first question has an easy answer (take the biggest), but that answer breaks the second. softmax is the fix.

**analogy.** an election. argmax is "winner takes all": one candidate gets the seat, everyone else gets nothing. nobody can tell how close the race was. softmax is the **vote share**: 68%, 11%, 21%. the winner is the same, but you also see the margins. and if one candidate gains a few votes, their share changes a little, smoothly. that smoothness is what gradient descent needs.

## the raw outputs

the video's example ([the example raw outputs 1:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=80s)): an iris with petal width 0 and sepal width 1 goes through the network. the three raw outputs are `1.43` (setosa), `-0.4` (versicolor), `0.23` (virginica).

![raw outputs](../figures/fig_ml10_raw_outputs.svg)

raw outputs are not limited to 0 to 1. 1.43 is above 1, -0.4 is below 0 ([raw outputs are not 0 to 1 1:40](https://www.youtube.com/watch?v=KpKog-L9veg&t=100s)). this wide range makes them harder to interpret than they need to be, which is one reason the raw outputs go through an argmax or softmax layer before a final decision.

(in programming terms, these raw scores are usually called **logits**. that name is not in the video. my addition.)

## argmax: the winner

argmax sets the largest value to 1 and all the others to 0 ([argmax 2:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=140s)). here: setosa gets 1, versicolor and virginica get 0. the prediction is simply "the output with a 1 in it", very easy to read.

## why argmax cannot train a network

the catch ([why argmax cannot train 3:05](https://www.youtube.com/watch?v=KpKog-L9veg&t=185s)): training uses derivatives, and argmax's output is made of constants, 0 and 1. the video plots the second largest output, 0.23, and asks what argmax does as the other value moves: 1 above 0.23, 0 below it, flat both ways. i show the same idea in my C check and figure by varying virginica's own raw output instead: below the winner's 1.43 its argmax output is 0, above it is 1. both stretches are flat, so the slope is 0. plug a 0 into the chain rule (note 05) and the whole gradient becomes 0, and gradient descent never moves. the video's phrase: you can't use argmax for backpropagation. (right at the jump the slope is undefined. the video says "zero or undefined".)

![argmax is flat, softmax is smooth](../figures/fig_ml10_argmax_vs_softmax.svg)

my C check: nudge virginica's raw output by `0.001`. argmax output: `0 -> 0`, slope `0.0`. softmax output: `0.20607 -> 0.20623`, slope `0.164`.

## softmax: the smooth version

the video's one-sentence rule ([softmax 4:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=260s), [the formula 4:45](https://www.youtube.com/watch?v=KpKog-L9veg&t=285s)): **raise e to each raw output, then divide by the sum of e raised to every raw output.**

`softmax_i = e^(raw_i) / (e^(raw_1) + e^(raw_2) + e^(raw_3))`

![the recipe](../figures/fig_ml10_recipe.svg)

with the example ([the three outputs 5:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=320s)): `e^1.43 = 4.179`, `e^-0.4 = 0.670`, `e^0.23 = 1.259`, total `6.108`. so setosa gets `4.179 / 6.108 = 0.684`.

one small mismatch to be aware of: the video shows `0.69, 0.10, 0.21`. from the raw values exactly as shown on screen i get `0.684, 0.110, 0.206`. probably the video's raw values are rounded for display and its softmax numbers come from the unrounded ones, not sure, verify. close enough for the story.

**why e?** the video does not explain this. my reasoning, a few reasons that fit together:
- `e^x` is always **positive**, even for a negative score like -0.4. a plain "x divided by the sum" would give a negative share.
- `e^x` is **increasing**, so a bigger score always gets a bigger share (order preserved).
- the probabilities depend only on score **differences**: `p_setosa / p_virginica = e^(1.43 - 0.23) = e^1.2 = 3.32`, and indeed `0.684 / 0.206 = 3.32`. a gap of 1 in raw score always means a factor of `e` (about 2.7) in probability.
- its derivative is neat, as you will see below.

## what softmax guarantees

the video points at three things ([order is preserved 6:40](https://www.youtube.com/watch?v=KpKog-L9veg&t=400s) to [sums to 1 7:50](https://www.youtube.com/watch?v=KpKog-L9veg&t=470s)):

![three properties](../figures/fig_ml10_properties.svg)

1. **order is preserved.** the biggest raw output gets the biggest softmax output, and so on. so the winner is the same as with argmax.
2. **every output is between 0 and 1,** however many outputs there are.
3. **they add up to 1.** as long as the classes are mutually exclusive (a flower is one species), they can be read as predicted probabilities.

## do not trust those "probabilities" too much

the video puts the word in quotes ([do not trust the probabilities 8:10](https://www.youtube.com/watch?v=KpKog-L9veg&t=490s)). the weights and biases depend on the random initial values. start from different random values and you can get a network that classifies the data **just as well** but with different raw outputs, therefore different softmax outputs. so the numbers depend on the input **and on the random start**. treat them as scores that rank classes sensibly, not as calibrated chances. ("calibrated" is my word: it means "the 70% predictions come true 70% of the time".)

## the derivative, the reason softmax exists

with argmax the derivative was 0. softmax has a real one ([the derivative 10:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=620s)). for the setosa output with respect to setosa's own raw output:

`d p_setosa / d raw_setosa = p_setosa × (1 - p_setosa)`

with `p = 0.69` the video gets `0.21` ([the derivative 10:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=620s)). (the video points to a separate video for the derivation.)

the other raw outputs also affect setosa's share, because they sit in the denominator ([the other derivatives 11:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=680s)):

`d p_setosa / d raw_versicolor = - p_setosa × p_versicolor`, and the same with virginica.

the video gets `-0.07` and `-0.15`. (my arithmetic on its rounded values gives `-0.07` and `-0.14`, and the unrounded values give `-0.14` too. the video's `-0.15` looks like a small slip in the video, not sure, verify.)

all nine of them as a matrix, from my run:

![the softmax derivative matrix](../figures/fig_ml10_derivative.svg)

how to read it, in plain words:
- **diagonal:** raise your own score, your share goes up.
- **off the diagonal:** raise someone else's score, your share goes down (their gain comes out of your share).
- **each row adds to 0:** the shares must keep totalling 1, so every gain is paid for by losses.

the C program checks every entry of that matrix against a tiny nudge, and all nine agree to five decimals.

so unlike argmax (derivative 0 or undefined), softmax can feed gradient descent ([argmax to classify, softmax to train 12:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=740s)). that is the standard split the video ends with: **softmax to train, argmax to classify** new observations.

## the code

```c
// 10_softmax.c  (trimmed, full file: notes/code/10_softmax.c)
static void softmax(const double *x, double *p, int n) {
    double mx = x[0];
    for (int i = 1; i < n; i++) if (x[i] > mx) mx = x[i];   // largest input (see the trap below)
    double sum = 0.0;
    for (int i = 0; i < n; i++) { p[i] = exp(x[i] - mx); sum += p[i]; }
    for (int i = 0; i < n; i++) p[i] /= sum;                // shares that add up to 1
}
// the derivative: dp_i / dx_j = p_i * ((i == j) - p_j)
double formula = p[i] * ((i == j) - p[j]);   // p(1-p) on the diagonal, -p_i p_j off it
```

output for the example: `softmax: setosa 0.6842  versicolor 0.1098  virginica 0.2061  (sum = 1.0000)`.

## systems notes (my additions)

**overflow.** `e^x` explodes. a `double` overflows near `e^709`. with raw outputs `1000, 1001, 1002` the naive formula computes `inf / inf = nan`. real code first subtracts the largest input, which does not change the answer (`e^c` cancels top and bottom) but makes every exponent `<= 0`:

![numerically safe softmax](../figures/fig_ml10_stable.svg)

my run prints `nan` for the naive version and `0.0900 0.2447 0.6652` for the safe one. adding 100 to every raw output leaves the answer unchanged (`0.6842 0.1098 0.2061`), for the same reason.

**temperature.** divide the raw outputs by `T` before softmax. `T = 0.5` makes it sharper (`0.896, 0.023, 0.081`), `T = 4` flatter (`0.421, 0.267, 0.312`). `T = 1` is plain softmax (`0.684, 0.110, 0.206`). as `T` goes to 0 you approach argmax, which is the cleanest way to see that softmax is "soft argmax".

**where it shows up in your MoE work.** a mixture-of-experts layer needs to decide which expert(s) handle each token. the usual design, as far as i know, is a small learned **router** that scores each expert, then applies softmax to those scores and keeps the top `k` (argmax is the `k = 1` case). details differ between models and i have not checked a specific one, so verify before citing. but the picture is: softmax gives smooth weights the router can be trained through, and picking the top `k` gives the sparse choice that inference needs.

![router picture (illustration)](../figures/fig_ml10_router.svg)

## here is where most people go wrong:

- **treating softmax outputs as trustworthy probabilities.** the video's warning. they depend on the random initial weights.
- **applying softmax when the classes are not mutually exclusive.** the shares are forced to add to 1, so one going up pushes the others down. for "this picture can have both a cat and a dog" you want something else (not covered in the video).
- **writing the naive formula.** works on the whiteboard, gives `nan` on real logits. subtract the max.
- **using argmax in the training loss.** zero gradient, no learning. argmax belongs at prediction time.
- **forgetting the cross terms** in the derivative. changing one raw output changes **all** the probabilities, not just its own.

## recap

- raw outputs can be any number, so they are hard to read.
- argmax: 1 for the biggest, 0 for the rest. easy to read, zero gradient, useless for training.
- softmax: `e^raw / sum of e^raw`. order is preserved, each output is in 0 to 1, they add up to 1.
- its derivative is `p(1 - p)` on the diagonal and `-p_i p_j` off it, so gradient descent works.
- train with softmax, classify with argmax. do not over-trust the probabilities. subtract the max in code.

## test yourself

1. raw outputs are `2, 0, 0`. what are the softmax outputs?
   <details><summary>answer</summary>`e^2 = 7.389`, `e^0 = 1`, `e^0 = 1`, total `9.389`. so `0.787, 0.107, 0.107`.</details>
2. you add 5 to every raw output. what happens to the softmax outputs?
   <details><summary>answer</summary>nothing. `e^5` multiplies top and bottom of every share and cancels. softmax only depends on the differences between scores. (that is also why subtracting the max is safe.)</details>
3. softmax outputs are `p = (0.5, 0.3, 0.2)`. what are `d p_0 / d raw_0` and `d p_0 / d raw_1`?
   <details><summary>answer</summary>`0.5 × (1 - 0.5) = 0.25` and `-0.5 × 0.3 = -0.15`. raising score 0 raises share 0; raising score 1 lowers share 0.</details>

## watch and read

videos first:
- this note's video: [StatQuest, argmax and softmax](https://www.youtube.com/watch?v=KpKog-L9veg).
- the cross-entropy video is next on your list. the video ends by saying that, with softmax outputs between 0 and 1, we usually use cross entropy as the loss instead of the sum of squared residuals ([cross entropy next 12:45](https://www.youtube.com/watch?v=KpKog-L9veg&t=765s)). (spoiler from me, to check there: with softmax followed by cross entropy, the combined gradient on each raw output turns out to be just `p - y`.)

articles: Michael Nielsen's *Neural Networks and Deep Learning*, chapter 3 ("softmax" section; chapter name from memory, not sure, verify), and Stanford's CS231n notes on linear classification (softmax classifier section).

**jump to the moment in the video:** [what you should know first 0:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=20s) · [the example raw outputs 1:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=80s) · [raw outputs are not 0 to 1 1:40](https://www.youtube.com/watch?v=KpKog-L9veg&t=100s) · [argmax 2:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=140s) · [why argmax cannot train 3:05](https://www.youtube.com/watch?v=KpKog-L9veg&t=185s) · [softmax 4:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=260s) · [the formula 4:45](https://www.youtube.com/watch?v=KpKog-L9veg&t=285s) · [the three outputs 5:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=320s) · [order is preserved 6:40](https://www.youtube.com/watch?v=KpKog-L9veg&t=400s) · [between 0 and 1 7:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=440s) · [sums to 1 7:50](https://www.youtube.com/watch?v=KpKog-L9veg&t=470s) · [do not trust the probabilities 8:10](https://www.youtube.com/watch?v=KpKog-L9veg&t=490s) · [general form 9:30](https://www.youtube.com/watch?v=KpKog-L9veg&t=570s) · [the derivative 10:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=620s) · [the other derivatives 11:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=680s) · [argmax to classify, softmax to train 12:20](https://www.youtube.com/watch?v=KpKog-L9veg&t=740s) · [cross entropy next 12:45](https://www.youtube.com/watch?v=KpKog-L9veg&t=765s)

next on the list: (optional) cross-entropy loss.
