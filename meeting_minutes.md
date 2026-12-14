# MTP 2 meeting minutes

MTP 1 minutes live in `mtp1/dorado-kraken-research/docs/meeting_minutes.md` (Meetings 1 to 13).

---

## MTP 2 kickoff meeting - 13 Oct, 10:30 am

attendees: sir, Suthar, Kathpalia. handwritten notes (3 pages) are in `meeting_images/13oct_page1.webp` to `13oct_page3.webp`.

### what sir said (transcribed from the notes, in order)

page 1
- memory performance improvement: latency was the bottleneck
- prefetching
- MoE: small kernels / expert / engine
- 6 species -> neural network. which 6 to send to?
- 6 species: a small network in front of the experts
- quick / dirty estimate: send to the two it thinks are most likely
- keep things in DRAM

page 2
- size of model
- generic MoE, not kraken2
- AUX -> small experts
- simplest model: open weight, open source, 30B parameter model
- 128 experts -> top 8
- network in front (routing layer in front). the token parsed goes to the router (token state)
- what to get and when to get (the caching thing). before the routing layer, the input token goes through

page 3
- standard KV cache
- (1) choice of which expert to come in
- (2) how do you improve performance "no" by better implementation of KV cache (probably "not by")
  - 1: predict and prefetch
  - 2: what would the KV cache contain
- MoE (simulators): will have to make changes on the routing layer and the KV layer
- llama.cpp will be the code base

### what it means (ck's reading, plain words)

- the kraken2 cache work from MTP 1 had one lesson: latency to memory is the bottleneck, not compute. MTP 2 moves the same idea to MoE language models.
- an MoE model has many small networks (experts). each token only uses a few, but not all experts fit in fast memory. loading the right expert late stalls the model. so the problem is: **which expert to load, and when**.
- the "6 species" example is the analogy: a small network in front decides which of 6 experts to send to. for a quick estimate, just pick the two it thinks are most likely and keep those in DRAM.
- the real target is a generic open MoE, not kraken2: a 30B open-weight model with 128 experts, top 8 active per layer. this matches Qwen3-30B-A3B (48 layers, 128 experts, 8 active).
- two questions to answer: (1) can we predict the next experts and prefetch them? (2) what should the cache hold (the expert-cache / KV-cache side)?
- code base is llama.cpp. changes go in the routing layer and the KV layer. a simulator is the first tool, same pattern as the Sniper work in MTP 1.

### decisions

- start with initial study and reading. the reading list is the Claude Doc "MTP2 reading list: MoE from zero" (https://claude.ai/artifact/HQMAS4nvkg8kqKft52fQuH), includes ML basics as suggested by ma'am.
- first experiment after reading: log top-8 expert IDs per layer in llama.cpp, then a small C++ simulator comparing LRU vs predict-and-prefetch.

### next meeting

28 Dec, when sir is back.

### open items

- ask sir what "AUX -> small experts" means (also the last item in the reading list doc).
- ask sir if prefetching is even worth pursuing, since a 2026 paper in the reading list found prefetching slowed single-stream decoding.
