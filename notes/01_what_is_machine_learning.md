# 01. what machine learning is

part of the [reading list](../reading_list.md) (stage 1). the reading list is the index, this file is the notes for one video.

video: [A Gentle Introduction to Machine Learning, StatQuest](https://www.youtube.com/watch?v=Gv9_4yMHFhI) (12 min 40 s). each heading below links to the second in the video where that part starts. written from the transcript. all figures are my own drawings, not screenshots. the numbers in the figures are made-up illustration data, like the "pretend data" in the video.

status: first draft.

## in one picture

![grading flow](../figures/fig_ml1_grading_flow.svg)

**why this video comes first.** every later item in the reading list (neural networks, transformers, MoE) is a way of making predictions. this video fixes the one habit that matters for all of them: judge a method on data it has never seen, not on data it was fitted to.

**the wrong intuition to drop.** "the method that fits my data best is the best method". the video shows a case where it is the worst one.

## words

| word | plain meaning |
|---|---|
| prediction | guessing a number or an outcome we have not seen yet |
| classification | putting something in a group |
| training data | the data a method is fitted to |
| testing data | new data the method never saw, used only to grade it |
| overfitting (not the video's word, the usual name for this) | fits the training data very well, predicts new data badly |

## [a silly decision tree (0:00)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=0s)

the host opens with a joke song, then builds a decision tree: a chain of yes/no questions that ends in a prediction. here the prediction is "will this person love StatQuest". this tree classifies a person as "loves" or "might not".

![decision tree](../figures/fig_ml1_decision_tree.svg)

## [machine learning is predictions and classifications, the yam example (2:25)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=145s)

second example: measure how much yam people eat and how fast they run 100 m. more yam, faster runner. fit a straight line through the points. for a new person, read their speed off the line.

the line is machine learning for the same reason the tree is: it makes predictions. machine learning is this plain idea. it does not need a fancy method.

## [training data and testing data (3:46)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=226s)

the original points are the **training data**. the method is fitted to these. the video fits two things to the same training data:

- a **straight line**. simple, misses some points.
- a **squiggle**. bends to follow the training points much more closely.

the squiggle fits the training data better. the question is which one predicts better.

## [how to grade a method with testing data (4:10)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=250s)

collect new points (the **testing data**), then:

1. take a testing point. it has a real speed.
2. ask the method for its predicted speed at the same yam amount.
3. measure the gap between real and predicted.
4. repeat for every testing point and add the gaps up.
5. do the same for the other method. the smaller total wins.

![line vs squiggle](../figures/fig_ml1_line_vs_squiggle.svg)

in the figure the squiggle touches every training point, but on the testing points its gaps add up to 4.9 against 1.2 for the line. the numbers are my own illustration, but the ordering is the same as in the video ([the verdict, 7:10](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=430s)).

## [the two lessons (7:40)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=460s)

1. **use testing data to evaluate a method.**
2. **do not be fooled by how well a method fits the training data.** the video calls fitting the training data well but predicting new data badly the bias-variance tradeoff (loosely: the usual name for that behaviour is overfitting). the video points to a separate StatQuest on it, which is the "overfitting, bias and variance" item in stage 1 of the reading list.

## extra, not in the video: why more flexible is not better

the video shows two points on a scale: line (rigid) and squiggle (very flexible). here is the whole scale. as a method gets more flexible, its error on the training data only goes down. its error on testing data goes down at first, then climbs back up. the best method is at the bottom of the blue curve, not the far right.

![training and testing error](../figures/fig_ml1_complexity_curve.svg)

this is a schematic, not measured data, and it describes classical models like lines, trees and polynomials. very large neural networks can behave differently (an effect called double descent), so treat it as the intuition, not a law.

## [the method does not have to be fancy (8:17)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=497s)

new methods (deep learning, convolutional networks, and whatever comes next year) arrive all the time. what decides which one you use is the same test: how it does on testing data. this is why a later note on MoE will ask "how does it do on data it has not seen", not just "how big is it".

## [grading the decision tree the same way (9:00)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=540s)

the tree is graded exactly like the line and the squiggle: build it from training people, then walk different testing people down it and compare each prediction to reality.

| testing person | path through the tree | tree predicts | reality | result |
|---|---|---|---|---|
| 1 | no silly songs, no ML, no statistics | does not love | loves | wrong |
| 2 | silly songs, interested in ML | loves | loves | right |

run everyone through, count right and wrong, and compare against the fanciest method you have. pick the best on testing data ([11:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=660s)).

## [which points go in training and which in testing (11:30)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=690s)

the split in the example was arbitrary: the red points could have been testing and the blue ones training. there are proper ways to choose the split. the video points to a separate StatQuest (I take it to be the one on cross-validation, the video does not name it), not covered here.

## summary

| idea | one line |
|---|---|
| machine learning | making predictions and classifications |
| training data | what the method is fitted to |
| testing data | new data used only to grade the method |
| overfitting | fits training data very well, predicts new data badly |
| choosing a method | pick the one with the best score on testing data |

## self-check

answer without rewatching, then check against the sections above.

1. why can the squiggle fit the training data better and still be the worse method?
2. what is the testing data allowed to be used for, and what is it not allowed to be used for?
3. why does it not matter that a method is new and fancy?

for MoE: a router that looks great on the data it was tuned on tells you nothing until you grade it on tokens it has not seen. keep this in mind when the stage 3 papers report prefetch accuracy.

next: [matrix as a transformation](../reading_list.md) (stage 1, item 2), notes not written yet.
