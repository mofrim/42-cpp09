# fmaurer's Cpp09

## ex00 - BitCoinExchange

Usage: `./btc input.txt` or with specifying a different DB-file: `./btc
input.txt -d dbfile.csv`

**Note:** This one is even working with strange things like 

```console
cat /dev/random | head -c 10000000 > moep.dat && ./btc moep.dat
```

### TODOs

- [x] refactor:
  - remove unnecessary / obsolete / bloated stuff
  - fix / shape overall code-logic
- [x] final tests / provide more tests

### Milestones

- [x] v0.1: InFile class
- [x] v0.2: Date class
- [x] v0.3: CSVParser
- [x] v0.4: BitCoinExchange
- [x] v1.0: full running version
- > v1.0: bugfixes, refactoring

## ex01 - Reverse Polish Notation

[the wiki about RPN](https://en.wikipedia.org/wiki/Reverse_Polish_notation)

## ex02 - PmergeMe

- [a 42's student write-up](https://dev.to/emuminov/human-explanation-and-step-by-step-visualisation-of-the-ford-johnson-algorithm-5g91)

### Notes

- duplicates do not work with this algo, so, exclude them, error, or whatever
- `Binary Search / Insert` only works for already sorted lists of numbers!
  Meaning: it must already be possible to seperate the list into a half with
  elements smaller than the mid elem and half larger.


### A little Roadmap

1. Understand `merge-sort` -> [wiki](https://en.wikipedia.org/wiki/Insertion_sort)
2. Understand `insertion-sort` -> [wiki](https://en.wikipedia.org/wiki/Merge_sort)
3. Understand `merge-insertion-sort` -> [wiki](https://en.wikipedia.org/wiki/Merge-insertion_sort)

