# 05. the chain rule

**one line:** when A drives B and B drives C, the rate at which C changes with A is the rate for A to B times the rate for B to C.

part of the [reading list](../reading_list.md), stage 1 (optional video, but backpropagation is this rule used repeatedly). video: [StatQuest, the chain rule clearly explained](https://www.youtube.com/watch?v=wl1myxrtQHQ) (18 min). previous: [04, gradient descent](04_gradient_descent.md).

---

## the problem first

in note 04 we needed, for every weight, "if i nudge this weight a bit, how much does the cost change?" but a weight does not touch the cost directly. it changes a weighted sum, which changes an activation, which changes the next layer, and so on until the cost at the end. a long chain.

how do you get the rate of change through a whole chain? you do not redo calculus on the giant formula. you find the rate of each link and **multiply**. that is the chain rule.

**analogy: exchange rates.** 1 euro buys 2 dollars. 1 dollar buys 4 pounds. so 1 euro buys 2 × 4 = 8 pounds. you did not need a euro-to-pound rate. you multiplied the rates along the chain. (the exchange-rate picture is mine, not the video's.)

## first, what is a derivative?

a **derivative** answers "how fast does one thing change when another changes?". on a graph it is the **slope of the tangent line**, the straight line that just touches the curve at one point.

the video's setup: awesomeness = likes². (the point likes = 1.5 below is my pick.) how fast is awesomeness changing there?

the **power rule** gives it without drawing: for `x²`, multiply by the power and lower the power by one. `x²` becomes `2x`. at 1.5 the slope is 3.

![the derivative as a tangent slope](../figures/fig_ml5_power_rule.svg)

notation: `d awesomeness / d likes` reads "how much awesomeness changes per unit change in likes".

## the simplest chain: lines

two straight-line relationships:

- weight predicts height: slope 2, so `height = 2 × weight`.
- height predicts shoe size: slope 1/4, so `shoe size = 1/4 × height`.

question: **if weight goes up by 1, how much does shoe size go up?**

1. weight up 1 makes height up 2.
2. height up 2 makes shoe size up 2 × 1/4 = 1/2.

the slopes multiplied: `2 × 1/4 = 1/2`.

![the two slopes multiply](../figures/fig_ml5_two_lines.svg)

> `d shoe / d weight = d shoe / d height × d height / d weight`

that is the chain rule. it works because height is the **link** between weight and shoe size.

**why multiply and not add?** because each link scales the change coming out of the previous link. a change of 1 becomes 2 after link one. link two then scales that 2 by 1/4. scaling a scaled value is multiplication. if you added, the units would not even match.

## a curved chain, where slopes change

lines have one slope everywhere, so that was easy. curves have a different slope at each point. the video's second example: hunger depends on time since the last snack, craving depends on hunger.

| link | equation | derivative |
|---|---|---|
| time to hunger | `hunger = t² + 1/2` | `d hunger / d t = 2t` |
| hunger to craving | `craves = √hunger` | `d craves / d hunger = 1 / (2√hunger)` |

two small gaps. √ is a power of 1/2, so the same power rule works: multiply by 1/2, lower the power by 1, giving `1/2 × hunger^(-1/2) = 1/(2√hunger)` (take it on trust). and the `+1/2` never changes as t changes, so it adds nothing to the derivative. (the video calls the hunger curve "exponential with intercept one half", but the equation it actually uses is the square plus a half.)

chain rule: `d craves / d t = 1/(2√hunger) × 2t = 2t / (2√hunger) = t / √hunger`.

![the chain rule on the hunger example](../figures/fig_ml5_hunger_chain.svg)

**check it with numbers at t = 1.** hunger = 1.5. `d hunger / d t = 2`. `d craves / d hunger = 1/(2√1.5) = 0.4082`. product = **0.8165**. now brute force: nudge t from 1 to 1.001 and watch craving. it moves 0.000817, which is 0.817 per unit of t. same answer. **you can always test a derivative by nudging**, and we do exactly that in the code below.

```c
// 05_chain_rule_check.c  (full file: notes/code/05_chain_rule_check.c)
#include <stdio.h>
#include <math.h>

static double hunger_of(double t) { return t * t + 0.5; }
static double craves_of(double h) { return sqrt(h); }
// both steps jammed together: this is what you usually get handed
static double craves_from_time(double t) { return craves_of(hunger_of(t)); }

int main(void) {
    double t = 1.0;
    double h = hunger_of(t);                     // 1.5

    double dh_dt = 2.0 * t;                      // derivative of the first link
    double dc_dh = 1.0 / (2.0 * sqrt(h));        // derivative of the second link
    double chain = dc_dh * dh_dt;                // chain rule: multiply the rates

    // brute force check: nudge the input, see how much the output moves per unit
    double nudge = 0.001;
    double brute = (craves_from_time(t + nudge) - craves_from_time(t)) / nudge;

    printf("chain rule  = %.4f\n", chain);       // 0.8165
    printf("nudge check = %.4f\n", brute);       // 0.8166 (tiny error from the finite nudge)
    return 0;
}
```

i compiled and ran the full file: chain rule 0.8165, nudge check 0.8166, closed form `t / √(t² + 1/2)` 0.8165.

## when the equations come jammed together

usually nobody hands you two tidy equations. you get `craves = √(t² + 1/2)`. where is the chain?

the video's trick: **put "the stuff inside" in parentheses.** call it `s = t² + 1/2`.

1. outer link: `craves = √s`, derivative `1/(2√s)`.
2. inner link: `s = t² + 1/2`, derivative `2t`.
3. multiply, then put `s` back in.

same answer as before, found by spotting the parentheses.

![finding the chain by parentheses](../figures/fig_ml5_parentheses.svg)

## the loss example (the one that matters for ML)

the video's last example. the loss is the **residual sum of squares**, the same idea as note 04's cost (squared gaps between prediction and truth).

setup: one person with an observed weight and height. fit `height = intercept + 1 × weight`. keep it simple: the slope is fixed at 1, and the only knob is the **intercept** (slide the line up or down, start value at weight 0).

- **residual** = observed height - predicted height. how far the line misses.
- **squared residual** = residual × residual. we want this small.

three things in a chain: **intercept → residual → squared residual.** to find the intercept that minimises the squared residual, find where its derivative is zero. why zero: at the very bottom of a valley the ground is flat, the tangent is level. before the bottom the slope is downhill, after it uphill, so zero is the turning point.

chain rule:

> `d squared / d intercept = d squared / d residual × d residual / d intercept`

- `d squared / d residual = 2 × residual` (power rule).
- residual = observed - (intercept + weight). intercept up by 1 makes the residual down by 1. so `d residual / d intercept = -1`.
- product: `2 × residual × (-1)`.

![intercept, residual, squared residual](../figures/fig_ml5_residual_chain.svg)

my numbers (the video's are not in its transcript): observed weight 2, observed height 3. residual = 3 - (intercept + 2) = 1 - intercept. derivative = `2 × (1 - intercept) × (-1) = 2 × intercept - 2`. zero at **intercept = 1**, which is the video's answer too. at intercept 0 the slope is -2 (downhill, keep going right). at intercept 1 it is 0, the bottom. the code prints these slopes for intercepts 0, 1, 2: `-2, 0, +2` (the middle one may print as `-0`, same thing).

the jammed version: `squared = (observed - intercept - weight)²`. stuff inside, outer step `2 × stuff`, inner step `-1`, derivative `2 × (observed - intercept - weight) × (-1)`. same thing.

## why this is the engine of neural network training (my addition)

![the chain rule inside a network](../figures/fig_ml5_chain_in_network.svg)

a weight reaches the cost through: weighted sum, activation, later layers, cost. each arrow has a derivative, multiply them. a longer chain just means more factors. the next note (backpropagation) is the bookkeeping that multiplies these for all 13,002 weights without redoing shared work.

## here is where most people go wrong:

- **adding instead of multiplying the rates.** fix: ask what each link does to a change of 1.
- **forgetting the inner derivative.** differentiating `√(t² + 1/2)` as just `1/(2√(...))` and stopping. the `× 2t` is the inner link. fix: always find the stuff inside and its derivative.
- **a wrong sign on the inner link.** the residual goes *down* when the intercept goes up, so the inner derivative is -1, not +1.
- **thinking a zero slope always means a minimum.** it can also be a maximum or a flat spot. for a squared residual it is the minimum because the curve is a bowl.
- **trusting algebra blindly.** fix: nudge the input and check, as in the code.

## recap

- a derivative is a slope: how fast one thing changes per unit change in another.
- chain rule: rates along a chain multiply.
- jammed formula: put the inside in parentheses, find outer and inner links.
- minimising a loss = find where its derivative is zero.
- a network's cost sits at the end of a long chain, so this rule is the core of training.

## test yourself

1. a drives b with slope 3, b drives c with slope 5. if a goes up 1, how much does c go up?
   <details><summary>answer</summary>3 × 5 = 15.</details>
2. differentiate `(3x + 1)²` using the stuff-inside trick, and evaluate at x = 1.
   <details><summary>answer</summary>stuff = 3x+1. outer: `2 × stuff`. inner: 3. so `6(3x+1)`. at x = 1 that is 6 × 4 = 24.</details>
3. observed weight 2, observed height 5, slope fixed at 1. which intercept minimises the squared residual?
   <details><summary>answer</summary>residual = 5 - (intercept + 2) = 3 - intercept. derivative = 2(3 - intercept)(-1) = 0, so intercept = 3.</details>

## watch and read

videos first:
- this note's video: [StatQuest, the chain rule](https://www.youtube.com/watch?v=wl1myxrtQHQ).
- the one after it on your list does it for a whole network: [3Blue1Brown, backpropagation calculus](https://www.youtube.com/watch?v=tIeHLnjs5U8).

articles: Chris Olah, "Calculus on Computational Graphs: Backpropagation" (colah.github.io) is a clean visual treatment of exactly this idea.

**jump to the moment in the video:** [derivative review 0:41](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=41s) · [power rule 1:21](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=81s) · [weight, height, shoe size 2:00](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=120s) · [the essence 6:01](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=361s) · [hunger example 6:28](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=388s) · [plug in, cancel the twos 8:46](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=526s) · [parentheses trick 10:01](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=601s) · [loss example 11:30](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=690s) · [derivative zero 13:40](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=820s) · [intercept = 1 17:43](https://www.youtube.com/watch?v=wl1myxrtQHQ&t=1063s)

next: [06, backpropagation](06_backpropagation.md).
