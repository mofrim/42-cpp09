# Ford-Johnson Examples

## Example from coding process

`7 1 5 2 3 4`

after recursion return is reached (depth = 2):

`(2 5) (1 7) (3 4)`

-> main-chain (depth = 2): (1 7) -> (2 5)
step = 4, numOfPairs = 1, pairDist = 2
sizeOfMainChain = 2

indices for printing 0, 1, 2, 3

in depth = 1 without insertion we still have

`(2 5) (1 7) (3 4)`

but now i would like to print

0, 1, 3, 5



## Example 1

Initial Sequence: `7 1 5 2 3 4`

### **depth 1**: n = 6 => floor(6/2) = 3 pairs

  `(7 1)(5 2)(3 4)`

  -> algorithm says: *make floor(n/2) pairwise comparisons*
  
  Result after depth 1 -> `(1 7)(2 5)(3 4)`

### **depth 2**: n = 3 (pairs!) => floor(3/2) = 1 pair of pairs

  `[(1 7)(2 5)] (3 4)` ... one left over

  -> make pairwise comparisons, meaning: take the larger number of each and
  sort the pairs(!) accordingly

  Result after depth 2 -> `[(2 5) (1 7)] (3 4)`

### **depth 3**: n = 1 (pair of pairs) => floor(1/2) = 0 => recursion ends


### so, still in **depth 2** but after the call to `_fordJohnson()`

=> this means at **depth 2** the recursive call to `_fordJohnson` will
immediately return, making the code the comes after it run.

=> continue with step `iii)` from the book:

- *name the elems `a_1, a_2, ... a_floor(n/2), b_1, b_2, ..., b_ceil(n/2)`*

  -> `{ b_1 = (2 5) -> a_1 = (1 7)} =: main_chain ` and `b_2 = (3 4) =: queue`

- insert the remaining `b`'s into the main_chain, i.e. `b_2`, using binary
  insertion following *Jakobsthal order*. 

  **=> so, my binary insertion algorithm has to work on arbitrary large
  recursive pairs!**

Result on this depth-level: **Now it is getting interesting...**
the sequence `{b_1 -> a_1}` is already sorted. So we have to insert `b_2 = (3
4)` using *binary search*. 

But this needs 2 comparisons, IMHO?!

1. `b_2 < b_1` if so, insert before `b_1`.
2. but if it wasn't, at this point we cannot know if `b_2` was bigger than `a_1`
3. so it might happen that we still would have to compare `b_2 < a_1`

but that's `binaryInsert()`'s problem to solve.

So, tl;dr: after this level we will end up with:

`(3 4)(2 5)(1 7)`

program flow will **leave recursion level 2** now and return to **level 1**...

### back at **depth 1** again: n = 6, after the `_fordJohnson()`

 `X = 3 4 2 5 1 7`

 (`(2 5)(1 7)(3 4)`)

-> apply step `iii)` from the book:

1. make pairs:

  `b_1 = 3 -> a_1 = 4`
  `b_2 = 2 -> a_2 = 5`
  `b_3 = 1 -> a_3 = 7`

2. build the `main_chain`:

  `b_1 -> a_1 -> a_2 -> a_3` = `3 -> 4 -> 5 -> 7`

3. what is in the queue?

  `b_2, b_3` = `2, 1`

4. binary-insert `b_2` and `b_3` following **Jakobsthal-numbers ordering**:

  1) `b_3 = 1` => `X = 1 3 4 5 7`
  2) `b_2 = 2` => `X = 1 2 3 4 5 7`

Done.

Now just implement this :)


## Learnings / Questions / Conclusions

### How to implement the `pairing`?

1. definitely the `binaryInsert()` will need the depth as a param so it will
   "know" how many numbers belong to a pair and can carry them along

   so it is:

   ```cpp
   void _binaryInsert(container, elem, depth);
   ```

2. there also has to be a loop following the Jakobsthal-numbers like

  ```cpp
  for(int j = _jakobsthal(ceil(n/2)); j > _jakobsthal(ceil(n/2)-1); j--)
   _binaryInsert(container, elem[j], depth);
  ```

  but the elem has to be selected according to the depth!!!


### ... nice. But how to deal with those indices?

First of all: i really would like to work in-place in the _vecNums vector
  f.ex.

Let's analyze which elems in the vector will be used at which level, for
  comparison.

**depth = 1**: we have pairs. so, if our array-size `n = 9`, for array name `A`,
 we end up with pairwise sorted `A[1], A[3], A[5], A[7]`
=> we get `floor(n/2) = 4` pairs here
=> step size:  `2`
=> indices we need to compare for swapping: 1->0, 3->2, 5->4, ...

**depth = 2**:we have pairs of pairs, and `n = 4` => `2` pairs of pairs. indices
to compare `A[3], A[7]`
f.ex. `[(1 5)(2 6)][(3 9)(4 8)]...`
=> step size: `4`
=> indices we need to compare for swapping: 3->1, 7->5, ...

**depth = 3**: we would get one pair of pairs of pairs
which is `A[7]`
f.ex. `{[(1 5)(2 6)][(4 8)(3 9)]}`
=> step size `8`
=> indices we need to compare for swapping: 7->3


=> hence, the step size seems to be increasing with `2^depth` and when swapping
a elem of a certain depth level the lead-index `i` and all the elem left of it,
within step size, will have to swapped.

### ... how can that look like in code?

```cpp
int step = pow(2, depth);
int PairDist = pow(2, depth - 1);
for(int i = step - 1; i < _size; i += step)
{
  if (A[i] < A[i - PairDist])
    _pairSwap(i, PairDist)
}

...

void _pairSwap(i, PairDist)
{
  u32 tmp;
  for(int k = 0; k < PairDist)
  {
    tmp = A[i - k];
    A [i - k] = A[i - PairDist - k];
  }
}
```

## The insertion part using Jakobsthal-numbers


