# 02. a matrix is a way to move space

**after this note you can:** say what a vector is, explain what a matrix does to a vector in plain words, read the two columns of a 2x2 matrix as "where the two basic arrows land", and compute a matrix times a vector without memorising a formula.

**you need:** nothing. the first section covers the vector basics the video assumes you already know.

**video this note follows:** [Linear transformations and matrices](https://www.youtube.com/watch?v=kYB8IZa5AuE) (10 min 44 s, from the 3Blue1Brown linear algebra series). each section ends with a link to the matching moment. the diagrams and the numbers in them are drawn by me from the same example the video uses.

part of the [reading list](../reading_list.md), stage 1. previous note: [01, what machine learning is](01_what_is_machine_learning.md).

---

## 1. the big idea in one sentence

**a matrix is a small table of numbers that describes a way of moving every point in space at once.**

most people meet matrices as a grid of numbers with a rule for multiplying them, which has to be memorised. the video's point is that the rule is not arbitrary. once you see a matrix as a *movement of space*, the multiplication rule becomes something you can work out yourself.

▶ video: [0:00](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=0s)

## 2. vectors, from scratch

in this series a **vector** is an arrow that starts at the centre of a grid (the **origin**) and points to some spot. we describe the arrow with two numbers, its **coordinates**:

- `(3, 2)` means: go 3 steps right, then 2 steps up.
- `(-1, 2)` means: go 1 step left, then 2 steps up.
- a negative number means the opposite direction.

the video also recalls a trick from the previous video in the series: instead of drawing every vector as an arrow, picture only the **point where its tip sits**. a vector and a point of the grid are then the same thing, and "moving a vector" just means "moving a point".

two operations on vectors are all you need:

| operation | what it means | example |
|---|---|---|
| scale | multiply both numbers by one number | `2 × (3, 0) = (6, 0)` |
| add | add the first numbers together, and the second numbers together | `(-1, 2) + (6, 0) = (5, 2)` |

## 3. the two basic arrows: i-hat and j-hat

two special vectors are used as building blocks:

- **i-hat** is `(1, 0)`: one step right.
- **j-hat** is `(0, 1)`: one step up.

every vector is a recipe made from them. `(-1, 2)` means "take -1 of i-hat and 2 of j-hat, then add". that is just a restatement of what the coordinates mean, but it is the key to the whole video.

![a vector as a recipe](../figures/fig_ml2_vector_recipe.svg)

a recipe like "some of this plus some of that" is called a **linear combination**. when you read "linear combination" later, it means exactly this.

▶ video: [3:58](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=238s)

## 4. what is a transformation?

a **transformation** is a function: something that takes an input and gives back an output. here the input is a vector and the output is another vector.

the video uses the word "transformation" instead of "function" on purpose, because it suggests *movement*. picture the input vector sliding over to become the output vector. to understand the whole transformation, picture **every point of the grid moving at the same time**. from a distance it looks as if space itself is being squashed, stretched or turned.

▶ video: [0:43](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=43s) and [1:12](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=72s)

## 5. which transformations are "linear"?

you can move a grid in wild ways. linear algebra only studies a well-behaved family, the **linear** transformations. there are two rules:

1. **straight lines stay straight** (and grid lines stay parallel and evenly spaced).
2. **the origin stays where it is.**

![linear or not](../figures/fig_ml2_linear_or_not.svg)

- left: the lines wobble, so it is not linear.
- middle: the lines stay straight, but the whole grid slid over, so the origin moved (the red ring marks where it used to be). not linear.
- right: lines stay straight, parallel and evenly spaced, and the origin has not moved. linear.

why restrict to these? because they are simple enough to describe with very few numbers, as the next section shows.

▶ video: [2:39](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=159s)

## 6. the key trick: only two arrows need to be tracked

suppose someone applies a linear transformation to space. you only need to watch **where i-hat lands and where j-hat lands**. from that you can work out where *every other* vector lands.

**why this works.** the vector `v = (-1, 2)` is the recipe "-1 of i-hat plus 2 of j-hat". a linear transformation keeps grid lines parallel and evenly spaced, so the recipe survives the move: after the transformation, `v` is still "-1 of (new i-hat) plus 2 of (new j-hat)".

**worked example** (the video's own). a certain transformation sends i-hat to `(1, -2)` and j-hat to `(3, 0)`. where does `v = (-1, 2)` land?

- take -1 of where i-hat landed: `-1 × (1, -2) = (-1, 2)`
- take 2 of where j-hat landed: `2 × (3, 0) = (6, 0)`
- add them: `(-1, 2) + (6, 0) = (5, 2)`

so `v` lands on `(5, 2)`. look at it happen:

![before and after](../figures/fig_ml2_before_after.svg)

left is the plain grid with i-hat (green), j-hat (red) and v (purple). right is the same grid after the transformation: the green arrow now ends at (1, -2), the red one at (3, 0), and v at (5, 2), exactly as the sums predicted. the grid lines are still straight, parallel and evenly spaced.

**the general version.** for any vector `(x, y)`, it lands on `x` times where i-hat landed, plus `y` times where j-hat landed. so for this example, `(x, y)` lands on `(1x + 3y, -2x + 0y)`. in general a linear transformation in 2D is fully described by **four numbers**: two for where i-hat lands and two for where j-hat lands.

▶ video: [3:48](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=228s)

## 7. packaging the four numbers: the matrix

those four numbers are written as a 2x2 grid called a **matrix**. the rule for filling it in:

a **column** is a vertical stack of numbers. a matrix with letters in it looks like this:

```
 a   b        first column  = (a, c)   a on top of c
 c   d        second column = (b, d)   b on top of d
```

and the rule is:

- the **first column** is where i-hat lands.
- the **second column** is where j-hat lands.

for the example above, i-hat lands on `(1, -2)` and j-hat on `(3, 0)`, so the matrix is

```
 1   3
-2   0
```

the first column is `(1, -2)`, the second is `(3, 0)`. **read a matrix column by column.**

▶ video: [6:18](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=378s)

## 8. matrix times vector, with no memorising

multiplying a matrix by a vector means: **apply that movement of space to the vector.** the recipe from section 6 is the whole calculation:

> multiply each coordinate of the vector by the matching column, then add the results.

![matrix recipe](../figures/fig_ml2_matrix_recipe.svg)

with letters. matrix with columns `(a, c)` and `(b, d)`, vector `(x, y)`:

```
x × (a, c)  +  y × (b, d)  =  (a*x + b*y,  c*x + d*y)
```

this is the formula students are usually told to memorise. here you can see where it comes from: it is "x of the first column plus y of the second column".

▶ video: [6:55](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=415s)

## 9. three examples to build intuition

describe each transformation by asking "where do i-hat and j-hat go?", then write the answers as columns.

![three linear transformations](../figures/fig_ml2_examples.svg)

| transformation | i-hat goes to | j-hat goes to | matrix columns |
|---|---|---|---|
| rotate everything 90 degrees counter-clockwise | `(0, 1)` | `(-1, 0)` | `(0, 1)` and `(-1, 0)` |
| shear (lean the grid sideways, i-hat stays put) | `(1, 0)` | `(1, 1)` | `(1, 0)` and `(1, 1)` |
| squish | `(1, 2)` | `(2, 4)` | `(1, 2)` and `(2, 4)` |

the yellow shape is where the square between i-hat and j-hat ends up. the numbers in the squish row are my own example. the video only describes the squish in words, and its own numeric example is a different matrix, with columns `(1, 2)` and `(3, 1)`, which moves i-hat to `(1, 2)` and j-hat to `(3, 1)` without flattening anything.

**the squish case is worth a second look.** the columns `(1, 2)` and `(2, 4)` point in the same direction, because `(2, 4)` is just 2 times `(1, 2)`. vectors like that are called **linearly dependent**. when i-hat and j-hat land that way, the transformation flattens the whole plane onto a single line (the line through those two vectors). (my addition, not in the video: this means information is lost, since many different inputs now land on the same spot, so the movement cannot be undone.)

▶ video: [8:05](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=485s) (rotation), [8:32](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=512s) (shear), [8:56](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=536s) (matrix to movement), [9:22](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=562s) (squish, in words)

## 10. the takeaway

> every time you see a matrix, read it as a transformation of space. its columns tell you where the basic arrows land.

the video says nearly everything later in linear algebra (multiplying two matrices, determinants, change of basis, eigenvalues) becomes easier from this view.

▶ video: [9:44](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=584s) and [10:15](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=615s)

---

## key terms

| term | meaning |
|---|---|
| vector | an arrow from the origin, written as coordinates such as `(3, 2)` |
| origin | the centre of the grid, `(0, 0)` |
| scale / add | multiply a vector by a number / add two vectors coordinate by coordinate |
| i-hat, j-hat | the basic arrows `(1, 0)` and `(0, 1)` |
| linear combination | a recipe of "some of one vector plus some of another" |
| transformation | a function from vectors to vectors, pictured as moving all of space |
| linear transformation | one where straight lines stay straight and the origin stays fixed |
| matrix | a grid of numbers whose columns say where i-hat and j-hat land |
| matrix-vector multiplication | applying the matrix's movement of space to a vector |
| linearly dependent | pointing along the same line, so one is a scaled copy of the other |

## summary

- a vector is a recipe of steps along i-hat and j-hat.
- a linear transformation moves the whole grid but keeps lines straight and the origin fixed.
- because of that, knowing where **i-hat and j-hat land** tells you where **everything** lands.
- a matrix is those landing spots written as columns.
- matrix times vector = scale each column by the matching coordinate, then add.

## check yourself

try each before reading the answer.

1. a transformation sends i-hat to `(2, 0)` and j-hat to `(0, 3)`. write its matrix.
   *columns `(2, 0)` and `(0, 3)`. it stretches space 2 times horizontally and 3 times vertically.*
2. using that matrix, where does `(1, 1)` land?
   *1 × (2, 0) + 1 × (0, 3) = (2, 3).*
3. a transformation moves the origin to `(1, 1)`. can it be linear?
   *no. the origin has to stay fixed.*
4. a matrix has columns `(1, 1)` and `(2, 2)`. what does it do to the plane?
   *the columns point along the same line, so it squashes the whole plane onto that line.*

## why this matters for the rest of the reading list

this is my addition, not from the video, and it is simplified. a neural network (the next topic in stage 1) is built from layers, and the main operation inside a layer is a matrix multiplying a vector of numbers. so a layer is a transformation of space, and "the network's weights" are largely the numbers in those matrices. training a network means finding good numbers for the columns.

next in the reading list: [what a neural network is](../reading_list.md). notes not written yet.
