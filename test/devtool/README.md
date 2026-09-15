# embr esp-bmgr devtool

This guy is pretty finicky.  He is designed to pull in as many boards as possible to allow you a really big cross section of testing.

This appears to result in a 2 stage requirement:

1. Seed with first-available board `esp.py bmgr -b 1`
2. Update via `esp.py update-dependencies`
3. Only then do all the boards appear `esp.py bmgr -l`

# Results

| Date      | Board             | Result    |
| -         | -                 | -         |
| 14SEP26   | m5stack_cores3    | OK        |