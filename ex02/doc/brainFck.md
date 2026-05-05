# Brain FCK


- in `qIndices` i have the indices to all the queue elems **inside** the full
  container!

- they are related to the real jakobsthal numbers via

      j = ((x - elemSize + 1) / pairSize) + 1


## now my idea was...

- construct the `queue` vector containing the queue-elems in normal ascending
  order like `b_1, b_2, ...`

- make the `qIndices` vec contain **not** the indices from `vec` but the idxs
  that map correctly to the elems from `queue`

- which would that be, very correctly? say we have the jak-idxs: `3 2 5 4 8 7 6`
  in order this would just be `2 3 4 5 6 7 8`. this corresponds to the
  queue-elems `b_2 b_3 ...`

- but the queue only contains the elems `queue[0] = b_2, queue[1] = b_3, ...`

- I.E., the `qIndices` must be shifted to `0` by subtracting `2` -> `qIndices = 1 0 3 2 ...`

- the main-chain looks like this: `b_1 a_1 a_2 a_3`

- we KNOW that `b_1 < a_1, b_2 < a_2` **if and only if** a `b_i` is not an
  leftOverElem!!! because then it can fit in anywhere. it can be even bigger
  than `a_max`. the situation as a diagram would be

  `b_1 -> a_1, b_2 -> a_2, b_3 -> a_3, b_4 -> ????`

## so how do we treat the leftOverElem ?!? and how do we find the right index to start from

what i would like to have is:

- we iterate over the qIndices -> `idx`
- `queue[idx]` would be the elem to insert. (so far there is no benefit compared
  to my so-far-solution using the mapped idxs.)
- now i need to look up where to start comparing in `mainChain`
- the only way i see here for achieving this, is by keeping track of the `a_i`
  lead number that corresponds to the `b_i` that is about to be inserted.
- then we will have to lookup which index the `a_i` currently has got in
  `mainChain` and from there start the comparison
- !! if we have a leftOverElem and the current qIdx is the maximum value ->
  maxIdx will be mainChain.size() - 1 !!
- another very cruxy thing is: we really would have to start comparing one elem
  **before** the corresponding `a_i`. so there is plenty of space for problems here

## how to find the mainChain-idx
