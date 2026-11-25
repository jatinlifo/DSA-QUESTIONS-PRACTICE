## 1. What is Rolling Hash?
Rolling Hash is a hashing technique used to calculate the hash of a fixed-size window efficiently.

# Instead of calculating the hash from scratch for every new window, we update the previous hash by:
1. Removing the outgoing element.
2. Shifting the remaining hash using multiplication.
3. Adding the incoming element.

It is commonly used in:
- String matching.
- Pattern searching.
- Duplicate substring detection.
- Duplicate subarray detection.

2. Basic Concept
Suppose we have:
Array = [1, 2, 3, 4, 5]
Window size (k) = 3
Base = 10


Our windows will be:
[1, 2, 3]
[2, 3, 4]
[3, 4, 5]


We calculate the first window hash:
\[
hash = 1 \times 10^2 + 2 \times 10^1 + 3
\]

\[
hash = 123
\]

For the next window [2, 3, 4], we don't calculate everything again.

We update the previous hash.
## 3. Important Formulas
A. Initial Hash
\[
hash = hash \times base + value
\]

B. Power Calculation
\[
power = base^{k-1}
\]

-- C. Rolling Hash Update

First, remove the outgoing element:
\[
hash = hash - oldValue \times power
\]

Then shift the remaining elements:
\[
hash = hash \times base + newValue
\]

## 4. Dry Run
ARRAY = [1, 2, 3, 4, 5] · K = 3 · BASE = 10
First window: [1, 2, 3]
\[
hash = 1(100)+2(10)+3 = 123
\]


Second window: [2, 3, 4]

Remove 1 × 100:
\[
123 - 100 = 23
\]

Shift and add 4:
\[
23 \times 10 + 4 = 234
\]

New hash = 234

Third window: [3, 4, 5]

Remove 2 × 100:
\[
234 - 200 = 34
\]

Shift and add 5:
\[
34 \times 10 + 5 = 345
\]

New hash = 345

## 5. Important Variables
Variable	Meaning
base	Number used to calculate hash
k	Window size
power	base^(k-1)
hash	Current window hash
oldVal	Element leaving the window
newVal	Element entering the window

## 6. Time Complexity
Suppose array size is n and window size is k.
Approach	Time Complexity
Recalculate every window	O(n × k)
Rolling Hash	O(n)

- Initial hash calculation: O(k)
- Each window update: O(1)
- Total: O(n)
7. Important Points to Remember
1. Rolling Hash works efficiently with fixed-size windows.
2. power = base^(k-1).
3. Always remove the outgoing element first.
4. Multiply the remaining hash by base.
5. Add the incoming element.
6. Hash collisions are possible: different windows can have the same hash.
7. Verify actual elements if correctness depends on equality.
8. Use long long and modulo to control overflow.
9. Two different hash functions can reduce collision probability.