# 03. what a neural network is

**after this note you can:** say what a neuron and a layer are, explain why a network has layers, describe what a weight and a bias do, compute the output of one neuron by hand, and explain where the roughly 13,000 weights and biases of the example network come from.

**you need:** the idea of a function (a box that turns an input into an output). the last section links the topic to the previous note, [02, matrix as a transformation](02_matrix_as_a_transformation.md), but you can read this one without it.

**video this note follows:** [But what is a neural network?](https://www.youtube.com/watch?v=aircAruvnKk) (3Blue1Brown, 18 min). each section ends with a link to the matching moment. the diagrams, and the numbers in them, are my own, built on the video's example.

part of the [reading list](../reading_list.md), stage 1. the video covers the **structure** of a network. how a network **learns** is the next video in the series, and the reading list covers it with the gradient descent and backpropagation items.

---

## 1. the task: recognising a handwritten digit

look at a sloppily handwritten 3, shrunk to a tiny image of 28 by 28 pixels. you recognise it instantly. every other 3 you have seen is a different pattern of pixels, and you still recognise it.

now try to write a program that takes those 784 pixel values (28 × 28) and prints which digit it is. the video's point: this goes from trivially easy for a person to very hard for a programmer. you cannot easily write down the rules for "what makes a 3", so we build something that can **learn** the rules from examples. that something is a neural network.

▶ video: [0:04](https://www.youtube.com/watch?v=aircAruvnKk&t=4s), [0:49](https://www.youtube.com/watch?v=aircAruvnKk&t=49s) (the hard part) and [1:15](https://www.youtube.com/watch?v=aircAruvnKk&t=75s) (what the video will show)

## 2. a neuron is just a number

the name "neural network" comes from the brain, but for now a **neuron** is nothing fancier than **a thing that holds a number between 0 and 1.**

the first neurons of our network each hold one pixel of the image: 0 for a black pixel, 1 for a white pixel, grey in between. 28 × 28 pixels means 784 neurons.

![an image is a grid of numbers](../figures/fig_ml3_pixels.svg)

the number a neuron holds is called its **activation**. picture a neuron as "lit up" when its activation is close to 1 and dark when it is close to 0.

▶ video: [2:52](https://www.youtube.com/watch?v=aircAruvnKk&t=172s) and [3:25](https://www.youtube.com/watch?v=aircAruvnKk&t=205s)

## 3. layers

neurons are organised into columns called **layers**. the example network has four:

| layer | name | size | what it holds |
|---|---|---|---|
| 1 | input layer | 784 neurons | one per pixel of the image |
| 2 | hidden layer 1 | 16 neurons | no obvious meaning yet |
| 3 | hidden layer 2 | 16 neurons | no obvious meaning yet |
| 4 | output layer | 10 neurons | one per digit 0 to 9: how strongly the network believes the image is that digit |

the two hidden layers of 16 are, in the video's words, a somewhat arbitrary choice, and 16 "was just a nice number". real networks vary these a lot.

the rule of operation: **the activations in one layer determine the activations in the next.** feed an image in, light up the 784 input neurons, and a wave of activations flows layer by layer to the output. the brightest output neuron is the network's answer.

![a neural network](../figures/fig_ml3_network.svg)

the picture shows only some of the neurons in the first three layers. every line is a connection, and the next sections explain what those connections hold.

▶ video: [3:46](https://www.youtube.com/watch?v=aircAruvnKk&t=226s) and [4:03](https://www.youtube.com/watch?v=aircAruvnKk&t=243s)

## 4. why layers? the hope

why would a layered structure be able to recognise digits? the video offers a hope, and is careful to call it a hope.

people recognise a digit by its pieces: a 9 is a loop on top plus a line on the right. an 8 is a loop on top plus a loop below. a 4 is three lines. a loop itself can be broken down further, into little edges. so the hope:

- the first hidden layer picks out little edges,
- the second hidden layer combines edges into bigger pieces (loops, long lines),
- the output layer combines pieces into a digit.

![the hope](../figures/fig_ml3_hope.svg)

this idea of building up from simple parts to complex ones ("layers of abstraction") is useful beyond images. for speech, raw sound becomes distinct sounds, then syllables, then words, then phrases. whether the trained network really does this is a separate question, which the video promises to come back to.

▶ video: [5:36](https://www.youtube.com/watch?v=aircAruvnKk&t=336s), [5:54](https://www.youtube.com/watch?v=aircAruvnKk&t=354s) and [6:54](https://www.youtube.com/watch?v=aircAruvnKk&t=414s)

## 5. how one neuron gets its number: weights

here is the actual mechanism. pick one neuron in the second layer, and suppose we want it to light up when the image has an edge in some particular spot.

**every connection into the neuron has a number called a weight.** the neuron's value is built in two steps. first, multiply each incoming activation by its weight, and add everything up. this is the **weighted sum**.

(the three glosses below are my plain-words paraphrase, not the video's wording.)

- a **positive weight** says "when this input is bright, push me up".
- a **negative weight** says "when this input is bright, push me down".
- a weight of 0 says "ignore this input".

so by choosing the weights, you choose which pattern of pixels the neuron responds to. to detect an edge, put positive weights on the pixels where the bright bar should be and negative weights on the pixels around it:

![a weight pattern that detects an edge](../figures/fig_ml3_edge_weights.svg)

the weights are drawn as a small grid (green positive, red negative, grey zero), as in the video. multiplying image A pixel by pixel with the weights and adding up gives **+8**: all 8 bright pixels sit on green weights, nothing sits on red. image B is completely bright, so its 8 positive and 16 negative hits cancel out to **-8**. every pixel outside the red-and-green block has a weight of 0, so it adds nothing to the sum. only the image with a bright bar *and* a dark surround makes the weighted sum large, which is exactly an edge detector.

▶ video: [8:24](https://www.youtube.com/watch?v=aircAruvnKk&t=504s), [9:09](https://www.youtube.com/watch?v=aircAruvnKk&t=549s) and [9:22](https://www.youtube.com/watch?v=aircAruvnKk&t=562s)

## 6. squishing and the bias

the weighted sum can be any number, large or negative. but a neuron should hold a number between 0 and 1. so the sum is passed through a **squishing function** that maps every number into that range. the video's choice is the **sigmoid** (also called the logistic curve): very negative inputs come out close to 0, very positive ones close to 1, and it increases steadily around an input of 0 (my addition: at exactly 0 it outputs 0.5). (the formula, which the video does not give, is `1 / (1 + e^(-x))`. you do not need it to follow along.)

one more knob. maybe you do not want the neuron to switch on as soon as the sum is above 0. maybe you want it on only when the sum is above 10. so before squishing, you add a fixed number called the **bias**, here -10. the bias sets **how high the weighted sum has to be before the neuron becomes meaningfully active.**

> **one neuron:** activation = sigmoid( weighted sum + bias )

a full worked example with made-up numbers:

![one neuron](../figures/fig_ml3_one_neuron.svg)

four inputs `0.9, 0.1, 0.8, 0.2` with weights `2.0, -1.0, 1.5, -2.0` give a weighted sum of `1.8 - 0.1 + 1.2 - 0.4 = 2.5`. add a bias of `-2`, giving `0.5`. sigmoid of `0.5` is about `0.62`, so the neuron holds 0.62. had the bias been -10, the sum would have been `-7.5` and the neuron would sit near 0 (about 0.0006).

in short: **weights say what pattern the neuron looks for. the bias says how easily it fires.**

▶ video: [10:28](https://www.youtube.com/watch?v=aircAruvnKk&t=628s), [10:32](https://www.youtube.com/watch?v=aircAruvnKk&t=632s) and [11:21](https://www.youtube.com/watch?v=aircAruvnKk&t=681s)

## 7. counting the knobs

now repeat that for every neuron. each neuron in the second layer connects to **all 784** pixel neurons, with its own weight on each connection, plus its own bias. for the whole layer of 16 neurons:

- weights: 784 × 16 = 12,544
- biases: 16

and the other layers connect the same way. adding it all up gives 12,560 + 272 + 170 = **13,002**:

![counting the parameters](../figures/fig_ml3_parameters.svg)

the video rounds this to "almost exactly 13,000". each of those numbers is a knob that can be turned, and together they decide what the network does. all the weights and biases together are called the network's **parameters**, so you will hear this described as a network with about 13,000 parameters. **learning means getting the computer to find a good setting for all these numbers** so that the network solves the task. how it finds them is the topic of the next video.

the video suggests a fun and slightly horrifying thought experiment: setting all 13,000 numbers by hand, so that layer 2 picks up edges and layer 3 picks up patterns. nobody does this, but thinking about it makes the numbers feel meaningful instead of like a black box, and gives you somewhere to start when a network misbehaves.

▶ video: [12:00](https://www.youtube.com/watch?v=aircAruvnKk&t=720s), [12:18](https://www.youtube.com/watch?v=aircAruvnKk&t=738s) and [12:43](https://www.youtube.com/watch?v=aircAruvnKk&t=763s)

## 8. the compact way to write it

writing all of the above neuron by neuron is clumsy. the standard compact form packs a whole layer into one expression, using the vectors and matrices from the previous note:

- put the activations of a layer in a **column** (a vector).
- put all the weights in a **matrix**, where **each row holds the weights of one neuron in the next layer.**
- put the biases in a vector.

then one layer's step is:

> **next activations = sigmoid( W × activations + b )**
>
> here **W** is the weight matrix and **b** is the vector of biases. W has 16 rows (one per neuron in the next layer) and 784 columns (one per neuron in the previous layer), written 16 × 784.

with the sigmoid applied to every number in the result separately.

![matrix form](../figures/fig_ml3_matrix_form.svg)

multiplying the matrix by the column does, in one go, exactly the weighted sums from section 5: row 1 gives neuron 1's weighted sum, row 2 gives neuron 2's, and so on. this is also why the code is short and fast: matrix multiplication is something computers are very well optimised for. the video's advice for anyone who wants this solid is chapter 3 of its linear algebra series, the one on matrices as transformations of space. the previous note follows that video.

▶ video: [13:32](https://www.youtube.com/watch?v=aircAruvnKk&t=812s) and [13:41](https://www.youtube.com/watch?v=aircAruvnKk&t=821s)

## 9. the whole network is one function

each neuron can be seen as a function: it takes the outputs of the previous layer and returns a number between 0 and 1. and the entire network is a function too: **784 numbers in, 10 numbers out.** it is an absurdly complicated function, with about 13,000 parameters and many matrix multiplications and squishings chained together, but it is "just a function nonetheless". the video finds it reassuring that it looks complicated, because a simpler function would have little hope of recognising digits.

▶ video: [15:18](https://www.youtube.com/watch?v=aircAruvnKk&t=918s) and [15:39](https://www.youtube.com/watch?v=aircAruvnKk&t=939s)

## 10. a note on sigmoid versus ReLU

in a short interview at the end, the video's guest points out that few modern networks use sigmoid. most use **ReLU**, short for **rectified linear unit**, which is simply "take the larger of 0 and the number": negative sums become 0, positive sums pass through unchanged. she says ReLU turned out to be easier to train for very deep networks, and was partly motivated by the biological picture of a neuron being either active or not.

![sigmoid and ReLU](../figures/fig_ml3_sigmoid_relu.svg)

so the structure you learned (weights, bias, a squishing step, layer after layer) is the same. only the squishing function changes.

▶ video: [17:15](https://www.youtube.com/watch?v=aircAruvnKk&t=1035s) and [17:39](https://www.youtube.com/watch?v=aircAruvnKk&t=1059s)

---

## key terms

| term | meaning |
|---|---|
| neuron | a thing that holds a number between 0 and 1 |
| activation | the number a neuron holds |
| layer | a column of neurons |
| input / output layer | the first and last layers. input holds the data, output holds the answer |
| hidden layer | a layer in between |
| weight | a number on a connection, saying how strongly an input pushes a neuron up or down |
| weighted sum | each input times its weight, all added up |
| bias | a number added to the weighted sum, setting how easily the neuron switches on |
| sigmoid, ReLU | functions that turn the sum into an activation |
| parameters | all the weights and biases, the knobs that learning adjusts |

## summary

- a neuron holds a number between 0 and 1.
- layers of neurons pass activations forward: each layer's numbers are computed from the previous layer's.
- one neuron: `activation = squish( weighted sum of inputs + bias )`.
- weights decide what the neuron looks for, and the bias decides how easily it switches on.
- the example network has about 13,000 weights and biases. learning means finding good values for them.
- the whole network is one big function: 784 numbers in, 10 numbers out.

## check yourself

try each question before reading the answer.

1. a neuron has two inputs, `1.0` and `0.5`, with weights `2` and `-4`, and a bias of `+1`. what is the number before squishing?
   *1.0 × 2 + 0.5 × -4 + 1 = 2 - 2 + 1 = 1. after sigmoid it is about 0.73.*
2. what would a large negative bias do to that neuron?
   *it would push the sum far below 0, so the neuron would stay near 0 (off) unless the inputs were very strong.*
3. a tiny network has 4 input neurons, one hidden layer of 3 neurons, and 2 output neurons. how many weights and biases does it have?
   *4 × 3 + 3 = 15 for the first step, and 3 × 2 + 2 = 8 for the second. 23 in total.*
4. in the matrix form, what does one row of the weight matrix describe?
   *the weights of one neuron in the next layer. multiplying that row by the activations gives that neuron's weighted sum.*

## why this matters for the rest of the reading list

this is my addition, not from the video. the matrix step from section 8 is the same "matrix times vector" you met in the previous note. there, a 2 × 2 matrix moved a flat grid. here, a 16 × 784 matrix turns a list of 784 numbers into a list of 16, and the squishing function then bends the result. so a neural network alternates between a linear movement of space (the matrix) and a bend (the squish). transformers and mixture-of-experts models later in the reading list are made of the same pieces, arranged more cleverly.

next in the reading list: play with the [TensorFlow Playground](https://playground.tensorflow.org/) (no code), then [04, gradient descent](04_gradient_descent.md), which is how the weights and biases get found.
