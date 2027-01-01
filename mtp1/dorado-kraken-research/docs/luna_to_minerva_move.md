# luna to minerva file move (2027-01-02)

**status: in progress.** started 06:18 IST.

## why

luna (`student`) had about 121 GB free. the cross-lab raw signal download needs about 286 GB (see `/home/chayanika/Niranjan/AMR_finding_by_CB/` on luna). so big files of ours moved to minerva. nothing gets deleted outright.

## what moved

source base: `student@luna.cse.iitd.ac.in:~/`
destination base: `chirag@minerva.cse.iitd.ac.in:~/luna_backup/` (same relative paths underneath)

| path | size | state |
|---|---|---|
| `chirag_K/results/s6plus/mx` | 6.5 GB | moved, checksums matched |
| `chirag_K/results/s2_speedup_2026-09-23/outputs` | 24 GB | copying |
| `.cache/pip` | 6.9 GB | pending |
| `chirag_K/data/pod5` | 66 GB | pending |
| `chirag_K/AccuracyDrift/databases/pluspf_103gb` | 104 GB | pending |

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
