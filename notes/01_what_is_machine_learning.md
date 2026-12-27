# 01. what machine learning is

**one line:** machine learning is letting the computer find the rules from examples, and the whole game is making sure those rules still work on examples it has never seen.

part of the [reading list](../reading_list.md), stage 1. video: [StatQuest, a gentle introduction to machine learning](https://www.youtube.com/watch?v=Gv9_4yMHFhI) (12 min). you can read this without the video. the moments are listed at the bottom if you want to jump in.

---

## the problem first

say you have to write a function `is_dog(image)`. you start writing rules. four legs? fur? tail? then you meet a dog sitting down with its tail hidden, a hairless dog, a toy plush dog. every rule has an exception, and you never finish.

now flip it. you do not write the rules. you collect 10,000 images, each labelled "dog" or "not dog", and hand them to a program that **searches for rules that match the examples**. that is machine learning. the rules are not typed by a human, they are found from data.

so ML exists because for some problems (images, speech, text) nobody can write the rules by hand, but we can collect lots of examples.

## the two jobs

nearly everything in ML is one of these:

| job | question | example |
|---|---|---|
| **prediction** | what number? | how fast will this person run 100 m? |
| **classification** | which group? | will this person love the channel, yes or no? |

the video shows one simple method for each. a **decision tree** (a chain of yes/no questions) for classification, and a **fitted line** for prediction:

![decision tree](../figures/fig_ml1_decision_tree.svg)

walk one person down it. likes silly songs (yes), not into machine learning (no), into statistics (yes), so the tree says "loves StatQuest". the tree itself was built from a pile of people whose answers were known. so the tree is "rules found from examples", same as the dog story.

for the line: plot yam eaten against 100 m speed for lots of people, draw the straight line that follows the trend. a new person tells you their yam intake, you read their predicted speed off the line. that is "fitting a line", and it is ML too, just the smallest version.

## the real problem: how do you know a method is any good?

you have two methods, say a straight line and a wiggly squiggle that passes through every data point. which is better?

the natural answer is "the one that fits my data closer". that answer is wrong, and it is the most important thing in this note.

**analogy.** a teacher hands out 20 practice questions with answers. one student memorises all 20 answers and scores 100% on them. does that student understand the subject? you cannot tell. you only find out on the real exam with new questions.

so you split your data:

| | what it is | what it is for |
|---|---|---|
| **training data** | examples you fit the method on | building the tree, drawing the line |
| **testing data** | examples you hide while fitting | grading the finished method. nothing else. |

**a systems version, since you will meet this exact thing in your own work.** you tune a prefetcher or a cache policy until it is perfect on one benchmark trace. then you run a different trace and it falls apart. you did not find a good policy, you found a policy that memorises that trace. training trace = training data, fresh trace = testing data.

## worked example: line versus squiggle

grading recipe, for a method that predicts a number:

1. take a testing point. you know the real value.
2. ask the method for its prediction. it has never seen this point.
3. gap = |prediction - real|. we ignore too high or too low, we just want how far off.
4. add up the gaps over all testing points. smaller total wins.

![grading flow](../figures/fig_ml1_grading_flow.svg)

four testing people (my illustration numbers):

| person | real speed | line says | line gap | squiggle says | squiggle gap |
|---|---|---|---|---|---|
| 1 | 4.5 | 4.2 | 0.3 | 3.0 | 1.5 |
| 2 | 5.0 | 5.2 | 0.2 | 6.5 | 1.5 |
| 3 | 7.3 | 6.9 | 0.4 | 8.0 | 0.7 |
| 4 | 7.6 | 7.9 | 0.3 | 6.4 | 1.2 |
| **total** | | | **1.2** | | **4.9** |

the line wins by a lot, even though the squiggle was perfect on the training points. look at why:

![line vs squiggle](../figures/fig_ml1_line_vs_squiggle.svg)

the squiggle swings up and down between the orange training points to hit every one of them. the blue testing points do not follow those swings, so it misses them. the line is too stiff to swing, so it stays close. the squiggle learned the noise in the training data, not the trend.

the same thing in C. the code is tiny on purpose:

```c
// 01_grade_two_methods.c  (full file: notes/code/01_grade_two_methods.c)
#include <stdio.h>
#include <math.h>

int main(void) {
    // real speeds of 4 testing people, and each method's guess for them
    double real_speed[4]          = {4.5, 5.0, 7.3, 7.6};
    double line_prediction[4]     = {4.2, 5.2, 6.9, 7.9};
    double squiggle_prediction[4] = {3.0, 6.5, 8.0, 6.4};

    double line_total_gap = 0.0, squiggle_total_gap = 0.0;
    for (int i = 0; i < 4; i++) {
        // fabs = absolute value: only distance matters, not direction
        line_total_gap     += fabs(line_prediction[i]     - real_speed[i]);
        squiggle_total_gap += fabs(squiggle_prediction[i] - real_speed[i]);
    }
    printf("total gap: line %.1f, squiggle %.1f\n", line_total_gap, squiggle_total_gap);
    return 0;
}
```

i compiled and ran it. output: `total gap: line 1.2, squiggle 4.9`.

## the two lessons

1. always grade on testing data.
2. never be impressed by how well a method fits its own training data.

the squiggle's failure has a name, **overfitting**: fitting the training data so tightly that you also fit its random quirks. (the video does not use that word, it talks about the bias-variance tradeoff. overfitting is the everyday name for what you just saw.)

here is the whole picture, from stiff to flexible. this is my addition, not in the video:

![training and testing error](../figures/fig_ml1_complexity_curve.svg)

- orange, training error: keeps falling as the method gets more flexible. a flexible enough method can match training data perfectly.
- blue, testing error: falls at first (too stiff to see the pattern), then rises (starts chasing noise).
- you want the bottom of the blue curve, not the far right where orange is lowest.

this is the classic shape for simple models. very big neural networks can behave differently (people call it double descent), so treat the curve as intuition, not law.

classification is graded the same way. build the tree from training people, walk each testing person down it, count the right answers. for numbers, smaller total gap wins. for groups, more right answers wins.

## here is where most people go wrong:

- **"it fits the data perfectly, so it is great."** that is the squiggle. fit on training data tells you almost nothing. fix: only the testing score counts.
- **peeking at the testing data while building the method.** if you keep tweaking until the testing score looks good, the testing data has quietly become training data. fix: touch it once, at the end.
- **"newer and fancier means better."** the video's point: a plain line that scores well beats a clever method that scores badly. fix: let the testing score decide.
- **testing on data that is not really new.** same person in both sets, or the same benchmark trace. fix: make sure the test examples are truly unseen.

how to split training and testing properly is a topic of its own (the video points to another video). not needed now.

## recap

- ML = find rules from examples because we cannot write them by hand.
- two jobs: predict a number, classify into a group.
- a method can fit its training data and still be bad on new data (overfitting).
- so hide some data (testing data) and grade on that.
- pick by testing score, not by fanciness.

## test yourself

try them first. answers are folded below each.

1. a method gets 100% on its training data. should you trust it?
   <details><summary>answer</summary>not yet. it may have memorised noise. only the score on hidden testing data tells you.</details>
2. you tuned your method three times, each time checking the testing score and adjusting. what went wrong?
   <details><summary>answer</summary>the testing data leaked into the fitting process. it is now partly training data, so the testing score is too optimistic.</details>
3. is "how many runs will this batter score" a prediction or a classification? what about "will it rain tomorrow, yes or no"?
   <details><summary>answer</summary>the first is a prediction (a number). the second is a classification (a group).</details>

## watch and read

videos first:
- the video this note follows: [StatQuest, a gentle introduction to machine learning](https://www.youtube.com/watch?v=Gv9_4yMHFhI).
- StatQuest on bias and variance (the optional overfitting video on your reading list): [watch](https://www.youtube.com/watch?v=EuBBz3bI-aA).

articles: Michael Nielsen's free book [Neural Networks and Deep Learning](http://neuralnetworksanddeeplearning.com/) is what i would read next. chapter 1 uses the digit example you will meet in the next notes.

**jump to the moment in the video:** [what is ML 0:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=0s) · [line fit 2:25](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=145s) · [training vs testing 3:46](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=226s) · [grading by gaps 4:10](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=250s) · [the verdict 7:10](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=430s) · [do not trust fancy 8:17](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=497s) · [grading the tree 9:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=540s) · [how to split 11:30](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=690s)

next: [02, matrix as a transformation](02_matrix_as_a_transformation.md).
