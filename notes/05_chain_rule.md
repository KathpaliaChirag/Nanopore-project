# 05. the chain rule

**after this note you can:** say what a derivative is, explain the chain rule as "when one thing drives another, multiply the rates", apply it to a two-step formula by hand (including the "stuff inside parentheses" trick), and say why this one rule is the engine behind how a neural network gets its gradient.

**you need:** [04, gradient descent](04_gradient_descent.md) helps (slope, cost, squared gaps), but section 1 re-explains what a derivative is from scratch.

**video this note follows:** [The Chain Rule, clearly explained](https://www.youtube.com/watch?v=wl1myxrtQHQ) (StatQuest with Josh Starmer, 18 min). each section ends with a link to the matching moment. the video itself assumes you know what a derivative is. this note does not. the diagrams, and the numbers in them, are my own unless i say otherwise.

part of the [reading list](../reading_list.md), stage 1. this is the optional maths step before backpropagation. note 04 ended with "a black box returns the gradient". this note opens the box a little.

---

## 1. a derivative is a slope

a **derivative** tells you how fast one quantity changes when another one changes. on a graph, it is the **slope of the tangent line**: the straight line that just touches the curve at one point and points along it.

the video's setup: people were measured on how much they liked StatQuest (x-axis) and how awesome they found it (y-axis), and a parabola fits the data: `awesomeness = likes²`. at any point, the slope of the tangent says how quickly awesomeness changes as likes changes.

the **power rule** gives that slope with no drawing: to differentiate `x²`, multiply by the power (2) and lower the power by one. `x²` becomes `2 × x`. so at likes = 1.5 the slope is 3.

![the derivative as a tangent slope](../figures/fig_ml5_power_rule.svg)

the notation: "the derivative of awesomeness with respect to likes" is written `d awesomeness / d likes`. read it as "how much awesomeness changes per unit change in likes".

▶ video: [0:21](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=21s) (assumes you know derivatives), [0:41](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=41s) (the parabola), [1:00](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=60s) (derivative = tangent slope) and [1:21](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=81s) (the power rule)

## 2. the simplest chain: weight, height, shoe size

the video's first example has two straight-line relationships:

- **weight predicts height.** the green line goes up 2 for every 1 across. slope = 2, so `height = 2 × weight`.
- **height predicts shoe size.** the orange line goes up 1/4 for every 1 across. slope = 1/4, so `shoe size = 1/4 × height`.

so you can chain them. tell me someone's weight, i predict their height, then use that height to predict their shoe size.

now the question: **if weight goes up by 1, how much does shoe size go up?** follow the change through:

1. weight up by 1 makes height go up by 2,
2. height up by 2 makes shoe size go up by 2 × 1/4 = 1/2.

the two slopes **multiplied**: `2 × 1/4 = 1/2`.

![the two slopes multiply](../figures/fig_ml5_two_lines.svg)

in the notation of section 1, the video's statement is:

> `d shoe / d weight  =  d shoe / d height  ×  d height / d weight`

this is **the chain rule.** it works because height is the **link** between weight and shoe size.

a way to remember it (my addition, not the video's): rates multiply like exchange rates. if 1 euro buys 2 dollars and 1 dollar buys 4 pounds, 1 euro buys 8 pounds. you multiply the two rates along the chain.

▶ video: [2:00](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=120s) (weight and height), [2:24](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=144s) (height and shoe size), [2:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=160s) (chaining the predictions), [3:02](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=182s) (slope of the green line is 2), [4:02](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=242s) (slope of the orange line is 1/4), [5:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=340s) (the product), [6:01](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=361s) ("the essence of the chain rule") and [6:12](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=372s) (the answer, one half)

## 3. a harder chain: curves instead of lines

lines have the same slope everywhere, so the first example was easy. the second example uses curves, where the slope changes from point to point.

the video's story: the longer since your last snack (time, `t`), the hungrier you are, and the hungrier you are, the more you crave ice cream. two equations:

| step | equation | derivative (power rule) |
|---|---|---|
| time to hunger | `hunger = t² + 1/2` | `d hunger / d t = 2t` |
| hunger to craving | `craves = √hunger` | `d craves / d hunger = 1 / (2√hunger)` |

two small gaps in the table. the square root is a power of 1/2, so the same power rule works: multiply by 1/2, lower the power by one, and you get `1/2 × hunger^(−1/2) = 1 / (2√hunger)` (take this one on trust for now). and the `+ 1/2` in the hunger equation does not change as t changes, so it adds nothing to the derivative.

*(the video describes the hunger curve as "exponential with intercept one half" (intercept here just means the starting value, 1/2, when t = 0), but the equation it uses in the maths is the square plus one half written above.)*

feed the first equation's output (hunger) into the second equation and you get a formula with no obvious derivative. the chain rule avoids having to find one:

> `d craves / d t  =  d craves / d hunger  ×  d hunger / d t`
> `= 1 / (2√hunger) × 2t = 2t / (2√hunger) = t / √hunger`, because the twos cancel.

![the chain rule on the hunger example](../figures/fig_ml5_hunger_chain.svg)

writing the answer in terms of t alone gives `t / √(t² + 1/2)`. the video plugs the hunger equation back in and cancels the twos ([8:46](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=526s)). writing the result as one fraction is mine, and so is the numeric check. the bottom of the figure checks it with a number, three ways, and all three agree at t = 1. the third way, nudging t by 0.001 and seeing how much the craving moves, is a good habit: **you can always test a derivative by nudging.**

▶ video: [6:28](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=388s) (the hunger story), [7:00](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=420s) (craving curve), [7:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=460s) (why differentiating the jammed formula is no fun), [8:02](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=482s) (the two power-rule derivatives), [8:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=520s) (plug in, cancel the twos) and [9:00](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=540s) (what the result means)

## 4. when the equations come jammed together

in real problems you are usually not given two neat equations. you get one formula with one step stuffed inside another: `craves = √(t² + 1/2)`. how do you find the chain?

the video's trick: **look for something you can put in parentheses.** here the square root's contents. call "the stuff inside" `s`.

1. the **outer** step: `craves = √s`. its derivative with respect to s is `1 / (2√s)`.
2. the **inner** step: `s = t² + 1/2`. its derivative with respect to t is `2t`.
3. multiply: `d craves / d t = 1 / (2√s) × 2t`, then put `s = t² + 1/2` back in.

it is the same chain as before, found by spotting the stuff inside. you land on exactly the same answer.

![finding the chain by parentheses](../figures/fig_ml5_parentheses.svg)

▶ video: [9:20](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=560s) (relationships are rarely obvious), [10:01](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=601s) (put things in parentheses), [10:42](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=642s) (apply the chain rule) and [11:02](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=662s) (plug in and cancel the twos) and [11:22](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=682s) (same result as before)

## 5. a loss function: the example that matters for machine learning

the last example is the one the video notes is commonly used in machine learning. it uses the **residual sum of squares**, a common **loss function** (the same idea as the "cost" in [note 04](04_gradient_descent.md): add up squared gaps between prediction and truth). the video jokes that if this makes no sense, imagine it said "now let's look at one last example".

the setup: one person with an observed weight and an observed height. we fit a line `height = intercept + 1 × weight`. to keep it simple, the slope is fixed at 1, and the only thing we can change is the **intercept** (sliding the line up or down).

- the **predicted height** comes from the line.
- the **residual** is the observed height minus the predicted height: how far the line misses.
- the **squared residual** is the residual times itself. the best line makes this as small as possible.

three things depend on each other in a chain: **intercept, then residual, then squared residual.** to find the intercept that minimises the squared residual, we find the derivative of the squared residual with respect to the intercept, and look for where it equals zero. the video's reason: for a curve like `y = residual²`, the slope is zero at the lowest point. the intuition: at the very bottom of a valley the ground is flat, so the tangent line is level. before the bottom the slope points downhill, after it uphill, so zero marks the turning point.

the chain rule gives it, because the residual links the intercept to the squared residual:

> `d squared / d intercept  =  d squared / d residual  ×  d residual / d intercept`

- the power rule: `d squared / d residual = 2 × residual`.
- the residual is `observed − (intercept + 1 × weight)`, so as the intercept goes up by 1 the residual goes **down** by 1: `d residual / d intercept = −1`.

so the derivative is `2 × residual × (−1)`.

![intercept, residual, squared residual](../figures/fig_ml5_residual_chain.svg)

the figure uses **my own numbers**, since the video's are not in its transcript: observed weight 2, observed height 3. then `residual = 3 − (intercept + 2) = 1 − intercept`, and the derivative is `2 × (1 − intercept) × (−1) = 2 × intercept − 2`. setting it to zero gives **intercept = 1**, the same answer the video reaches. in the right-hand graph, at intercept 0 the slope is −2 (still downhill, keep going right), and at intercept 1 the slope is 0 (the bottom).

the video then shows it again in the jammed form: `squared residual = (observed − intercept − 1 × weight)²`. parentheses, stuff inside, outer step `2 × stuff`, inner step `−1`, so the derivative is `2 × (observed − intercept − weight) × (−1)`, the same as before.

▶ video: [11:30](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=690s) (the residual sum of squares), [12:01](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=721s) (the line with only the intercept free), [12:22](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=742s) (the residual), [13:01](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=781s) (the squared residual), [13:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=820s) (find where the derivative is zero), [14:02](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=842s) (apply the chain rule), [15:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=940s) (the jammed form), [17:21](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=1041s) (set it to zero) and [17:43](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=1063s) (intercept = 1)

## 6. why this matters for neural networks

this section is my addition, not from the video, but it is the reason this video is in the reading list.

in note 04 the learning step needs the **gradient** of the cost: how much the cost changes if you nudge each weight. a weight does not touch the cost directly. it affects a weighted sum, which feeds an activation (both defined in [note 03](03_what_is_a_neural_network.md)), which feeds the next layer, and so on until the cost at the end. that is a **chain**.

![the chain rule inside a network](../figures/fig_ml5_chain_in_network.svg)

each arrow has a derivative, and the chain rule says to multiply them. a longer chain only means more factors. a real network has many layers and thousands of weights, and the next video, **backpropagation**, is the bookkeeping that does this multiplication for every weight in a smart order, so that nothing is computed twice. if the chain rule makes sense, backpropagation is mostly organisation.

---

## key terms

| term | meaning |
|---|---|
| derivative | how fast one quantity changes when another changes. the slope of the tangent line on a graph |
| tangent line | the straight line that touches a curve at one point, pointing along it |
| power rule | the derivative of x² is 2x. in general, multiply by the power and lower the power by one |
| chain rule | if A drives B and B drives C, then (change in C per A) = (change in C per B) × (change in B per A) |
| the stuff inside | the part you put in parentheses to see the chain in a jammed formula |
| residual | observed value minus predicted value |
| loss function | a number saying how badly a model fits. residual sum of squares is one |
| intercept | where a line crosses the vertical axis. sliding the line up or down changes it |

## summary

- a derivative is a slope: how fast something changes per unit change in another.
- the **chain rule**: when one quantity drives another through a middle quantity, **multiply the two rates.**
- weight to height has slope 2, height to shoe size has slope 1/4, so weight to shoe size has slope 2 × 1/4 = 1/2.
- when the formula comes jammed together, put the inner part in parentheses, call it "the stuff inside", and treat it as the middle quantity.
- minimising a loss means finding where its derivative is zero, and the chain rule finds that derivative (intercept to residual to squared residual).
- you can test any derivative by nudging the input and watching the output.
- a neural network's cost sits at the end of a long chain of such steps. this is what backpropagation exploits.

## check yourself

try each question before reading the answer.

1. a changes b with slope 3, and b changes c with slope 5. if a goes up by 1, how much does c go up?
   *3 × 5 = 15.*
2. use the parentheses trick to differentiate `(3x + 1)²` with respect to x. then evaluate it at x = 1.
   *stuff inside s = 3x + 1. outer: `s²` gives `2s`. inner: `3x + 1` gives `3`. multiply: `2s × 3 = 6(3x + 1)`. at x = 1 that is 6 × 4 = 24.*
3. a line `height = intercept + 1 × weight` is fitted to one person with observed weight 2 and observed height 5. find the intercept that minimises the squared residual.
   *residual = 5 − (intercept + 2) = 3 − intercept. derivative of the squared residual = 2 × (3 − intercept) × (−1). set it to zero: intercept = 3.*
4. for the hunger example `craves = √(t² + 1/2)`, the answer is `t / √(t² + 1/2)`. what is the slope at t = 2?
   *2 / √(4 + 0.5) = 2 / √4.5 = 2 / 2.1213 = about 0.943.*
5. why does a weight in the first layer of a network need the chain rule to find its effect on the cost?
   *it does not affect the cost directly. it changes a weighted sum, then an activation, then later layers, and finally the cost. the effect on the cost is the product of the effect at each link.*

next in the reading list: [backpropagation](../reading_list.md), which uses the chain rule over a whole network. the optional "backpropagation calculus" video after it works through the same idea with formulas.
