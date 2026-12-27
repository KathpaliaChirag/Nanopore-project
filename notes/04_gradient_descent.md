# 04. gradient descent: how a network learns

**after this note you can:** say what a cost function is and compute one by hand, explain what "the network learns" means in one sentence, describe gradient descent as "step downhill, repeat", read a gradient as both a direction and a list of "what matters most", and say what a trained network does and does not understand.

**you need:** [03, what a neural network is](03_what_is_a_neural_network.md) (weights, biases, the 784-16-16-10 network). the idea of a **slope** helps: how steeply a curve rises as you move right. section 4 explains it from scratch.

**video this note follows:** [Gradient descent, how neural networks learn](https://www.youtube.com/watch?v=IHZwWFHWa-w) (3Blue1Brown, 21 min). each section ends with a link to the matching moment. the diagrams, and the numbers in them, are my own, built on the video's example.

part of the [reading list](../reading_list.md), stage 1. the last video showed what a network **is**. this one shows how its 13,002 numbers get **chosen**. the next one (backpropagation) shows how the key step is computed fast.

---

## 1. the problem: 13,002 knobs and no idea how to set them

the network from the last note has 784 + 16 + 16 + 10 neurons. it has **13,002 weights and biases** (the video says "about 13,000"). the count: 784 × 16 + 16 × 16 + 16 × 10 = 12,960 weights, plus 16 + 16 + 10 = 42 biases. together these numbers decide exactly what the network does. a good setting reads digits well. a bad setting is nonsense.

nobody sets them by hand. instead we want an algorithm that:

1. is shown a lot of **training data**: images of handwritten digits, each with a **label** saying which digit it is,
2. adjusts the 13,002 numbers so the network does better on that data,
3. and hopefully keeps doing well on images it has never seen. we check that with **testing data** that was held back, the same idea as in [01, what machine learning is](01_what_is_machine_learning.md).

the video uses the standard collection for this, the MNIST database: tens of thousands of labelled handwritten digits.

the video's promise for the whole topic: learning sounds like sci-fi, but once you see it, it is "a lot less like some crazy sci-fi premise, and a lot more like a calculus exercise". it comes down to **finding the minimum of a function.**

▶ video: [0:10](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=10s) (the two goals), [1:15](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=75s) (the 13,000 numbers), [1:53](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=113s) (training data), [2:21](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=141s) (testing on unseen images), [2:35](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=155s) (MNIST) and [2:53](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=173s) (a calculus exercise)

## 2. start random, then measure how bad it is: the cost

step one is to set every weight and bias to a **random** number. unsurprisingly, this network is awful. feed it a picture of a 3 and the 10 output neurons come out as a mess.

we need to tell the computer *how* awful, with one number. the video's recipe:

1. for one training image, we know what the output should be: **1** for the neuron of the right digit, **0** for the other nine.
2. for each of the 10 output neurons, take (what it output − what we wanted), and **square** it. *(my note: squaring makes every gap positive, and makes big gaps count much more than small ones. the video only says to square.)*
3. add the 10 squares up. this is the **cost of that one example.**

![cost of one example](../figures/fig_ml4_cost_one_example.svg)

read the left panel number by number. for the "3" neuron the network output 0.30 but we wanted 1, so the gap is 0.70 and its square is 0.49. for the "5" neuron it output 0.80 but we wanted 0, so the square is 0.64. all ten squares (0.20 + 0.01 + 0.38 + 0.49 + 0.00 + 0.64 + 0.04 + 0.30 + 0.01 + 0.14) add up to **2.21**.

the right panel is a trained network: 0.94 for the 3 and near 0 for everything else. its squares are tiny (shown to three decimals), and they add up to about **0.011**.

so the cost is **small when the network is confidently right, and large when it is wrong or unsure.** the video says exactly this.

the cost of one image is not enough. take the **average** of the cost over all tens of thousands of training images. this single number measures how lousy the network is overall. (the numbers in the figure are my own illustration, not from the video.)

▶ video: [3:22](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=202s) (random start), [3:37](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=217s) (define a cost), [3:52](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=232s) (squares) and [4:19](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=259s) (average over all examples)

## 3. three functions, stacked

a **function** is a box that turns inputs into outputs. the video points out there are now three, each built on the one before:

| function | takes in | gives out |
|---|---|---|
| the **network** | 784 pixel values | 10 numbers (the guess) |
| the **cost function** | the 13,002 weights and biases | **1 number**: how bad those are, averaged over all the training data |
| the **gradient** of the cost | the 13,002 weights and biases | **13,002 numbers**: which nudge to each one lowers the cost fastest |

![three stacked functions](../figures/fig_ml4_three_functions.svg)

here is the important shift. for the network, the **pixels** are the inputs and the weights are fixed inside. for the cost function, the **weights and biases** are the inputs. the training images are fixed, and they only decide what the cost function looks like. so now "find good weights" becomes a clean question: **which inputs make this cost function's output as small as possible?**

the gradient is the third function. the next sections explain it.

▶ video: [4:50](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=290s) (the cost function sits on top of the network) and [12:20](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=740s) (the video's own zoom-out, listing all three)

## 4. finding a minimum, first with one number

telling the computer "you are bad, here is the cost" does not help by itself. we need to tell it **how to change** the numbers.

13,002 inputs are impossible to picture, so the video shrinks the problem: a function with **one input number and one output number**, drawn as a curve. the input is one weight, the output is the cost. we want the input that makes the curve as low as possible.

calculus students can sometimes find the minimum with algebra, but that does not work for a monster like the network's cost. a more flexible way: **start anywhere, and walk downhill.**

what "downhill" means here uses the **slope** at your current position: how steeply the curve is rising or falling there.

- slope **positive** (the curve rises to the right): the downhill way is **left**, so shift the input a little left.
- slope **negative** (the curve falls to the right): the downhill way is **right**, so shift the input a little right.

repeat: look at the new slope, step the right way, again. picture a ball rolling down a hill.

![gradient descent in one dimension](../figures/fig_ml4_descent_1d.svg)

the picture shows two lessons the video makes.

**the steps shrink on their own.** if every step is proportional to the slope, then as the curve flattens near the bottom, the steps get smaller, so you do not overshoot. (*the video does not name the proportion. the usual name is the "learning rate". that name is mine, not the video's.*) a tiny worked example: for the curve `cost = x²`, the slope at x is `2x`. let each step be a quarter of the slope. start at x = 4:

| lap | x now | slope | step (¼ of slope) | x next |
|---|---|---|---|---|
| 1 | 4 | 8 | 2 | 2 |
| 2 | 2 | 4 | 1 | 1 |
| 3 | 1 | 2 | 0.5 | 0.5 |
| 4 | 0.5 | 1 | 0.25 | 0.25 |

each step is half the last one, and x creeps toward 0, which is the bottom of the curve.

**you may not find the lowest valley.** the curve above has two valleys. start A rolls into the shallow one (cost −0.52). start B rolls into the deeper one (cost −1.51). which one you end in depends on where you started, and nothing guarantees you reach the lowest of all. the video says the same will be true for the network. each valley is called a **local minimum**: a spot lower than everything right next to it, but maybe not the lowest anywhere.

▶ video: [5:21](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=321s) (shrink to one input), [5:36](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=336s) (algebra is not always feasible), [6:00](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=360s) (use the slope), [6:21](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=381s) (ball rolling), [6:28](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=388s) (many valleys) and [6:43](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=403s) (steps proportional to the slope)

## 5. two inputs: the gradient

now two input numbers (two weights) and one output (the cost). picture the two inputs as a flat map, and the cost as the **height** of the ground above each spot. the cost function is a landscape.

a single slope is no longer enough. standing on a hill, "which way is left or right" is not the question. the question is: **in which direction on the map should i step so that I go downhill fastest?**

calculus has a name for the answer. the **gradient** of a function, at a point, is an arrow that points in the direction of **steepest uphill.** two facts, both from the video:

- the **negative** of the gradient (flip the arrow) points the way that lowers the function **fastest**,
- the **length** of the arrow says **how steep** the steepest slope is.

you do not need to know how to calculate it by hand. the video's words: all that matters right now is that a way exists to compute this arrow. with one input, the gradient is just the slope, and "step opposite to the slope" from section 4 is "step along the negative gradient". so the algorithm is:

> compute the negative gradient, take a **small step** that way, repeat.

![a landscape with two weights](../figures/fig_ml4_landscape_2d.svg)

in the picture, colour shows the cost (blue low, red high). the walk starts at the orange ball, follows the negative gradient at every step, and ends in the right-hand valley. the deeper valley on the left is never found, the same trap as with one input.

▶ video: [6:59](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=419s) (two inputs, one output), [7:31](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=451s) (the gradient is steepest ascent), [7:40](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=460s) (negative gradient, steepest descent) and [8:01](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=481s) (all you need is that it exists)

## 6. 13,002 inputs: the same thing, and what "learning" means

nothing about the idea changes when the map has 13,002 directions instead of 2 ("dimensions" just means how many numbers you are free to change).

list all 13,002 weights and biases as one giant column of numbers (a vector, as in [note 02](02_matrix_as_a_transformation.md)). the negative gradient is another column of the same length. it says, for every single number, whether to nudge it up or down, and by how much, to lower the cost fastest. the cost is an average over all the training data, so lowering it improves the network on all those images at once.

so the whole learning algorithm is a loop (the numbers 1 to 4 are in the figure):

![the learning loop](../figures/fig_ml4_learning_loop.svg)

repeating "nudge by a multiple of the negative gradient" is called **gradient descent.** it **converges** (settles down) toward a local minimum of the cost.

the one-sentence meaning of **a network learning**, straight from the video: **it is just minimising a cost function.**

two more things from this part of the video:

- **step 3 of the loop is the hard part.** the method that computes the gradient efficiently is called **backpropagation**, and it is the topic of the next video. for now, treat it as a black box that returns the arrow.
- **the cost must change smoothly.** to find a minimum by taking little steps, the cost has to change gradually as the numbers change. that is why artificial neurons hold a continuous range of values, rather than being simply on or off like the video's description of biological neurons.

▶ video: [8:37](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=517s) (the column vector of all the numbers), [9:30](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=570s) (backpropagation, next video), [10:04](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=604s) (why activations are continuous) and [10:24](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=624s) (the name "gradient descent")

## 7. a second way to read the gradient: what matters most

the video offers a non-spatial way to think about the 13,002-number gradient, because "a direction in 13,002 dimensions" is hard to picture.

each number in the negative gradient tells you two things:

- its **sign**: should this weight be nudged up or down?
- its **size**: how much does this nudge matter, compared to the others?

some connections in the network matter far more than others for the training data. so the gradient doubles as a **list of importance**: it shows which changes give "the most bang for your buck".

the video's small example: if a two-input function has gradient **(3, 1)** at some point, you can read that as "the steepest uphill direction is along (3, 1)", or equally as "changing the first input has **3 times** the effect of changing the second, near this spot."

![reading the gradient](../figures/fig_ml4_gradient_meaning.svg)

in the right panel, long bars are the big levers and short bars barely matter. the 12 bars are made-up values, to show the idea.

▶ video: [10:45](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=645s) (sign and size of each component), [11:24](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=684s) (relative importance) and [11:42](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=702s) (the (3, 1) example)

## 8. so how good is the trained network?

start random, run gradient descent many times, then test on images the network has never seen. the video's 16 + 16 network gets about **96%** right. with a few tweaks to the hidden layers, you can reach about **98%**. the video calls it pretty good but not the best, since more sophisticated designs do better. and given that nobody told it what patterns to look for, the video finds it remarkable.

![accuracy, weights and noise](../figures/fig_ml4_behaviour.svg)

▶ video: [13:03](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=783s) (how well does it do), [13:22](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=802s) (96%) and [13:40](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=820s) (98%)

## 9. what the network actually learned, and what it did not

in the last note the hope was: layer 2 finds little edges, layer 3 finds loops and lines, layer 4 puts them together. is that what the trained network does?

**the video's answer: no, not for this one.** the weights into a layer-2 neuron can be drawn as a picture, one value per pixel (as in note 03). instead of clean edge detectors, they look "almost random", with some loose patterns in the middle (the middle panel of the figure in section 8, where both tiles are my own drawings). in the huge space of possible settings, the network found a decent local minimum that classifies most images correctly, but does not pick up the patterns we hoped for.

the video drives this home with a test: **give it an image of pure random noise.** you might expect it to be unsure. instead it confidently gives an answer, as sure that the noise is a 5 as it is for a real 5.

why? put yourself in the network's place. its whole universe is clearly defined, unmoving digits, centred in a small grid. its cost function never rewarded it for being anything but confident. so, in the video's phrasing: even if it recognises digits well, it has **no idea how to draw them.**

then why teach it with the "edges and loops" story? the video: this is not the end goal but a **starting point.** it is old technology (1980s and 1990s) that you need to understand before the modern variants. and the more you look into what its hidden layers do, the less intelligent it seems.

the video also has a study tip. pause, and think about how you would change this system so it picks up edges and patterns better. and the video recommends the free book by Michael Nielsen, which walks through the code for this exact example.

▶ video: [14:03](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=843s) (the hope), [14:21](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=861s) (not at all), [14:48](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=888s) (weights look random), [15:10](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=910s) (random image, confident answer), [15:39](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=939s) (no idea how to draw), [16:18](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=978s) (a starting point) and [17:05](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1025s) (Michael Nielsen's book)

## 10. can a network just memorise? (interview clip)

the last few minutes are a clip from an interview with Lisha Li, a deep learning researcher. (the transcript spells the name "Leisha Lee". the video does not name the two papers either.) she describes two recent papers and ties in an older one. together they are a good warning about reading too much into "the cost went down."

**paper 1.** someone took a deep network that is very good at image recognition and trained it on images whose **labels were shuffled**, so the labels had no connection to the pictures. the test accuracy of course could be no better than guessing. but the **training accuracy** reached the same level as with proper labels. the network has millions of weights, enough to simply **memorise** the data. so a low cost on the training data does not by itself show that the network found real structure in the images.

**paper 2.** a follow-up paper pointed out the networks are doing something a little smarter than memorising. look at the curve of training progress (the interview says the curve "went down", so it is probably the error, but the speaker does not say which). with shuffled labels it moves **slowly, almost in a straight line** to its final level: finding the answer is a struggle. with **real labels** it gets there quickly after a short fiddling at the start. so structured data is easier to learn.

**an older paper.** a third paper, from a couple of years earlier (with a simplified setup), found that the local minima such networks end up in tend to be **of about equal quality.** so if the data has structure, you should be able to find a good one fairly easily.

![memorising versus learning](../figures/fig_ml4_memorise.svg)

the picture is a schematic of the shapes the interview describes, not real measurements.

▶ video: [17:41](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1061s) (the interview), [18:06](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1086s) (shuffled labels), [18:25](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1105s) (memorising), [19:03](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1143s) (the accuracy curves) and [19:44](https://www.youtube.com/watch?v=IHZwWFHWa-w&t=1184s) (local minima of equal quality)

---

## key terms

| term | meaning |
|---|---|
| training data / label | examples the network learns from / the correct answer attached to each |
| testing data | examples held back to check the network on images it has never seen |
| cost (of one example) | sum of (output − wanted)² over the 10 output neurons |
| cost function | the average cost over all the training data, seen as a function of the weights and biases |
| slope | how steeply a one-input curve rises or falls at a point |
| gradient | the arrow of steepest uphill, made of one number per input (for example (3, 1) in section 7). its length is how steep that is |
| negative gradient | the gradient flipped: the direction that lowers the function fastest |
| gradient descent | repeatedly nudging the inputs a small step along the negative gradient |
| local minimum | a valley: a spot lower than all of its neighbours, but maybe not the lowest anywhere |
| backpropagation | the fast method for computing the gradient (next video) |
| memorising | doing well on the training data by storing it rather than finding structure |

## summary

- the network has about 13,000 weights and biases, set at random to begin with.
- the **cost** measures how bad the network is: squared gaps from the wanted output, averaged over all training images.
- the cost is itself a function. its inputs are the weights and biases, and its output is one number.
- the **negative gradient** says which nudge to every weight and bias lowers the cost fastest. its signs say up or down, and its sizes say what matters most.
- **gradient descent** = compute that, step a little, repeat. this is what "a network learns" means: it minimises a cost.
- you end up in a local minimum, not necessarily the best one.
- the example network gets about 96% on new images, but its hidden layers do not look like edges and loops, and it is confidently wrong on noise.
- low training cost alone does not prove learning: a big enough network can memorise even random labels.

## check yourself

try each question before reading the answer.

1. a network has 3 output neurons. for one image the wanted output is (0, 1, 0), and the network gives (0.2, 0.6, 0.4). what is the cost of this example?
   *(0.2 − 0)² + (0.6 − 1)² + (0.4 − 0)² = 0.04 + 0.16 + 0.16 = 0.36.*
2. for `cost = x²`, you are at x = 3 and each step is a quarter of the slope (the slope at x is 2x). where are you after one step?
   *slope = 6, step = 1.5, so x moves left to 1.5.*
3. the negative gradient of three weights is (+4, −1, +0.1). what does each number say?
   *the first weight should go up, and it matters most. the second should go down a little. the third barely matters.*
4. why must the neurons' outputs vary smoothly rather than just on or off?
   *gradient descent finds the way down by taking small steps and checking the slope. if the cost jumped in sudden steps, there would be no useful slope to follow.*
5. the trained network says "5" with high confidence on a random-noise image. what does that tell you?
   *it only learned to separate clean digits. its cost never rewarded doubt, so it does not know when an input is not a digit.*

## why this matters for the rest of the reading list

this is my addition, not from the video. everything in this note is about **training**: choosing the 13,002 numbers. once that finishes, the numbers are fixed, and using the network is only the forward pass from note 03 (matrix, squish, matrix, squish). that use is called **inference**, and it is where your MTP 2 question lives: a mixture-of-experts model has an enormous number of trained weights, and at inference time you have to decide which of them to bring into fast memory, and when. nothing in this note is needed to run a model, but it explains where those weights came from, and why they are a large pile of numbers with no neat meaning you can read off.

next in the reading list: the optional chain rule video ([05, the chain rule](05_chain_rule.md)), then [backpropagation](../reading_list.md), which is how step 3 of the learning loop computes the gradient.
