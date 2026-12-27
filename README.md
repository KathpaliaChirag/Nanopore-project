<div align="center">

# Nanopore Project
*from Kraken2 to MoE: beating the memory wall*

**making DNA-based infection ID faster by fixing the real bottleneck: waiting on memory**

*Chirag Kathpalia Â· supervised by Prof. Kolin Paul*

`MTP 1: complete, graded 10/10` &nbsp;Â·&nbsp; `MTP 2: started, reading phase`

</div>

---

## the short version

i spent MTP 1 making software that identifies bacteria from DNA run faster. the main thing i learned is that the code was not slow because the maths was hard. it was slow because it kept **waiting for data to arrive from memory**.

MTP 2 takes that same lesson to a much hotter topic: large language models built from many small "expert" networks. same problem, new setting. the question is no longer *which k-mer do i fetch*, it is *which expert do i fetch, and when*.

this README tells the whole story: what MTP 1 was, what i found, why that leads to MTP 2, and what i will look into next. no machine learning or biology background needed. every term is explained the first time it shows up.

![the MTP 1 pipeline](figures/fig1_pipeline.svg)

---

## part 1: what MTP 1 was

### the problem in plain words

when a patient has a serious infection, doctors want to know **which bacteria** are in the sample, fast. a nanopore sequencer reads the DNA straight from the sample. software then has to work out which species those DNA reads came from. the dangerous hospital bacteria are called **ESKAPE** pathogens, and they were the target.

the pipeline has two steps:

| step | tool | what it does | runs on |
|---|---|---|---|
| 1 | **Dorado** | turns the raw electrical signal into DNA letters (basecalling) | GPU |
| 2 | **Kraken2** | decides which species each piece of DNA belongs to | CPU |

Kraken2 works by chopping each read into short pieces called **k-mers** and looking each one up in a giant table (a hash table) of known species. millions of reads, hundreds of millions of lookups.

### the thing i got wrong first

my first guess was the usual one: *"this is a lot of computation, so we need faster computation."* that guess was wrong.

profiling showed Kraken2 is **memory-bound**. the processor does almost nothing most of the time. it sits idle while a lookup travels out to main memory (DRAM) and comes back. a lookup into a table that is gigabytes big is a cache miss almost every time, and one miss costs hundreds of cycles of doing nothing.

![what memory-bound looks like](figures/fig2_memory_bound.svg)

> **analogy.** a chef who cooks in two seconds but walks to a warehouse across town for every ingredient. making the chef faster changes nothing. you fix the walking.

### what i built and found

- **a k-mer cache.** in a run, **90.7% of lookups repeat a k-mer already seen** (32.8M unique out of 351.8M total). a small cache next to the CPU catches those repeats before they ever reach DRAM. clinical samples are dominated by a few species, so repeats are the rule.
- **a smaller database (cell-width reduction).** shrinking each table cell from 32 bits to 24 or 16 bits cuts the database by 25% or 50%. 24-bit is lossless. 16-bit needs a confidence threshold to stay accurate. a formula for the false-positive rate predicts a sharp accuracy cliff at about 13 check bits, and a 1,728-run sweep across hardware confirmed it (joint report with Chirag Suthar).
- **a cache simulator study.** i used the Sniper simulator to study how cache associativity changes behaviour, so the design is not tied to one machine.
- **a pipeline speedup, and an honest surprise.** a series of fixes took stock Kraken2 **1.8x to 4.4x faster** on a large run and **10x to 17x faster** on small read counts, with byte-identical output in every tested case. when i ablated the pieces, the 4-way cache was **not** the cause. the real wins came from fixing the pipeline, the database load and huge pages. memory-mapping the database (`-M`) alone was worth 12 to 14x on large databases. i kept those results because they were measured, even though they contradicted what i expected.

![the k-mer cache idea](figures/fig3_cache_idea.svg)

*caveat: these numbers come from one machine with a warm cache, so treat them as findings from that setup, not universal constants.*

### where everything lives

all of MTP 1 is archived in [`mtp1/`](mtp1/). start with [`mtp1/README.md`](mtp1/README.md).

| folder | what it holds |
|---|---|
| [`mtp1/dorado-kraken-research/`](mtp1/dorado-kraken-research/) | profiling, patches, the cell-width report, MTP 1 meeting minutes |
| [`mtp1/cache_simulation/`](mtp1/cache_simulation/) | the Sniper simulator work |
| [`mtp1/plan_paper/`](mtp1/plan_paper/) | the paper-push build and `command_log.md`, a receipt of every command run |
| [`mtp1/planning/`](mtp1/planning/) | weekly plans and idea notes |
| [`mtp1/reports/`](mtp1/reports/) | summer, week, and end-term reports |
| [`mtp1/presentations/`](mtp1/presentations/) | slide decks |
| [`mtp1/MAMBA_MHA_EXPLAINER.md`](mtp1/MAMBA_MHA_EXPLAINER.md) | a paused side direction (Mamba as attention), kept with its `assets/` |

---

## part 2: why MTP 2, and why now

at the 13 Oct meeting (10:30 am, notes in [`meeting_minutes.md`](meeting_minutes.md)) sir said it directly: **latency was the bottleneck**, and the same tools, prefetching and smart caching, apply somewhere bigger. his chosen setting is **MoE language models**, explicitly *generic MoE, not kraken2*.

### MoE, from zero

a normal language model runs *all* of its numbers for every word it reads. a **Mixture of Experts (MoE)** model is split into many small networks called **experts**, and a small **router** picks only a few of them for each token (a token is a small piece of text).

![a Mixture-of-Experts layer and where the experts live](figures/fig4_moe.svg)

the model sir named has **128 experts per layer and uses the top 8**. that is a 30-billion-parameter model that behaves, per token, like a much smaller one. cheap to compute, which is why MoE is popular.

### the memory problem (this is the same story again)

all 128 experts must live somewhere, and they are huge. **they do not all fit in fast memory** (GPU memory). the rest sit in slower memory (CPU DRAM or disk). the router only tells you which experts it needs *at the moment it decides*, and by then it is too late: the model stops and waits while the chosen expert is copied in.

| | MTP 1 (Kraken2) | MTP 2 (MoE) |
|---|---|---|
| the thing being fetched | a table cell for a k-mer | an expert's weights |
| where it waits | DRAM | slow memory to GPU |
| what a miss costs | hundreds of idle cycles | the whole model stalls |
| the two levers | cache it, prefetch it | cache it, prefetch it |
| the hard part | repeats are skewed toward dominant species | picking the next expert is hard to predict |

![why prefetching could help](figures/fig5_prefetch_timeline.svg)

> **the one-line version of sir's idea:** if a small network in front can guess the two or three experts a token is most likely to use, we can start loading them before the router even finishes. keep the likely ones in fast memory. this is the "quick and dirty estimate" on page 1 of the notes.

---

## part 3: what i will look into

two questions, straight from the meeting:

1. **predict and prefetch.** can we guess which experts are coming next, early enough to load them in time? and when does that guess *hurt* instead of help? (one paper on my list found prefetching actually slowed single-stream decoding, so this is a real open question, not a given.)
2. **what should the cache hold?** what belongs in the expert cache and the KV cache (the saved attention data for earlier tokens), and what should be thrown out first?

**the plan**, in order:

![the MTP 2 roadmap](figures/fig6_roadmap.svg)


| stage | what | where |
|---|---|---|
| 1. study | ML basics, transformers, MoE, KV cache, llama.cpp, seven papers | [`reading_list.md`](reading_list.md) |
| 2. look inside a real model | run Qwen3-30B-A3B (48 layers, 128 experts, 8 active) on llama.cpp and read its routing and cache code | `reading_list.md`, stage 4 |
| 3. record real behaviour | log the top-8 expert IDs for every layer on real text | stage 6 |
| 4. simulate | a small C++ simulator comparing an LRU cache against predict-and-prefetch, measuring hit rate and load time | stage 6 |
| 5. decide | take the numbers to sir and decide whether prefetching is worth building into llama.cpp | next meeting |

the code base is **llama.cpp**, an open-source engine for running language models. changes would go in its routing layer and its KV layer. it already has an experimental expert cache, but i saw no predictive prefetch in the 14 December code, so that gap is what i am aiming at.

**method note.** i did the same thing in MTP 1: measure first, simulate before building, and report results that contradict my guess. the Sniper work and the ablation that cleared the 4-way cache are why i trust that order.

**where things stand:** reading phase. sir asked me to start initial study and reading. next meeting is **28 Dec**, when sir is back. open question for him: what does "AUX -> small experts" in the notes mean?

---

## map of this repo

```
Nanopore-project/
â”œâ”€â”€ README.md              you are here
â”œâ”€â”€ reading_list.md        MTP 2 study plan, stage by stage, with self-checks
â”œâ”€â”€ notes/                 one notes file per reading-list video, headings link to video timestamps
â”œâ”€â”€ meeting_minutes.md     MTP 2 meeting notes (13 Oct kickoff, more to come)
â”œâ”€â”€ meeting_images/        scans of sir's handwritten meeting notes
â”œâ”€â”€ CLAUDE.md              guidance for the Claude Code assistant
â””â”€â”€ mtp1/                  everything from MTP 1, archived
```

new MTP 2 plans, code, and reports go in the repo root next to these files.

## glossary

| word | meaning |
|---|---|
| **k-mer** | a short fixed-length piece of a DNA read |
| **hash table** | a lookup table that finds an entry by computing where it lives |
| **cache miss** | the data was not in the fast nearby memory, so the CPU waits for DRAM |
| **memory-bound** | speed is limited by waiting on memory, not by computation |
| **prefetch** | loading data before it is asked for |
| **token** | a small piece of text a language model reads |
| **expert** | one small neural network inside an MoE model |
| **router** | the small network that picks which experts handle a token |
| **KV cache** | saved attention data for earlier tokens, so they are not recomputed |
| **llama.cpp** | open-source program for running language models locally |

## conventions

- paths written inside old MTP 1 documents (like `reports/SUMMER_REPORT.md`) are relative to `mtp1/`. prepend `mtp1/` when opening them from the repo root.
- raw sequencing data, large binaries and benchmark dumps are git-ignored, see `.gitignore`.






