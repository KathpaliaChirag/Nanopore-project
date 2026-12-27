# MTP 2 reading list: MoE from zero

source of truth is the Claude Doc ([MTP2 reading list: MoE from zero](https://claude.ai/artifact/HQMAS4nvkg8kqKft52fQuH)). this is a copy kept in the repo. tick the boxes here as you go.

**goal:** understand MoE models well enough to decide which expert to load, and when.

an MoE model contains many small neural networks (experts). only a few run for each token. not all experts fit in fast memory, and loading one late stalls the model.

## how to study

1. go stage by stage, top to bottom.
2. watch the video, then write two lines in your own words.
3. answer the self-check before moving on. if you cannot, rewatch.
4. skip items marked (optional) on the first pass.
5. this file is the index. a "notes" link after a video opens its notes file in `notes/`, with diagrams, a small C example, a self-test, and links to the exact video moments.

## words you will meet

| word | plain meaning |
|---|---|
| token | a small piece of text |
| weights / parameters | the numbers the model has learned |
| inference | getting output from a trained model |
| expert | one small neural network |
| router | decides which experts a token goes to |
| KV cache | saved attention data for earlier tokens |
| prefetch | loading something into memory before it is needed |

## stage 1: how a neural network learns

- [ ] [what machine learning is](https://www.youtube.com/watch?v=Gv9_4yMHFhI) ([notes](notes/01_what_is_machine_learning.md))
- [ ] [matrix as a transformation](https://www.youtube.com/watch?v=kYB8IZa5AuE) ([notes](notes/02_matrix_as_a_transformation.md))
- [ ] [what a neural network is](https://www.youtube.com/watch?v=aircAruvnKk) ([notes](notes/03_what_is_a_neural_network.md))
- [ ] try it: [TensorFlow Playground](https://playground.tensorflow.org/), no code
- [ ] [gradient descent](https://www.youtube.com/watch?v=IHZwWFHWa-w) ([notes](notes/04_gradient_descent.md))
- [ ] (optional) [chain rule](https://www.youtube.com/watch?v=wl1myxrtQHQ) ([notes](notes/05_chain_rule.md))
- [ ] [backpropagation](https://www.youtube.com/watch?v=Ilg3gGewQ5U) ([notes](notes/06_backpropagation.md))
- [ ] (optional) [backpropagation calculus](https://www.youtube.com/watch?v=tIeHLnjs5U8) ([notes](notes/07_backprop_calculus.md))
- [ ] (optional) code it: [Karpathy, micrograd](https://www.youtube.com/watch?v=VMj-3S1tku0) ([notes](notes/08_micrograd.md))
- [ ] (optional) [overfitting, bias and variance](https://www.youtube.com/watch?v=EuBBz3bI-aA) ([notes](notes/09_overfitting_bias_variance.md))
- [ ] [softmax](https://www.youtube.com/watch?v=KpKog-L9veg) ([notes](notes/10_softmax.md))
- [ ] (optional) [cross-entropy loss](https://www.youtube.com/watch?v=6ArSys5qHAU) ([notes](notes/11_cross_entropy.md))

**self-check:** what is a weight? how does a network get better? what does softmax output?

## stage 2: from words to transformers

- [ ] [word embeddings](https://www.youtube.com/watch?v=viZrOnJclY0)
- [ ] [tokenization](https://www.youtube.com/watch?v=zHvTiHr506c)
- [ ] (optional) [RNN](https://www.youtube.com/watch?v=AsNTP8Kwu80), then [LSTM](https://www.youtube.com/watch?v=YCzL96nL7j0), [Seq2Seq](https://www.youtube.com/watch?v=L8HKweZIOmg) and [first intuition of attention](https://www.youtube.com/watch?v=PSs6nxngL6k)
- [ ] (optional) [CNN](https://www.youtube.com/watch?v=HGwBXDKFk9I)
- [ ] [dot product](https://www.youtube.com/watch?v=LyGKycYT2v0): the first half is enough
- [ ] [short overview of LLMs](https://www.youtube.com/watch?v=LPZh9BOjkQs)
- [ ] [transformers](https://www.youtube.com/watch?v=wjZofJX0v4M)
- [ ] [attention](https://www.youtube.com/watch?v=eMlx5fFNoYc)
- [ ] [MLPs and facts](https://www.youtube.com/watch?v=9-Jl0dxWQs8)
- [ ] (optional) [the whole transformer put together](https://www.youtube.com/watch?v=zxQyTK8quyY)
- [ ] (optional) [layer normalization](https://www.youtube.com/watch?v=G45TuC6zRf4)
- [ ] (optional) code it: [Karpathy, build GPT](https://www.youtube.com/watch?v=kCc8FmEb1nY)

**self-check:** what are a query, a key and a value? what does the MLP block do that attention does not?

## stage 3: MoE and inference (core of the MTP)

- [ ] [MoE visual guide](https://www.youtube.com/watch?v=sOPDGQjFcuM) (article version: [Maarten](https://newsletter.maartengrootendorst.com/p/a-visual-guide-to-mixture-of-experts))
- [ ] [KV cache explained visually](https://www.youtube.com/watch?v=7OrMFn86PlM)
- [ ] [prefill and decode](https://www.youtube.com/watch?v=hafEw3bEu8E)
- [ ] [attention, KV cache and GQA](https://www.youtube.com/watch?v=TvRqn9sASvU)
- [ ] (optional) article: [KV cache with code](https://sebastianraschka.com/blog/2025/coding-the-kv-cache-in-llms.html)
- [ ] (optional) [Mixtral paper explained](https://www.youtube.com/watch?v=mwO6v4BlgZQ)
- [ ] (optional) code it: [makeMoE, an MoE from scratch](https://huggingface.co/blog/AviSoori1x/makemoe-from-scratch)

**self-check:** where does an MoE block sit in a transformer? what is stored in the KV cache, and what is not? why is it hard to guess the next expert?

## stage 4: llama.cpp

- [ ] [what llama.cpp is](https://www.youtube.com/watch?v=P8m5eHAyrFM)
- [ ] [running llama.cpp, GGUF and quantization](https://www.youtube.com/watch?v=5dmXGxS5_PU)
- [ ] run [Qwen3-30B-A3B](https://huggingface.co/Qwen/Qwen3-30B-A3B) on [llama.cpp](https://github.com/ggml-org/llama.cpp): 48 layers, 128 experts, 8 active per layer
- [ ] read these files in order:

| file | what is in it |
|---|---|
| `src/models/qwen3moe.cpp` | model structure |
| `src/llama-graph.cpp`, `build_moe_ffn` | routing |
| `src/llama-moe-cache.cpp` | expert cache (experimental, `--moe-cache-mib`) |
| `src/llama-kv-cache.cpp` | KV cache |

llama.cpp already has an expert cache. no predictive prefetch in the 14 December code (commit 221f47f).

**self-check:** how many expert picks happen for one token across all layers? what does the expert cache keep?

## stage 5: papers

read the abstract and introduction first. no videos exist for these.

| order | paper | why read it |
|---|---|---|
| 1 | [survey: MoE inference](https://arxiv.org/pdf/2412.14219) | the full map; see the expert offloading section |
| 2 | [MoE-Infinity](https://arxiv.org/pdf/2401.14361v3) | the base for expert caching and prefetching |
| 3 | [ProMoE](https://arxiv.org/html/2410.22134v2) | prefetching with a learned predictor; also in llama.cpp |
| 4 | [Read-ME](https://utns.cs.utexas.edu/assets/papers/neurips24-readme.pdf) | separates the router and places it in front |
| 5 | [working-set paper](https://arxiv.org/pdf/2606.21868) | prefetching slowed single-stream decoding (vLLM, RTX 3090) |
| 6 | [Bevy](https://arxiv.org/pdf/2611.04794) | on llama.cpp; fetches experts early without predicting, for concurrent requests |
| 7 | [COPE](https://arxiv.org/pdf/2610.33404) | estimates policy timings by replaying traces |

**self-check:** when does prefetching help, and when does it hurt?

## stage 6: your first experiment

- [ ] log the top-8 expert IDs of every layer with the `cb_eval` callback
- [ ] write a small simulator in C++: LRU cache vs predict-and-prefetch
- [ ] compare hit rate and load time
- [ ] discuss the results with sir, including whether prefetching is worth pursuing
- [ ] ask sir what "AUX -> small experts" in the meeting notes means
