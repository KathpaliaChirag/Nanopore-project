# 02. a matrix is a way to move space

**one line:** a matrix is a small table of numbers that says where the two basic arrows land, and that is enough to know where every point lands.

part of the [reading list](../reading_list.md), stage 1. video: [3Blue1Brown, linear transformations and matrices](https://www.youtube.com/watch?v=kYB8IZa5AuE) (11 min). previous: [01](01_what_is_machine_learning.md).

---

## the problem first

in school, "matrix times vector" was a rule you memorised:

```
[a b] [x]   [a*x + b*y]
[c d] [y] = [c*x + d*y]
```

nobody told you why it is that. so it stayed a trick. that is a problem now, because the next notes say "a neural network layer is a matrix times a vector", and you cannot reason about a layer if the operation is magic.

the fix: the rule is not arbitrary. it falls out of one picture, "a matrix moves space". once you see it you can rebuild the formula yourself.

## vectors in one minute

a **vector** here is an arrow from the centre of a grid (the **origin**) to a point. two numbers describe it:

- `(3, 2)`: 3 steps right, 2 steps up.
- `(-1, 2)`: 1 step left, 2 steps up.

two things you can do to vectors:

| operation | meaning | example |
|---|---|---|
| scale | multiply both numbers by one number | `2 × (3, 0) = (6, 0)` |
| add | add first with first, second with second | `(-1, 2) + (6, 0) = (5, 2)` |

in C terms it is just `double v[2]`. nothing more.

## two special arrows

- **i-hat** = `(1, 0)`: one step right.
- **j-hat** = `(0, 1)`: one step up.

every vector is a recipe made of these two. `(-1, 2)` means "take -1 of i-hat and 2 of j-hat, then add".

![a vector as a recipe](../figures/fig_ml2_vector_recipe.svg)

hold on to that. the whole note is this one idea.

## what a transformation is

a **transformation** is a function from vectors to vectors. the video calls it that (not "function") on purpose: it wants you to picture **every point of the grid sliding to a new place at the same time**, as if space were being stretched or turned.

we only study the well-behaved ones, called **linear**. two rules:

1. straight lines stay straight (grid lines stay parallel and evenly spaced).
2. the origin does not move.

![linear or not](../figures/fig_ml2_linear_or_not.svg)

left: lines wobble, not linear. middle: lines are straight but the whole grid slid, so the origin moved, not linear. right: straight, parallel, origin fixed, linear.

why bother with these rules? because they make the next step possible.

## the trick: track only two arrows

suppose space gets transformed (linearly). you only need to watch **where i-hat lands and where j-hat lands**. everything else follows.

**why.** the vector `(-1, 2)` is the recipe "-1 of i-hat plus 2 of j-hat". a linear transformation keeps grid lines parallel and evenly spaced, so the recipe survives the move. after the move, the vector is still "-1 of the new i-hat plus 2 of the new j-hat".

**what would break otherwise.** if lines could curve, a recipe would not survive, and you would need a separate rule for every point. linearity is what compresses "an infinite grid" down to "two arrows".

**worked example (the video's).** say i-hat lands on `(1, -2)` and j-hat lands on `(3, 0)`. where does `(-1, 2)` land?

- -1 of the new i-hat: `-1 × (1, -2) = (-1, 2)`
- 2 of the new j-hat: `2 × (3, 0) = (6, 0)`
- add: `(-1, 2) + (6, 0) = (5, 2)`

![before and after](../figures/fig_ml2_before_after.svg)

left: the plain grid with i-hat (green), j-hat (red) and our vector (purple). right: after the move. the green arrow ends at (1, -2), red at (3, 0), purple at (5, 2). the sums predicted it, and the grid lines stayed straight and evenly spaced.

for any `(x, y)`: it lands on `x` times the new i-hat plus `y` times the new j-hat. here that is `(1x + 3y, -2x + 0y)`. a linear transformation in 2D is fully described by **four numbers**.

## the matrix is just those four numbers

write where i-hat lands as the first column, where j-hat lands as the second column:

```
 1   3
-2   0
```

first column `(1, -2)`, second column `(3, 0)`. **read a matrix column by column.**

and now the memorised rule makes sense. matrix times vector means "x of the first column plus y of the second column":

![matrix recipe](../figures/fig_ml2_matrix_recipe.svg)

```
x * (a, c)  +  y * (b, d)  =  (a*x + b*y,  c*x + d*y)
```

that is the formula from school. you can now derive it, not just recall it.

## see it in code

```c
// 02_matrix_times_vector.c  (full file: notes/code/02_matrix_times_vector.c)
#include <stdio.h>

int main(void) {
    // stored row by row, as C does. column 0 = (1,-2) = where i-hat lands,
    // column 1 = (3,0) = where j-hat lands.
    double matrix[2][2] = {{1.0, 3.0},
                           {-2.0, 0.0}};
    double vec[2] = {-1.0, 2.0};          // "minus 1 of i-hat, plus 2 of j-hat"

    // (a) column view: add (coordinate * whole column) for each column
    double by_columns[2] = {0.0, 0.0};
    for (int col = 0; col < 2; col++)
        for (int row = 0; row < 2; row++)
            by_columns[row] += vec[col] * matrix[row][col];

    // (b) row view: each output number is (a row) dot (the vector). this is what
    // you will see in most real code, and it gives the same answer.
    double by_rows[2];
    for (int row = 0; row < 2; row++) {
        by_rows[row] = 0.0;
        for (int col = 0; col < 2; col++)
            by_rows[row] += matrix[row][col] * vec[col];
    }
    printf("column view: (%.0f, %.0f)\n", by_columns[0], by_columns[1]);   // (5, 2)
    printf("row view:    (%.0f, %.0f)\n", by_rows[0], by_rows[1]);         // (5, 2)
    return 0;
}
```

i compiled and ran it. both lines print `(5, 2)`.

the two views are the same arithmetic in a different order. the column view is the picture ("scale the arrows, add"). the row view is how the loops are usually written. systems note: the row view walks each row of a row-major array contiguously, which is one reason real code often prefers it.

## three more movements

for each one, ask "where do i-hat and j-hat go?" and write the answers as columns.

![three linear transformations](../figures/fig_ml2_examples.svg)

| movement | i-hat goes to | j-hat goes to |
|---|---|---|
| rotate 90 degrees counter-clockwise | `(0, 1)` | `(-1, 0)` |
| shear (lean the grid sideways) | `(1, 0)` | `(1, 1)` |
| squish | `(1, 2)` | `(2, 4)` |

the squish numbers are mine. the video only describes a squish in words. the yellow shape is where the unit square ends up.

look at the squish. the second column `(2, 4)` is just 2 times the first `(1, 2)`, so both arrows lie on one line, and the whole plane gets flattened onto that line. the code above shows it: every point lands on `y = 2x`, and `(2, -1)` lands on `(0, 0)`. (my addition: since different inputs land on the same output, you cannot undo this movement. information is lost.)

## here is where most people go wrong:

- **reading a matrix row by row.** the video's view is columns: column 1 is where i-hat lands. rows are a different (also valid) reading, but mixing them up flips your answers. fix: for this view, always columns.
- **thinking the origin can move.** a shift is not linear. a matrix never moves `(0, 0)`. (later, networks add a separate "bias" vector for shifting.)
- **picturing one arrow moving instead of the whole grid.** if you only watch one vector you miss why i-hat and j-hat are enough. fix: imagine the whole grid moving.
- **multiplying "x" in the order `vector * matrix`.** here the matrix goes on the left, the vector on the right: `M × v`.

## recap

- a vector is a recipe of i-hat and j-hat.
- a linear transformation moves the grid but keeps lines straight and the origin fixed.
- so knowing where i-hat and j-hat land tells you where everything lands.
- a matrix is those two landing spots written as columns.
- matrix times vector = x of column 1 plus y of column 2.

## test yourself

1. a transformation sends i-hat to `(2, 0)` and j-hat to `(0, 3)`. write its matrix, then find where `(1, 1)` lands.
   <details><summary>answer</summary>columns `(2, 0)` and `(0, 3)`. `(1, 1)` lands on `1 × (2, 0) + 1 × (0, 3) = (2, 3)`. it stretches space 2x sideways and 3x upward.</details>
2. a movement slides every point 1 step right. can a matrix describe it?
   <details><summary>answer</summary>no. the origin would move to `(1, 0)`, and linear maps keep the origin fixed.</details>
3. a matrix has columns `(1, 1)` and `(2, 2)`. what does it do to the plane?
   <details><summary>answer</summary>both columns point along the same line, so it flattens the whole plane onto that line.</details>

## why you care (my addition)

a neural network layer is a matrix times a vector of numbers (note 03), so a layer is a movement of space, and "the weights" are largely the numbers in those matrices. training a network means finding good numbers for those columns.

## watch and read

videos first:
- this note's video: [3Blue1Brown, linear transformations and matrices](https://www.youtube.com/watch?v=kYB8IZa5AuE).
- it is one chapter of the series "Essence of linear algebra" by 3Blue1Brown. the neighbouring chapters on vectors and on matrix multiplication are the natural next ones.

articles: none needed yet. the free book [Neural Networks and Deep Learning](http://neuralnetworksanddeeplearning.com/) is the one to start once you reach note 03.

**jump to the moment in the video:** [transformations 0:43](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=43s) · [what is linear 2:39](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=159s) · [track two arrows 3:48](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=228s) · [the recipe 3:58](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=238s) · [the matrix 6:18](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=378s) · [matrix times vector 6:55](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=415s) · [rotation 8:05](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=485s) · [shear 8:32](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=512s) · [takeaway 9:44](https://www.youtube.com/watch?v=kYB8IZa5AuE&t=584s)

next: [03, what a neural network is](03_what_is_a_neural_network.md).
