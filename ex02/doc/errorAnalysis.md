# error analysis

where it fails:

`{6, 12, 14, 24, 21, 33, 8, 41}`

to be sorted in `(5 26)`

l = 1, r = 7, elemSize = 2

wanted result: m = 5 or 3
or more generally: how can i ensure that the `m` always points to the lead num
of an elem?


1 + (((7 - 1) / elemSize) / 2)   // (7-1)/elemSize == number of elems between

-> 1 + (3 / 2) * elemSize   // would theoreically shift

-> 1 + 2 = 3 // good


1 + (7-1) / 2 = 1 + 6 / 2 = 4 bad


## next one

jakobsthal[0] = 1
jakobsthal[1] = 1
jakobsthal[2] = 3
jakobsthal[3] = 5
jakobsthal[4] = 11
jakobsthal[5] = 21
jakobsthal[6] = 43
jakobsthal[7] = 85
jakobsthal[8] = 171
jakobsthal[9] = 341
jakobsthal[10] = 683

`n=13`

`64 82 59 66 32 85 95 23 81 89 50 38 100`

{59, 66, 64, 82, 38, 50, 81, 89, 32, 85, 23, 95}
[DBG <fj depth(2)>] numOfPairs = 3, numOfPairsCeil = 4, elemSize = 2, pairSize = 4, leftOverElems = 0, leftOverNums = 1, jakDiff = 2
[DBG <fj depth(2)>] sizeOfMainChain = 4, sizeOfQueue = 2
The Main-Chain:
  (59 66)(64 82)(81 89)(23 95)
The Queue:
  (38 50)(32 85)
{59, 66, 64, 82, 81, 89, 23, 95}
[DBG <_getQueueIndices>] n = 4
[DBG <_getQueueIndices>] n = 2
[DBG <moep>] qIndices:
{9, 5, 13}

-> the `13` jakobsthal-idx is wrong!

why is it there!?!?!?!?

bc:
- pairSize == 4
- n == 13
-> numOfPairs = n / pairSize = 3
-> numOfPairsCeil = ceil(n / pairSize) = ceil(13/4) = ceil(3.2) = 4

but there is only `b_1, b_2, b_3`!


## wrong insertion

{32, 38, 50, 59, 64, 66, 81, 82, 85, 89, 95}
[DBG <_binaryInsert>] l = 0, m = 5, r = 10, idx = 12, vec[idx] = 100
{32, 38, 50, 59, 64, 66, 81, 82, 85, 89, 95}
[DBG <_binaryInsert>] l = 6, m = 8, r = 10, idx = 12, vec[idx] = 100
{32, 38, 50, 59, 64, 66, 81, 82, 85, 89, 95}
[DBG <_binaryInsert>] l = 9, m = 9, r = 10, idx = 12, vec[idx] = 100
[DBG <_binaryInsert>] targetIdx = 10
