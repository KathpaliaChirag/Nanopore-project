# MoE notes

notes for the [reading list](reading_list.md), one section per video, in reading order. each section heading links to the exact second in the video where that part starts, so click the heading to jump there. the notes are written from the video transcripts. diagrams are my own, not screenshots.

status: first draft. only the first video is done.

| # | video | reading list stage | status |
|---|---|---|---|
| 1 | [what machine learning is (StatQuest)](#1-what-machine-learning-is-statquest) | stage 1 | draft |

---

## 1. what machine learning is (StatQuest)

video: [A Gentle Introduction to Machine Learning, StatQuest](https://www.youtube.com/watch?v=Gv9_4yMHFhI) (12 min 40 s)

**why this video comes first.** every later item in the reading list (neural networks, transformers, MoE) is a way of making predictions. this video fixes the one habit that matters for all of them: judge a method on data it has never seen, not on data it was fitted to.

**the wrong intuition to drop.** "the method that fits my data best is the best method". the video shows a case where it is the worst one.

### [what the video is about, a silly decision tree (0:00)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=0s)

the host opens with a joke song, then builds a decision tree: a chain of yes/no questions that ends in a prediction. here the prediction is "will this person love StatQuest".

```mermaid
flowchart TD
    A{likes silly songs?} -->|yes| B{interested in machine learning?}
    A -->|no| C{interested in machine learning?}
    B -->|yes| L1[loves StatQuest]
    B -->|no| D{interested in statistics?}
    C -->|yes| L2[loves StatQuest]
    C -->|no| E{interested in statistics?}
    D -->|yes| L3[loves StatQuest]
    D -->|no| N1[might not]
    E -->|yes| L4[loves StatQuest]
    E -->|no| N2[might not]
```

two words to keep:

- **prediction**: guessing a number or an outcome we have not seen yet.
- **classification**: putting something in a group. this tree classifies a person as "loves" or "might not".

### [machine learning is predictions and classifications, the yam example (2:20)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=140s)

second example: measure how much yam people eat and how fast they run 100 m. more yam, faster runner. fit a straight line through the points. now for a new person, read their speed off the line.

the line is machine learning for the same reason the tree is: it makes predictions. the point of the video is that machine learning is this plain idea, not something that needs a fancy method.

### [training data and testing data (3:30)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=210s)

- **training data**: the original points. the method is fitted to these.
- **testing data**: new points the method never saw. used only to grade it.

the video fits two things to the same training data:

- a **straight line** (black). simple, misses some points.
- a **squiggle** (green). bends to touch almost every training point.

the squiggle fits the training data better. the question is which one predicts better.

### [how to grade a method with testing data (4:00)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=240s)

the procedure, step by step:

1. take a testing point. it has a real speed.
2. ask the method for its predicted speed at the same yam amount.
3. measure the distance between real and predicted.
4. repeat for every testing point and add the distances up.
5. do the same for the other method. the smaller total wins.

```mermaid
flowchart LR
    T[training data] --> F1[fit line]
    T --> F2[fit squiggle]
    X[testing data] --> G1[sum of distances, line]
    X --> G2[sum of distances, squiggle]
    F1 --> G1
    F2 --> G2
    G1 --> W{smaller sum wins}
    G2 --> W
```

result in the video: the squiggle's sum is larger, so the line wins ([the verdict, 7:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=420s)).

### [the two lessons (7:30)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=450s)

1. **use testing data to evaluate a method.**
2. **do not be fooled by how well a method fits the training data.** fitting the training data well but predicting new data badly is the bias-variance tradeoff (the video points to a separate StatQuest on it, also in stage 1 of the reading list as "overfitting, bias and variance").

### [the method does not have to be fancy (8:30)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=510s)

new methods (deep learning, convolutional networks, and whatever comes next year) arrive all the time. what decides which one you use is the same test: how it does on testing data. this is why a later note on MoE will ask "how does it do on data it has not seen", and not just "how big is it".

### [grading the decision tree the same way (9:00)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=540s)

the tree is graded exactly like the line and the squiggle: collect training people to build it, collect different testing people to grade it, then walk each testing person down the tree and compare the prediction to reality.

worked example from the video:

| testing person | path through the tree | tree predicts | reality | result |
|---|---|---|---|---|
| 1 | no silly songs, no ML, no statistics | does not love | loves | wrong |
| 2 | silly songs, interested in ML | loves | loves | right |

then run everyone through, count right and wrong, and compare against the fanciest method you have. pick the best on testing data ([11:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=660s)).

### [which points go in training and which in testing (11:30)](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=690s)

the split in the example was arbitrary: the red points could have been testing and the blue ones training. there are proper ways to choose the split (the video points to a separate StatQuest on cross-validation, not covered here).

### summary

| idea | one line |
|---|---|
| machine learning | making predictions and classifications |
| training data | what the method is fitted to |
| testing data | new data used only to grade the method |
| overfitting | fits training data very well, predicts new data badly |
| choosing a method | pick the one with the best score on testing data |

### self-check

answer without rewatching, then check against the sections above.

1. why can the squiggle fit the training data better and still be the worse method?
2. what is the testing data allowed to be used for, and what is it not allowed to be used for?
3. why does it not matter that a method is new and fancy?

for MoE: a router that looks great on the data it was tuned on tells you nothing until you grade it on tokens it has not seen. keep this in mind when the stage 3 papers report prefetch accuracy.
