# cpp09 - BitcoinExchange

Usage: `./btc input.txt` or with specifying a different DB-file: `./btc
input.txt -d dbfile.csv`

**Note:** This one is even working with strange things like 

```console
cat /dev/random | head -c 10000000 > moep.dat && ./btc moep.dat
```

## TODOs

- [ ] refactor:
  - remove unnecessary / obsolete / bloated stuff
  - fix / shape overall code-logic
- [ ] final tests / provide more tests
