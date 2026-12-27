# 01. what machine learning is

**after this note you can:** say what machine learning is, name its two basic jobs (predicting and classifying), explain why we keep some data hidden to grade a method, and explain why the method that fits your data best is often not the best one.

**you need:** nothing. no maths beyond adding numbers.

**video this note follows:** [A Gentle Introduction to Machine Learning, StatQuest](https://www.youtube.com/watch?v=Gv9_4yMHFhI) (12 min 40 s). each section ends with a link to the matching moment in the video. the diagrams and the numbers are my own illustration, not from the video.

part of the [reading list](../reading_list.md), stage 1.

---

## 1. what is machine learning?

**machine learning is a way of getting a computer to find a pattern in examples, and then use that pattern to make a good guess about something new.**

you do not write the rules yourself. you show the computer many examples, and it works out the rules from them.

a human example: you have seen thousands of dogs. now you meet a dog you have never seen, and you still know it is a dog. you learned a pattern from examples and applied it to something new. machine learning does the same, with numbers.

▶ video: [0:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=0s)

## 2. the two basic jobs: predict and classify

almost everything in machine learning is one of these two jobs.

| job | the question it answers | example |
|---|---|---|
| **prediction** | "what number?" | how fast will this person run 100 m? |
| **classification** | "which group?" | will this person love the channel, yes or no? |

the video's own summary is that machine learning is "all about making predictions and classifications". the rest of the video is about doing these two jobs well, and knowing whether you did.

▶ video: [3:30](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=210s)

## 3. a first method: the decision tree

a **decision tree** is a method for classification. it is a chain of yes/no questions. you start at the top, answer each question about the person, follow the matching arrow, and the box you end up in is the answer.

this one decides whether a person will love the StatQuest channel:

![decision tree](../figures/fig_ml1_decision_tree.svg)

**how to read it, with one person.** someone likes silly songs (yes, go left), is not interested in machine learning (no, go right), but is interested in statistics (yes, go left). the tree ends in "loves StatQuest". that is the tree's classification.

where does the tree come from? from data. the video collected people who love the channel and people who do not, wrote down their answers, and built the questions from that. so the tree is itself something learned from examples, which is exactly the definition in section 1.

▶ video: [0:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=0s)

## 4. a second method: fitting a line

the second example is a prediction. measure two things for many people:

- how much yam they eat (x-axis)
- how fast they run 100 m (y-axis)

people who eat more yam run faster. draw one straight line through the cloud of points that follows this trend as closely as possible. this is called **fitting** a line to the data.

now the line can predict. a new person says how much yam they eat, you find that spot on the line, and the height of the line there is your predicted speed.

so the line is machine learning for the same reason the tree is: it found a pattern in examples and uses it for a guess about someone new. the method is simple. what matters is the idea.

▶ video: [2:25](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=145s)

## 5. training data and testing data

here is a problem. suppose you have two methods and want to know which is better. how do you decide?

the natural idea is to see which one fits your data more closely. **this turns out to be a trap**, and the next sections show why. the fix is to split your data into two parts with two different jobs.

| | what it is | what it is used for |
|---|---|---|
| **training data** | the examples you start with | fitting the method (building the tree, drawing the line) |
| **testing data** | new examples, kept hidden while fitting | grading the method afterwards, and nothing else |

**an analogy.** a teacher gives students 20 practice questions with answers. a student who memorises those 20 answers scores perfectly on them. that tells you nothing about whether they understand the subject. the real exam uses new questions. the practice questions are training data. the exam is testing data. the only score that matters is the exam score.

in the video, the two methods fitted to the yam data are:

- a **straight line**. simple. it does not pass through every point.
- a **squiggle**. flexible. it bends to follow the training points much more closely.

on the training data the squiggle clearly wins. the question is what happens on the exam.

▶ video: [3:46](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=226s)

## 6. grading two methods, step by step

the grading procedure is the same for any method that predicts a number:

1. take one testing point. you know its real value.
2. ask the method to predict a value for that point. the method has never seen it.
3. measure the **gap**: how far the prediction is from the real value, ignoring whether it is too high or too low.
4. repeat for every testing point and add the gaps up.
5. do the same for the other method. **the smaller total is the better method.**

![grading flow](../figures/fig_ml1_grading_flow.svg)

**worked example.** four testing people. the real speeds and each method's predictions (illustration numbers):

| testing person | real speed | line predicts | line's gap | squiggle predicts | squiggle's gap |
|---|---|---|---|---|---|
| 1 | 4.5 | 4.2 | 0.3 | 3.0 | 1.5 |
| 2 | 5.0 | 5.2 | 0.2 | 6.5 | 1.5 |
| 3 | 7.3 | 6.9 | 0.4 | 8.0 | 0.7 |
| 4 | 7.6 | 7.9 | 0.3 | 6.3 | 1.2 |
| **total** | | | **1.2** | | **4.9** |

the line wins, 1.2 against 4.9.

![line vs squiggle](../figures/fig_ml1_line_vs_squiggle.svg)

look at the right-hand picture. the squiggle touches every orange training point, but in between them it swings up and down. the blue testing points do not follow those swings, so the squiggle misses them by a lot. the line has no swings, so it stays close.

▶ video: [4:10](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=250s) and the verdict at [7:10](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=430s)

## 7. the two lessons, and overfitting

the video draws two lessons from this:

1. **always use testing data to evaluate a method.**
2. **do not be fooled by how well a method fits the training data.**

the squiggle is an example of what is usually called **overfitting**: a method that has fitted the training data so closely that it has also fitted its random quirks, so it does badly on new data. (the video does not use this word. it calls the general problem the bias-variance tradeoff, and has a separate video on it. overfitting is the everyday name for the failure you just saw.)

## 8. extra: the full picture of flexibility versus error

the video compares just two methods. here is the same idea across the whole scale, from very rigid to very flexible. this section is my addition, not in the video.

![training and testing error](../figures/fig_ml1_complexity_curve.svg)

- **orange curve, error on the training data.** it keeps falling as the method gets more flexible. a flexible enough method can match the training data almost perfectly.
- **blue curve, error on the testing data.** it falls at first, because a method that is too simple misses the real pattern. then it rises, because the method starts chasing quirks.
- **the best method is at the bottom of the blue curve**, not at the far right where the orange curve is lowest.

this is a schematic of the typical shape for classical methods like lines and polynomials. very large neural networks can behave differently (an effect called double descent), so treat it as an intuition and not a law.

## 9. the method does not need to be fancy

new machine learning methods appear every year, each described as the newest and best. the video's point is that the name does not decide which to use. **the score on testing data decides.** a plain line that scores well beats a sophisticated method that scores badly.

▶ video: [8:17](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=497s)

## 10. grading the decision tree

the same rule works for classification. build the tree from training people. then take different people, the testing people, walk each one down the tree, and compare the tree's answer with what is true.

| testing person | path through the tree | tree says | in reality | result |
|---|---|---|---|---|
| 1 | no silly songs, no ML, no statistics | does not love | loves | wrong |
| 2 | silly songs, interested in ML | loves | loves | right |

after all the testing people, count how many were right. compare that count with the same count for any other method, and pick the best one. for classification, "better" means more right answers. for prediction (section 6), it meant a smaller total gap.

▶ video: [9:00](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=540s)

## 11. one open question: how to split the data

which examples go into training and which into testing? in the example it was arbitrary: the orange points could just as well have been the testing ones. there are proper methods for choosing the split. the video does not cover them and points to another video. they are not needed for this note.

▶ video: [11:30](https://www.youtube.com/watch?v=Gv9_4yMHFhI&t=690s)

---

## key terms

| term | meaning |
|---|---|
| machine learning | getting a computer to find a pattern in examples and use it to guess about new cases |
| prediction | guessing a number |
| classification | guessing a group |
| decision tree | a chain of yes/no questions that ends in a classification |
| fitting | adjusting a method (drawing the line, building the tree) so it matches the data |
| training data | the examples used for fitting |
| testing data | new examples, hidden during fitting, used only for grading |
| gap (error) | how far a prediction is from the real value |
| overfitting | fitting the training data so closely that new data is predicted badly |

## summary

- machine learning means finding a pattern in examples and using it on new cases.
- its two basic jobs are predicting a number and classifying into a group.
- a method that fits the training data very closely may still predict new data badly (overfitting).
- so always grade on testing data that was kept hidden during fitting.
- pick the method with the best testing score, however plain it is.

## check yourself

try each question before reading the answer.

1. a method scores perfectly on its training data. does that mean it is good?
   *no. it may have memorised quirks (overfitting). only the score on testing data tells you.*
2. what is testing data allowed to be used for?
   *grading a finished method. never for fitting it.*
3. is predicting how many runs a cricketer will score a prediction or a classification? is "will it rain, yes or no" one?
   *the first is a prediction (a number). the second is a classification (a group).*
4. a new method is described as the most advanced ever. should you use it?
   *only if it scores best on testing data.*

## why this matters for the rest of the reading list

every later topic (neural networks, transformers, mixture-of-experts models) is a more powerful way of making predictions. the habit from this note carries over: when a paper reports how good a model or a trick is, ask whether that was measured on data the model had not seen.

next in the reading list: [matrix as a transformation](../reading_list.md). notes not written yet.
