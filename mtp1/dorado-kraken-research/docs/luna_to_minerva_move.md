# luna to minerva file move (2027-01-02)

**status: done.** 06:18 to 07:05 IST. 207 GB moved, md5 of every file matched on minerva. luna went from 128 GB free to 329 GB free.

## why

luna (`student`) had about 121 GB free. the cross-lab raw signal download needs about 286 GB (see `/home/chayanika/Niranjan/AMR_finding_by_CB/` on luna). so big files of ours moved to minerva. nothing gets deleted outright.

## what moved

source base: `student@luna.cse.iitd.ac.in:~/`
destination base: `chirag@minerva.cse.iitd.ac.in:~/luna_backup/` (same relative paths underneath)

| path | size | state |
|---|---|---|
| `chirag_K/results/s6plus/mx` | 6.5 GB | moved, checksums matched (8 files) |
| `chirag_K/results/s2_speedup_2026-09-23/outputs` | 24 GB | moved, checksums matched (48 files) |
| `.cache/pip` | 6.9 GB | moved, checksums matched (549 files) |
| `chirag_K/data/pod5` | 66 GB | moved, checksums matched (21 files) |
| `chirag_K/AccuracyDrift/databases/pluspf_103gb` | 104 GB | moved, checksums matched (18 files) |

## how it was done

script: `~/chirag_K/move_to_minerva/move.sh` on luna. for each folder: `rsync` copy, `md5sum` of every file on luna, `md5sum -c` on minerva, and only after that passes, remove the luna file. the md5 lists and `move.log` sit in the same folder.

## getting something back

run on luna (it asks for the minerva password):

```bash
cd ~
rsync -aR chirag@minerva.cse.iitd.ac.in:luna_backup/./chirag_K/AccuracyDrift/databases/pluspf_103gb .
```

swap the path after `/./` for whichever folder you need.

## watch out

- kraken2 scripts that point at `pluspf_103gb` or `data/pod5` will fail on luna until the folder is copied back.
- the old note that minerva's disk is 100% full is out of date: it had 912 GB free on this date.

## what the space is for

the 18 raw signal files are downloading into `/home/chayanika/Niranjan/AMR_finding_by_CB/crosslab_raw/` on luna (`queue.sh`, started 07:05 IST). progress is in `queue.log` and `status.txt` in that folder.

**downloads finished 09:35 IST:** all 18 files (286 GB) checksum-verified against the server. luna then had 64 GB free.

**second move, same day, 20:19 to 20:27 IST:** `chirag_K/results/merged_pod5_profiling` (36 GB, 20 files) moved the same way (`move_merged.sh`, checksums matched). luna then had 99 GB free. mam asked to leave the other folders where they are for now.

**third move, 02:14 to 02:21 IST (2027-01-03 luna time):** 224 files, about 34 GB (`move_cleanup.sh`, checksums matched): `chirag_K/results/s6plus/all.fastq` (same bytes as `cat results/per_pod5_fastq/*.fastq`) and the per-read `*output*.txt` files under `chirag_K/AccuracyDrift/runs` and `chirag_K/data/kraken_runs` (report and perf files stayed). luna then had 105 GB free. list of moved files: `cleanup.files` next to the script.

to get them all back, run on luna: `cd ~ && rsync -a --files-from=chirag_K/move_to_minerva/cleanup.files chirag@minerva.cse.iitd.ac.in:luna_backup/ ./`

**fourth move, 02:23 to 02:45 IST (2027-01-03 luna time):** 8725 files and links, about 88 GB (`move_all.sh`, checksums of all regular files matched): everything under `chirag_K/data/basecalled`, `chirag_K/AccuracyDrift/databases`, `chirag_K/results/per_pod5_fastq`, `chirag_K/results/eskape_aug`, `chirag_K/results/profiling`, `chirag_K/results/basecalling` and `chirag_K/tools/dorado`. symlinks stayed on luna. one root-owned file could not be read and stayed (`results/profiling/perf_hac_32t.data`). luna then had 189 GB free.

**this means kraken2 and dorado runs on luna will not work until the needed folders are copied back.** all of them: `cd ~ && rsync -a --files-from=chirag_K/move_to_minerva/all.files chirag@minerva.cse.iitd.ac.in:luna_backup/ ./`. one folder: use the `rsync -aR` command above with its path.
