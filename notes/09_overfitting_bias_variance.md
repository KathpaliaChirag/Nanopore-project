# 09. overfitting, bias and variance

**one line:** a model can fail in two opposite ways. too rigid, and it cannot follow the real pattern (high bias). too flexible, and it follows the noise in whatever data it saw (high variance). good models sit in between.

part of the [reading list](../reading_list.md), stage 1 (optional video). video: [StatQuest, machine learning fundamentals: bias and variance](https://www.youtube.com/watch?v=EuBBz3bI-aA) (6 min). previous: [08, micrograd](08_micrograd.md). this connects to [note 01](01_what_is_machine_learning.md) (training vs testing) and the memorisation story in [note 04](04_gradient_descent.md).

---

## the problem first

in note 04 you saw that a network trained on **shuffled** labels still reached the same training accuracy as one trained on real labels. it could only have memorised. in note 01 you saw a squiggly line beat a straight line on training data and lose on test data. so "low error on the training set" cannot be the goal.

you need words for **why** a model fails, because the two failures need opposite fixes:
- fails because it is too simple: make it more flexible.
- fails because it is too flexible: make it simpler, or give it more data.

if you do not know which one you have, you will "fix" it in the wrong direction. bias and variance are the names for those two failures.

**analogy from your world.** tuning a branch predictor.
- a predictor that always says "taken" is simple and wrong in the same way on every program. consistent, but it cannot capture the pattern. that is **high bias**.
- a predictor with a giant table that memorises the exact history of one benchmark gets 100% on that benchmark and falls apart on the next one. its quality swings with whatever trace it saw. that is **high variance**, and the table is **overfit** to the benchmark.

## the example: height from weight (the video's)

the video measures the weight and height of mice ([the mouse data 0:28](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=28s)). light mice are short, heavier mice are taller, but after a certain weight they do not get any taller, just more obese. we want to predict height from weight.

![the mice data](../figures/fig_ml9_mice.svg)

two things to notice:
- there is a **true relationship** (the dashed curve), but we do not know its formula, so we approximate it with machine learning ([the true relationship 1:00](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=60s)). the video draws it for reference.
- we split the data into a **training set** (blue) to fit on, and a **testing set** (green) to judge on ([train / test split 1:20](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=80s)). same idea as note 01: the test mice are never used for fitting.

(the numbers in my figures are a simulation: height = 1 − e^(−3·weight) plus noise, 10 mice in each set. the video's plots have no numbers.)

## two models, same training data

method 1, **linear regression** (least squares): fit a straight line ([straight line 1:40](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=100s)). no matter how you fit it, a line never curves, so it can never match the arc of the true relationship. the video's name for that inability is **bias** ([bias 2:20](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=140s)). the straight line has a relatively large bias.

method 2: a **squiggly line**, very flexible, that hugs the training points along the arc ([squiggly line 2:30](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=150s)). it can follow the arc, so it has very little bias.

![the two fits on the training set](../figures/fig_ml9_two_fits.svg)

to compare, the video measures the **sum of squares**: distance from the fitted line to each point, squared, added up ([sums of squares 2:50](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=170s)). squared so that negative distances do not cancel positive ones.

on the training set the squiggly line wins: its distances are all 0 ([training contest 3:25](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=205s)). my numbers in this picture: straight line 0.235, squiggly 0.000.

here is the catch, and the reason test sets exist: that was the **training** set only.

## the contest flips on new mice

now score both on the testing set ([testing contest 3:45](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=225s)).

![the same fits on the testing set](../figures/fig_ml9_test_fits.svg)

the straight line wins. the squiggly line, perfect a moment ago, is far off. in my picture: line `0.066` against squiggly `2.944`. (the line scores lower on test than on train here by luck of which mice landed in the test set. i will come back to that.)

the video's name for this difference in fit between datasets is **variance** ([variance 4:05](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=245s)):
- the squiggly line has low bias but **high variance**: its score changes hugely between datasets, so it is hard to predict how it will do on future data. sometimes fine, sometimes terrible ([squiggly is high variance 4:20](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=260s)).
- the straight line has high bias but **low variance**: its scores are similar across datasets. maybe only "good", never "great", but consistently good ([straight line is consistent 4:45](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=285s)).

when a model fits the training set very well and the testing set badly it is **overfit** ([overfit 5:10](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=310s)). the ideal model has low bias (it can model the true relationship) **and** low variance (it gives consistent predictions across datasets). you get there by finding the sweet spot between a simple and a complex model ([sweet spot 5:25](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=325s)).

## see variance with your own eyes (my addition)

the video's definition of variance ("the difference in fits between datasets") is informal. the precise version: **take many different training sets from the same source, fit the same type of model to each, and look at how much the predictions at one weight jump around.** high jumping = high variance. and **bias** = how far the **average** of those predictions sits from the truth.

so i ran the experiment (training mice are spread one per tenth of the weight range, test mice are uniform random). 30 different training sets, 10 mice each, three models:

![30 fits each](../figures/fig_ml9_many_fits.svg)

- straight line (left): all 30 lines are almost the same, and **all wrong in the same way**: too high at both ends, too low in the middle. that is bias, with little variance.
- degree 2 (middle): a gentle curve. close to the truth, and the 30 curves agree.
- degree 9 polynomial (right, the "squiggly line": a degree 9 polynomial can pass through all 10 points): its **average** is near the truth, but every individual fit is wildly different. that is variance.

the whole thing as a table. `SSE` is the sum of squares from above over 10 points, and each row is the average over 2000 different training sets (code: `notes/code/09_bias_variance.c`):

| model | training SSE | testing SSE (typical, median) | testing SSE (average) | bias² | variance |
|---|---|---|---|---|---|
| degree 1 (line) | 0.160 | 0.190 | 0.204 | 0.0086 | 0.0023 |
| degree 2 | 0.075 | 0.124 | 0.138 | 0.0005 | 0.0033 |
| degree 3 | 0.060 | 0.131 | 0.147 | 0.00002 | 0.0047 |
| degree 5 | 0.041 | 0.165 | 0.225 | about 0 | 0.0133 |
| degree 9 (squiggly) | 0.000 | 5.05 | 303 | about 0 (measured 0.009, estimation noise, see below) | 94.7 |

read it left to right:
- **training SSE only ever falls** as the model gets more flexible. it ends at exactly 0 for degree 9. that is why training error cannot pick the model.
- **testing SSE falls, then rises**. best at degree 2 here. that U-shape is the whole trade-off.
- **bias² falls fast and variance rises**. the line has the most bias. degree 9's true bias² is about 0 (the measured 0.009 is estimation noise, see the check below) but its variance is about 95.
- the "average" test score of degree 9 is 303 while the median is 5. a few training sets give catastrophic fits and drag the average. that is variance showing up.

![the trade-off across degrees](../figures/fig_ml9_tradeoff.svg)

a check that the pieces fit together (standard result for squared error, not in the video): expected test error is about `noise + bias² + variance`. the noise here is 0.1 for 10 points (my noise level 0.1 squared, times 10). for degree 2: `0.1 + 10 × (0.0005 + 0.0033) = 0.138`, and the measured average is `0.1375`. for degree 1: `0.1 + 10 × (0.0086 + 0.0023) = 0.21` against measured `0.204`. the decomposition works. (for degree 9 the average is dominated by rare disasters, so the check is not reliable there, and the bias² estimate for degree 9 is mostly sampling noise.)

the core of the experiment in C (the file is about 120 lines; this is the measuring part):

```c
// for every x on a grid, look at the predictions from NSETS different training sets
for (int k = 0; k < NG; k++) {
    double m = 0, v = 0;
    for (int s = 0; s < NSETS; s++) m += pred[d][s][k];
    m /= NSETS;                                   // the AVERAGE prediction at this x
    for (int s = 0; s < NSETS; s++) v += (pred[d][s][k] - m) * (pred[d][s][k] - m);
    var += v / NSETS;                             // variance: how much predictions jump between training sets
    b2 += (m - truth(g[k])) * (m - truth(g[k]));  // bias^2: how far the average is from the truth
}
b2 /= NG; var /= NG;     // average over the grid
b2 -= var / NSETS;       // the average of 2000 noisy fits is itself noisy: remove that bit (why a few cells read -0.00000)
```

![bias and variance as archery](../figures/fig_ml9_targets.svg)

## the fixes the video names

the video says the usual ways to find the sweet spot are **regularization, boosting and bagging** ([regularization, boosting, bagging 5:45](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=345s)). it only names them (and points to its random forest video for bagging). my one-line summaries:

![three remedies](../figures/fig_ml9_remedies.svg)

## where this shows up in networks

a net's flexibility grows with its number of parameters (note 03: 13,002 for the digits net, note 08: 41 for the toy one). a net with enough parameters can memorise its training data like the squiggly line. note 04's shuffled-labels result is the extreme case. what you watch during training is the **gap**: training loss going down while the loss on held-out data stops improving or rises is the same overfitting picture.

## here is where most people go wrong:

- **trusting the training score.** it only ever gets better with more flexibility (the table). only a held-out set shows overfitting.
- **choosing the model by its test score.** if you try 9 degrees and keep the best test result, the test set has now influenced your choice, so it is no longer an honest judge. the usual fix (my addition, standard practice): split into three, train / validation (pick the model) / test (report once at the end).
- **trusting one test set.** my line scored 0.235 on training and 0.066 on testing in the picture, which looks like "better on test", pure luck of which mice landed where. across 2000 test sets the standard deviation of the line's test SSE was about 0.09. one number from one split can mislead.
- **using "variance" in two meanings.** the video's meaning is "how much the fit changes between datasets". it is not the spread of the data itself.
- **thinking more data cures every problem.** more data shrinks variance (the squiggle gets pinned down), but a straight line stays a straight line however many mice you add. bias comes from the model's shape. (standard result, not shown in the video.)
- **reading the sweet spot as a fixed degree.** degree 2 was best for my curve, noise level and 10 mice. different data, different sweet spot.

## recap

- **bias:** the model cannot capture the true relationship (too rigid). consistent but wrong in the same way.
- **variance:** the model's fit changes a lot between datasets (too flexible). it chases noise.
- **overfit:** great on training, bad on testing.
- training error always improves with flexibility. testing error is U-shaped. pick the bottom of the U using data the model did not train on.
- regularization, bagging and boosting are the standard ways to find the sweet spot.

## test yourself

1. model A: training SSE 0, testing SSE 50. model B: training SSE 0.2, testing SSE 0.3. which is overfit, and which would you use?
   <details><summary>answer</summary>A is overfit (perfect on training, terrible on new data). use B. its two scores are close, so its future performance is predictable.</details>
2. you fit a straight line to curved data, then collect ten times more data and refit. does the bias go away?
   <details><summary>answer</summary>no. a line cannot bend however many points it sees. more data mostly shrinks variance, not bias. to reduce bias you need a more flexible model.</details>
3. from the table: degree 4 had bias² about 0 and variance 0.00697. estimate its test SSE for 10 points using `noise + 10 × (bias² + variance)`, with noise 0.1.
   <details><summary>answer</summary>`0.1 + 10 × 0.00697 = 0.1697`. the measured average was `0.1668`, so the decomposition holds.</details>

## watch and read

videos first:
- this note's video: [StatQuest, bias and variance](https://www.youtube.com/watch?v=EuBBz3bI-aA).
- the earlier train/test idea: [01, what machine learning is](https://www.youtube.com/watch?v=Gv9_4yMHFhI).
- for bagging, the video points to StatQuest's random forest video (find it on the StatQuest channel by title).

articles: Scott Fortmann-Roe, "Understanding the Bias-Variance Tradeoff" (his website, with interactive pictures), and chapter 7 ("Model Assessment and Selection") of *The Elements of Statistical Learning* by Hastie, Tibshirani and Friedman, which derives the decomposition (free PDF from the authors' site, not sure of the exact link, search the title).

**jump to the moment in the video:** [the mouse data 0:28](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=28s) · [the true relationship 1:00](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=60s) · [train / test split 1:20](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=80s) · [straight line 1:40](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=100s) · [bias 2:20](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=140s) · [squiggly line 2:30](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=150s) · [sums of squares 2:50](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=170s) · [training contest 3:25](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=205s) · [testing contest 3:45](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=225s) · [variance 4:05](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=245s) · [squiggly is high variance 4:20](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=260s) · [straight line is consistent 4:45](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=285s) · [overfit 5:10](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=310s) · [sweet spot 5:25](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=325s) · [regularization, boosting, bagging 5:45](https://www.youtube.com/watch?v=EuBBz3bI-aA&t=345s)

next on the list: softmax, then (optional) cross-entropy.
