# 11. cross entropy: the loss for classifiers

**one line:** for a classifier that outputs probabilities, the loss is `-ln(probability given to the correct answer)`. a right answer with high confidence costs almost nothing. a wrong one with high confidence costs a lot, and the cost keeps growing, which is what makes learning fast when the network is badly wrong.

part of the [reading list](../reading_list.md), stage 1 (optional video). video: [StatQuest, neural networks part 6: cross entropy](https://www.youtube.com/watch?v=6ArSys5qHAU) (9 min). previous: [10, argmax and softmax](10_softmax.md). the video assumes you know the main ideas of neural networks, backpropagation, and softmax and argmax ([what you should know first 0:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=20s)).

---

## the problem first

in notes 04 to 08 the loss was the **sum of squared residuals**: gap between prediction and target, squared, added up ([the old loss: squared residuals 0:59](https://www.youtube.com/watch?v=6ArSys5qHAU&t=59s)). that fits a network whose output can be any number.

a classifier is different. after softmax ([why softmax for training 1:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=80s)) its outputs are probabilities between 0 and 1, and the right answer is "this one class". you need a loss for that, and the video says we often use cross entropy for it, "super simple" in practice ([it is super simple 1:40](https://www.youtube.com/watch?v=6ArSys5qHAU&t=100s)).

**analogy.** a weather forecaster. one says 90% chance of rain, it rains: fine. another says 1% chance of rain, it rains: you would be much more annoyed at the second forecaster, even though squared error only sees "0.99 wrong" against "0.1 wrong". cross entropy measures that annoyance, and it grows without limit as the forecast gets more confidently wrong. (analogy is mine.)

## the recipe

for one training example ([row 1: setosa 2:15](https://www.youtube.com/watch?v=6ArSys5qHAU&t=135s), [the formula 2:25](https://www.youtube.com/watch?v=6ArSys5qHAU&t=145s)):

1. run the example through the network and softmax. you get a probability for each class.
2. look only at the probability given to the **true** class.
3. the loss is `- ln` of that.

![the recipe](../figures/fig_ml11_recipe.svg)

the video's first row is a setosa flower and softmax gives setosa `0.57`. so the loss is `-ln(0.57) = 0.562` (the video shows 0.56). "ln" is the natural log, log base e, same `e` as in softmax.

**why does only one term matter?** the full formula the video writes is ([general form 2:51](https://www.youtube.com/watch?v=6ArSys5qHAU&t=171s), [the other terms go poof 3:45](https://www.youtube.com/watch?v=6ArSys5qHAU&t=225s)):

`loss = - sum over classes of ( observed probability × ln(predicted probability) )`

the observed probability is 1 for the true class and 0 for all the others. every other term is multiplied by 0 and disappears (the video's "poof"), leaving `-1 × ln(predicted probability of the true class)`. the video also says that if you have seen the formula in another form, it is because networks only need this simplified version.

## three rows, one total

the video does the same for two more rows ([row 2 4:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=260s), [row 3 4:55](https://www.youtube.com/watch?v=6ArSys5qHAU&t=295s)):

![three rows](../figures/fig_ml11_rows.svg)

| row | true species | predicted probability of it | loss `-ln(p)` (video) | exact |
|---|---|---|---|---|
| 1 | setosa | 0.57 | 0.56 | 0.562 |
| 2 | virginica | 0.58 | 0.54 | 0.545 |
| 3 | versicolor | 0.52 | 0.65 | 0.654 |

the total error is the sum, `1.75` in the video ([total error 5:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=320s)). adding the exact values gives `1.761`. the video's number looks like it added the rounded values (0.56 + 0.54 + 0.65 = 1.75), same flavour of mismatch as in note 10. then backpropagation adjusts the weights and biases to push that total down.

a practical note (my addition): the video adds the rows up. libraries usually **average** over the batch instead. PyTorch's cross entropy loss does that by default, as far as i know, not sure of every version, verify. the learning-rate scale changes, the direction does not.

## why not just keep squared residuals?

the video asks the question itself ([why not squared residuals 5:45](https://www.youtube.com/watch?v=6ArSys5qHAU&t=345s)): if we can compute the residual (observed probability minus predicted, `1 - 0.57 = 0.43`), we can square it, so why not? the answer is in the shape of the two loss curves, with the probability given to the right class on the x axis ([the loss curves 7:00](https://www.youtube.com/watch?v=6ArSys5qHAU&t=420s)):

![loss curves](../figures/fig_ml11_curves.svg)

- squared residual `(1 - p)²` only goes from 1 (completely wrong) to 0 (perfect), so a bad prediction is capped at a loss of 1 (the video: the change in loss "is not as large").
- cross entropy `-ln(p)` "explodes" as the prediction gets worse: 2.3 at `p = 0.1`, 4.6 at `p = 0.01`, 6.9 at `p = 0.001`, infinite at `p = 0` (these numbers are mine).

and what matters for learning is the **slope** ([the slope argument 7:50](https://www.youtube.com/watch?v=6ArSys5qHAU&t=470s)). backprop's step size depends in part on the derivative (you saw that in notes 04 and 05). for a bad prediction the cross entropy curve is steep, the squared curve is not, so cross entropy takes a relatively large step towards a better prediction ([a bigger step 8:15](https://www.youtube.com/watch?v=6ArSys5qHAU&t=495s)).

![slopes](../figures/fig_ml11_slopes.svg)

the numbers (mine, from the C program): slope of `-ln(p)` is `-1/p`, slope of `(1-p)²` is `-2(1-p)`.

| p (true class) | cross entropy | its slope | squared | its slope |
|---|---|---|---|---|
| 0.9 | 0.105 | -1.1 | 0.010 | -0.2 |
| 0.5 | 0.693 | -2 | 0.250 | -1 |
| 0.1 | 2.303 | -10 | 0.810 | -1.8 |
| 0.01 | 4.605 | -100 | 0.980 | -1.98 |
| 0.001 | 6.908 | -1000 | 0.998 | -2.0 |

at `p = 0.01` cross entropy pushes about 50 times harder.

## the same thing, one level deeper (my addition)

the video compares slopes with respect to the **probability**. but the network does not control the probability directly. it controls the raw scores, and the probability is `softmax(raw)`. the real chain is: loss, then softmax, then raw scores. so the interesting number is the gradient on the **raw scores**.

two results, both checked by a tiny nudge in `notes/code/11_cross_entropy.c`:

**1. with softmax, cross entropy has a beautiful gradient: `p - y`.** `p` is the vector of predicted probabilities, `y` is 1 for the true class and 0 for the rest. with note 10's iris example (raw `1.43, -0.4, 0.23`, true class setosa, `p = 0.684, 0.110, 0.206`):

![p minus y](../figures/fig_ml11_p_minus_y.svg)

`p - y = (-0.316, +0.110, +0.206)`. gradient descent raises setosa's raw score and lowers the other two, each by exactly the size of how wrong it was. the big messy softmax derivative matrix from note 10 and the `-1/p` from the log cancel into this. the video says that the next video does backpropagation with cross entropy (it does not do this derivation here), so treat this as a preview.

**2. with squared error on top of softmax, learning stalls when the model is confidently wrong.** take raw scores `-5, 5, 0` with true class 0. the network gives the true class a probability of `0.000045`.

![confidently wrong](../figures/fig_ml11_confident_wrong.svg)

gradient on raw score 0 (the one that should go **up**; "squared error" here is summed over all three outputs, as in the C program):
- cross entropy: `-0.99995`. full strength.
- squared error through softmax: `-0.00018`. about 5,500 times weaker.

why: softmax is flat when it is saturated (note 10: the derivative `p(1-p)` is about 0 when `p` is near 0 or 1), so the squared loss's gradient gets multiplied by that near-zero. the `ln` in cross entropy undoes exactly that flatness (the `1/p` cancels the small `p`). this is my explanation, and the numbers above are what makes it concrete: the model that is most wrong gets the least help under squared error.

## the code

```c
// 11_cross_entropy.c  (trimmed, full file: notes/code/11_cross_entropy.c)
// loss of ONE example: minus the natural log of the probability given to the TRUE class
static double cross_entropy(const double *raw, int truth) {
    double p[K]; softmax(raw, p, K);          // safe softmax from note 10
    return -log(p[truth]);
}
// the gradient on the raw scores is p - y
for (int j = 0; j < K; j++) grad[j] = p[j] - (j == truth);   // (in the file this appears inside the nudge-check loop)
```

program output for the video's three probabilities: `0.562, 0.545, 0.654, total 1.761`.

## systems note: do not compute `-ln(softmax(x))` naively (my addition)

with raw scores `-800, 800, 0` and true class 0, the true class's probability underflows to exactly `0`, and `-ln(0)` is infinity, even though the correct loss is a perfectly finite `1600`.

![numerically stable form](../figures/fig_ml11_stable.svg)

the safe form never builds `p` at all: `loss = -raw[true] + ln(sum of e^raw)`, with the max subtracted inside the sum (note 10's trick). my C program prints `inf` for the naive one and `1600.0` for the stable one, and the same `0.379537` for both on the ordinary iris example. libraries do this for you.

## here is where most people go wrong:

- **applying softmax twice.** many libraries' cross-entropy functions expect **raw scores** and apply softmax (really log-softmax) inside. if you already softmaxed, you apply it twice and train on garbage. (PyTorch's `CrossEntropyLoss` works this way as far as i know, verify in the docs of your version.)
- **taking `log(0)`.** a probability that underflows to 0 gives infinity. use the stable form.
- **mixing up log bases.** the video says log base e. base 2 changes the loss by a constant factor (it is then in "bits"), harmless for training but your numbers will not match.
- **forgetting that only the true class's probability counts.** a prediction with 0.4 on the right class and the other 0.6 split anywhere costs the same `-ln(0.4)`, however the remaining 0.6 is spread.
- **using it when the classes are not mutually exclusive** or the output is a plain number. cross entropy here assumes the softmax setup. for a plain number output use squared residuals, as in the video's first minute ([the old loss: squared residuals 0:59](https://www.youtube.com/watch?v=6ArSys5qHAU&t=59s)).

## recap

- classifier loss: `-ln(p)`, where `p` is the probability given to the true class. all other terms in the general formula vanish because their observed probability is 0.
- sum (or average) over the training rows to get the total error. the video's example total is 1.75.
- versus squared residuals, cross entropy is **steeper** when the prediction is bad, so backprop takes bigger steps exactly when it should.
- with softmax the gradient on the raw scores is `p - y` (my addition, previewed here, the video covers backprop with cross entropy next).
- compute it with log-sum-exp, not `log(softmax(x))`.

## test yourself

1. the true class gets probability 0.25. what is the cross entropy?
   <details><summary>answer</summary>`-ln(0.25) = 1.386`.</details>
2. model A gives the true class `0.9` on every example, model B gives it `0.5`. which has the smaller cross entropy, and by how much per example?
   <details><summary>answer</summary>A. `-ln(0.9) = 0.105` against `-ln(0.5) = 0.693`, a difference of about `0.588` per example.</details>
3. softmax gave `p = (0.2, 0.7, 0.1)` and the true class is class 2 (the middle one). what are the gradients on the three raw scores with cross entropy?
   <details><summary>answer</summary>`p - y = (0.2 - 0, 0.7 - 1, 0.1 - 0) = (+0.2, -0.3, +0.1)`. the true class's score goes up (negative gradient means increase), the others go down.</details>

## watch and read

videos first:
- this note's video: [StatQuest, cross entropy](https://www.youtube.com/watch?v=6ArSys5qHAU).
- the backprop-with-cross-entropy video that the video says is next: StatQuest, neural networks part 7, on cross entropy and backpropagation (find it on the StatQuest channel by title, i did not check the exact title or link). it is not on your list, optional.
- if softmax felt fast: [10, softmax](https://www.youtube.com/watch?v=KpKog-L9veg).

articles: Michael Nielsen, *Neural Networks and Deep Learning*, chapter 3 (cross-entropy cost function; "chapter 3" from memory, not sure, verify).

**jump to the moment in the video:** [what you should know first 0:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=20s) · [the old loss: squared residuals 0:59](https://www.youtube.com/watch?v=6ArSys5qHAU&t=59s) · [why softmax for training 1:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=80s) · [it is super simple 1:40](https://www.youtube.com/watch?v=6ArSys5qHAU&t=100s) · [row 1: setosa 2:15](https://www.youtube.com/watch?v=6ArSys5qHAU&t=135s) · [the formula 2:25](https://www.youtube.com/watch?v=6ArSys5qHAU&t=145s) · [general form 2:51](https://www.youtube.com/watch?v=6ArSys5qHAU&t=171s) · [the other terms go poof 3:45](https://www.youtube.com/watch?v=6ArSys5qHAU&t=225s) · [row 2 4:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=260s) · [row 3 4:55](https://www.youtube.com/watch?v=6ArSys5qHAU&t=295s) · [total error 5:20](https://www.youtube.com/watch?v=6ArSys5qHAU&t=320s) · [why not squared residuals 5:45](https://www.youtube.com/watch?v=6ArSys5qHAU&t=345s) · [the loss curves 7:00](https://www.youtube.com/watch?v=6ArSys5qHAU&t=420s) · [the slope argument 7:50](https://www.youtube.com/watch?v=6ArSys5qHAU&t=470s) · [a bigger step 8:15](https://www.youtube.com/watch?v=6ArSys5qHAU&t=495s) · [backprop is next 8:35](https://www.youtube.com/watch?v=6ArSys5qHAU&t=515s)

that is the last video of stage 1 on your reading list. next is stage 2: from words to transformers, starting with word embeddings.
