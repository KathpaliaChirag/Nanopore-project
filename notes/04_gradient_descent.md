# 04. gradient descent: how a network learns

**one line:** to train a network, measure how wrong it is with one number (the cost), then repeatedly nudge every weight a little in whichever direction lowers that number.

part of the [reading list](../reading_list.md), stage 1. video: [3Blue1Brown, gradient descent, how neural networks learn](https://www.youtube.com/watch?v=IHZwWFHWa-w) (20 min). previous: [03, what a neural network is](03_what_is_a_neural_network.md).

---

## the problem first

after note 03 you have a network with 13,002 knobs (weights and biases). set them randomly and it is garbage. set them well and it reads digits. nobody can set 13,002 numbers by hand, so we need a way to **find good values automatically from examples**.

the naive way: try random settings and keep the best. why that dies: 13,002 knobs means a search space with 13,002 dimensions. random guessing there is hopeless.

the better idea is the same one a hiker lost in fog uses. you cannot see the valley, but you can feel the slope under your feet. so step downhill, feel again, step again. you do not need a map, only a local slope.

to do that we need two things: a **height** (a number that says how bad the current knobs are), and a **slope** (which way is down). the height is the cost. the slope is the gradient.

## step 1: one number that says how bad the network is: the cost

feed the network a picture of a 3. you want the 10 outputs to be `0,0,0,1,0,0,0,0,0,0`. a random network gives a mess. for each output neuron:

1. gap = (what it output) - (what we wanted)
2. square it. squaring makes every gap positive, and makes big gaps count extra. (my note: the video only says "square".)
3. add the 10 squares up. that is the **cost of this example**.

![cost of one example](../figures/fig_ml4_cost_one_example.svg)

left, a random network: squares 0.20, 0.01, 0.38, 0.49, 0.00, 0.64, 0.04, 0.30, 0.01, 0.14 add up to **2.21**. right, a trained network: 0.94 on the right digit, near zero elsewhere, cost about **0.011**. (my illustration numbers.)

small cost = confidently right. big cost = wrong or unsure. now average the cost over all tens of thousands of training images. one number, "how lousy is this network overall".

## step 2: the cost is a function of the knobs

here is the mental shift that makes everything work. we now have three functions stacked:

![three stacked functions](../figures/fig_ml4_three_functions.svg)

| function | in | out |
|---|---|---|
| the network | 784 pixel values | 10 numbers |
| the **cost function** | the 13,002 weights and biases | **1 number** |
| the **gradient** of the cost | the 13,002 weights and biases | **13,002 numbers**: how to nudge each one |

for the cost function the training images are fixed, they just shape the function. the **inputs are the knobs**. so "train the network" became "find the knob values that make this function's output small". a minimisation problem. that is the video's "it is a calculus exercise".

## step 3: walking downhill with one knob

13,002 inputs is impossible to picture, so shrink to one knob. the curve is cost against that one weight.

**slope** = how steeply the curve rises as you go right.
- slope positive: the cost rises to the right, so move **left**.
- slope negative: the cost falls to the right, so move **right**.

repeat. a ball rolling down a hill.

![gradient descent in one dimension](../figures/fig_ml4_descent_1d.svg)

two things to see in that picture.

**the steps shrink on their own.** make each step proportional to the slope. near the bottom the curve flattens, the slope shrinks, so the steps shrink and you do not overshoot. why proportional and not a fixed step: a fixed step would bounce back and forth across the valley forever. (the usual name for the proportion is "learning rate". the video does not use it, i do.)

**you might not reach the lowest valley.** start A rolls into the shallow valley (cost -0.52). start B rolls into the deeper one (cost -1.51). where you land depends on where you started. each valley is a **local minimum**: lower than everything right next to it, maybe not lowest overall.

**worked example by hand.** cost = x², slope = 2x. each step is a quarter of the slope. start x = 4:

| lap | x | slope | step | next x |
|---|---|---|---|---|
| 1 | 4 | 8 | 2 | 2 |
| 2 | 2 | 4 | 1 | 1 |
| 3 | 1 | 2 | 0.5 | 0.5 |
| 4 | 0.5 | 1 | 0.25 | 0.25 |

each step is half the last, x creeps to 0 (the bottom).

```c
// 04_gradient_descent.c  (full file: notes/code/04_gradient_descent.c)
#include <stdio.h>

int main(void) {
    double x = 4.0;                    // start somewhere
    double step_fraction = 0.25;       // each step = a quarter of the slope
    for (int lap = 1; lap <= 4; lap++) {
        double slope = 2.0 * x;        // slope of cost(x) = x*x
        double step = step_fraction * slope;
        x = x - step;                  // minus: move AGAINST the slope, i.e. downhill
        printf("lap %d: step %.2f -> x = %.2f\n", lap, step, x);
    }
    return 0;                          // prints x = 2.00, 1.00, 0.50, 0.25
}
```

i ran the full file. it prints exactly the table above, and also shows two starts ending in two valleys on the curve from the figure: start 2.2 ends at x = 1.32 (cost -0.52), start -0.6 ends at x = -1.49 (cost -1.51).

## step 4: two knobs, then 13,002: the gradient

with two knobs, the cost is the height of a landscape over a flat map. "left or right" is not enough. you ask: **on the map, which direction is steepest downhill?**

calculus has an answer. the **gradient** at a point is an arrow pointing **steepest uphill**. its length says how steep. flip it (the **negative gradient**) and it points the fastest way down. with one knob, the gradient is just the slope, so "step against the slope" is "step along the negative gradient". you do not have to compute it by hand yet. all that matters now is that it can be computed.

![a landscape with two weights](../figures/fig_ml4_landscape_2d.svg)

blue = low cost, red = high. the walk follows the arrow at each step and ends in the right valley. the deeper valley on the left is never found, the same trap as before.

**nothing changes for 13,002 knobs.** stack all the weights and biases into one long column. the negative gradient is another column of the same length: for every single knob, nudge it up or down, by this much. the cost is an average over all training data, so lowering it improves the network on all of them.

![the learning loop](../figures/fig_ml4_learning_loop.svg)

the video's one-sentence meaning of "a network learns": **it minimises a cost function.**

**why a gradient and not "try each knob". (my addition, systems view.)** to learn the effect of knob #1 you would nudge it and re-evaluate the cost over all the data. that is one full evaluation per knob, so about 13,002 evaluations per step. the gradient hands you all 13,002 effects at once. how it is computed that cheaply is the next-next note (backpropagation). for now, trust that it is a black box that returns the arrow.

**why the activations must be smooth.** descent needs small changes in a knob to cause small changes in the cost, otherwise there is no slope to follow. that is why neurons hold a continuous number from 0 to 1 and not just on/off. (the video says this at 10:04.)

## the gradient also says what matters most

each component of the negative gradient tells you two things: the **sign** (nudge this knob up or down) and the **size** (how much that nudge matters). some connections matter far more than others for the training data.

the video's tiny example: a two-input function with gradient `(3, 1)`. read it as "steepest uphill is along (3, 1)", or equally "changing the first input has 3 times the effect of changing the second".

![reading the gradient](../figures/fig_ml4_gradient_meaning.svg)

so the gradient is also a list of "bang for your buck". tall bars = the big levers.

## how good does it get, and what did it actually learn?

random start, descent many times, then test on unseen images. the 16+16 network gets about **96%**. after a few tweaks about **98%**. decent, given nobody told it what to look for.

![accuracy, weights and noise](../figures/fig_ml4_behaviour.svg)

the hope from note 03 was edges, then loops, then digits. **the video says: not at all.** the weights into a layer-2 neuron, drawn as pictures, look almost random with loose patterns. it found a decent local minimum that classifies well without the hoped-for structure.

and the test that drives it home: feed it pure random noise. it confidently says "5", as sure as for a real 5. why: its whole world is clean centred digits, and the cost never rewarded it for ever saying "i am not sure". so it recognises digits but has no idea how to draw one. the layered edges-and-loops story was a starting point, this is 1980s-90s technology, and the more you look inside, the less intelligent it seems.

## can it just memorise? (the interview clip)

the video ends with a clip from Lisha Li (the transcript spells it "Leisha Lee"), who describes research on image networks. the papers are not named in the video.

- **shuffle the labels** so they have no connection to the images. the test accuracy can only be guessing. but the training accuracy reaches the same level as with real labels. the network has millions of weights, enough to **memorise**.
- a follow-up: with shuffled labels the training progress is slow, almost a straight line. with real labels it gets there fast. so structure makes things easier to find.
- an older paper: the local minima such networks land in tend to be of about equal quality.

![memorising versus learning](../figures/fig_ml4_memorise.svg)

(schematic of the shapes described, not real data. the speaker says the curve "went down", probably meaning error, she does not say which.)

takeaway: a low cost on training data alone does not prove the network learned real structure. that is note 01's lesson again.

## here is where most people go wrong:

- **thinking descent finds the best answer.** it finds *a* valley, which depends on the start. fix: expect local minima.
- **mixing up the gradient and the negative gradient.** the gradient points uphill. you walk along the negative one. fix: descent = minus.
- **thinking the network found edges and loops.** that was the hope, not the result.
- **thinking the cost is one example's error.** it is the average over all training data, as a function of the knobs.
- **confusing the cost's inputs.** for the cost, the inputs are the weights, not the pixels.
- **"low training cost, so it understands".** it may be memorising. fix: grade on testing data.

## recap

- cost = average squared gap between outputs and wanted outputs. one number.
- it is a function of the 13,002 knobs. training = minimise it.
- walk downhill: negative gradient, small step, repeat.
- the gradient also ranks which knobs matter most.
- you land in a local minimum, and the network may be confidently wrong on strange inputs.

## test yourself

1. a network has 3 outputs. the wanted output is `(0, 1, 0)`, it gave `(0.2, 0.6, 0.4)`. what is the cost?
   <details><summary>answer</summary>0.04 + 0.16 + 0.16 = 0.36.</details>
2. cost = x², you are at x = 3, each step is a quarter of the slope (slope = 2x). where are you after one step?
   <details><summary>answer</summary>slope 6, step 1.5, so x = 1.5.</details>
3. the negative gradient of three knobs is `(+4, -1, +0.1)`. what does it say?
   <details><summary>answer</summary>first knob: increase it, and it matters most. second: decrease it a bit. third: barely matters.</details>

## watch and read

videos first:
- this note's video: [3Blue1Brown, gradient descent](https://www.youtube.com/watch?v=IHZwWFHWa-w).
- StatQuest, "Gradient Descent, Step-by-Step" is a good slow companion (search the title, i am not sure of the exact link, verify).

articles: [Neural Networks and Deep Learning, chapter 1](http://neuralnetworksanddeeplearning.com/chap1.html), the part on learning with gradient descent.

**jump to the moment in the video:** [two goals 0:10](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=10s) · [random start, define a cost 3:22](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=202s) · [squares and average 3:52](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=232s) · [cost sits on the network 4:50](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=290s) · [one-input descent 5:21](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=321s) · [many valleys 6:28](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=388s) · [two inputs, gradient 6:59](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=419s) · [13,000 dims 8:37](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=517s) · [why smooth 10:04](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=604s) · [what matters most 10:45](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=645s) · [96% 13:22](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=802s) · [not edges 14:21](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=861s) · [random image 15:10](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=910s) · [interview 17:41](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1061s)

## why this matters for your project (my addition)

this note is all about training. once it finishes, the 13,002 numbers are frozen and using the network is just the forward pass from note 03. that is inference, which is your MTP 2 setting: a mixture-of-experts model has a huge pile of frozen trained weights, and the question is which ones to have in fast memory when.

next: [05, the chain rule](05_chain_rule.md).
