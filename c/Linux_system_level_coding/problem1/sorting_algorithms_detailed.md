# Sorting Algorithms Made Easy

Open `sorting_visualization.html` in a browser if you want to watch the numbers move with animations.
It shows each sorting algorithm step by step with bars, colors, and play buttons.

This guide is written so a beginner can understand the idea in one look.
Think of sorting like making children stand in a line from the smallest number to the biggest number.

Example:

```text
Messy line:  [5, 2, 4, 1, 3]
Sorted line: [1, 2, 3, 4, 5]
```

We will use very simple words:

- `compare` = check which number is bigger
- `swap` = two numbers change places
- `shift` = move a number right to make space
- `sorted part` = the numbers that are already in the correct order
- `unsorted part` = the numbers we still need to fix

## One-Glance Cheat Sheet

| Algorithm | Picture in Your Head | Best When | Extra Memory | Easy to Code |
| --- | --- | --- | --- | --- |
| Insertion Sort | Put one card into the right place in your hand | Very small arrays, nearly sorted arrays | No | Very easy |
| Heap Sort | Keep the biggest item on top, move it to the end | Need in-place sort, want guaranteed speed | No | Medium |
| Shell Sort | Fix far-away mistakes first, then close ones | Want in-place and usually faster than insertion | No | Easy |
| Counting Sort | Count how many of each number you have | Small number range | Yes | Easy |
| Radix Sort | Sort by last digit, then next digit | Non-negative integers with digits | Yes | Medium |
| TimSort | Sort small groups, then join the groups | Real-world or nearly sorted data | Yes | Medium to hard |
| Gnome Sort | Walk forward, step back after a mistake | Tiny simple programs | No | Very easy |
| Bubble Sort | Big numbers float to the end | Teaching and tiny input | No | Very easy |

## The Same Story for Every Sort

Imagine children holding number cards:

```text
[7, 3, 5, 1]
```

Our job is simple:

1. Look at numbers.
2. Move them until small numbers are on the left.
3. Keep going until the line becomes:

```text
[1, 3, 5, 7]
```

## 1. Insertion Sort

### Child picture

You are holding cards in your hand.
You pick one new card and slide it into the correct place.

### Tiny movie

```text
Start: [5, 2, 4, 1]

Take 2:
[5, 2, 4, 1]
  2 is smaller than 5, so move 5 right
[2, 5, 4, 1]

Take 4:
[2, 5, 4, 1]
  4 is smaller than 5, so move 5 right
[2, 4, 5, 1]

Take 1:
[2, 4, 5, 1]
  move 5 right
  move 4 right
  move 2 right
[1, 2, 4, 5]
```

### What is happening

- Left side is already sorted.
- Pick one number from the right.
- Move bigger numbers right.
- Drop the picked number into the empty spot.

### Step-by-step to code

1. If `n <= 1`, stop.
2. Start from index `1`.
3. Save `arr[i]` in a variable called `key`.
4. Look left using `j = i - 1`.
5. While `j >= 0` and `arr[j] > key`:
   move `arr[j]` to `arr[j + 1]`
   then do `j--`
6. Put `key` into `arr[j + 1]`.
7. Repeat for all elements.

### Code shape

```c
for (int i = 1; i < n; i++) {
    int key = arr[i];
    int j = i - 1;

    while (j >= 0 && arr[j] > key) {
        arr[j + 1] = arr[j];
        j--;
    }

    arr[j + 1] = key;
}
```

### Remember it like this

`Insertion Sort = pick one card, slide it into the right place.`

### Good and bad

- Good for very small arrays.
- Good when the array is already almost sorted.
- Bad for big arrays because it can become slow.

## 2. Heap Sort

### Child picture

Imagine a toy mountain.
The biggest toy must always stay at the top.
Each time, take the biggest toy from the top and place it at the end of the line.

### What is a heap

A max heap means:

- parent is bigger than left child
- parent is bigger than right child

Like this:

```text
      9
    /   \
   7     5
  / \
 3   1
```

Top is the biggest.

### Tiny movie

```text
Start array: [4, 10, 3, 5, 1]

Build max heap:
[10, 5, 3, 4, 1]

Take biggest 10 and move it to the end:
[1, 5, 3, 4, 10]

Fix heap again:
[5, 4, 3, 1, 10]

Take biggest 5 and move it to the end:
[1, 4, 3, 5, 10]

Fix heap again:
[4, 1, 3, 5, 10]
```

Keep repeating until done.

### Big idea

1. Build a max heap.
2. Biggest number is now at index `0`.
3. Swap it with the last unsorted element.
4. Shrink the heap.
5. Fix the heap again.
6. Repeat.

### Step-by-step to code

1. Write a `swap` function.
2. Write a `heapify` function.
3. `heapify` checks one parent and its children.
4. If one child is bigger, swap with the bigger child.
5. Continue fixing downward.
6. Build the heap by calling `heapify` from the last parent back to `0`.
7. Then keep moving the root to the end.

### Important formulas

- left child = `2 * i + 1`
- right child = `2 * i + 2`
- last parent = `(n / 2) - 1`

### Code shape

```c
for (int i = (n / 2) - 1; i >= 0; i--) {
    heapify(arr, n, i);
}

for (int end = n - 1; end > 0; end--) {
    swap(&arr[0], &arr[end]);
    heapify(arr, end, 0);
}
```

### Remember it like this

`Heap Sort = keep the biggest number on top, then move it to the end.`

### Good and bad

- Good when you want no extra array.
- Good when you want guaranteed `O(n log n)`.
- Bad if you need stable sorting.
- Harder to understand than insertion or bubble sort.

## 3. Shell Sort

### Child picture

Do not fix only neighbors at first.
First fix children who are standing far apart.
Then fix closer ones.
At the end, fix neighbors.

### Why this helps

If a very small number is far to the right, insertion sort moves it slowly.
Shell sort lets it jump left faster.

### Tiny movie

Use:

```text
[9, 4, 7, 3, 8, 2]
```

First use `gap = 3`.
Now compare numbers 3 places apart.

Group 1:

```text
Indices 0, 3 -> [9, 3] -> becomes [3, 9]
```

Group 2:

```text
Indices 1, 4 -> [4, 8] -> stays [4, 8]
```

Group 3:

```text
Indices 2, 5 -> [7, 2] -> becomes [2, 7]
```

Array becomes:

```text
[3, 4, 2, 9, 8, 7]
```

Now reduce gap to `1`.
That final pass acts like insertion sort:

```text
[3, 4, 2, 9, 8, 7] -> [2, 3, 4, 7, 8, 9]
```

### Big idea

1. Start with a big gap.
2. Sort elements that are far apart.
3. Make the gap smaller.
4. Repeat.
5. Final gap `1` finishes the sorting.

### Step-by-step to code

1. Set `gap = n / 2`.
2. While `gap > 0`:
3. Start from `i = gap`.
4. Save `arr[i]` into `temp`.
5. Move backwards by `gap` while bigger values are found.
6. Insert `temp` in the correct place.
7. After the full pass, do `gap = gap / 2`.

### Code shape

```c
for (int gap = n / 2; gap > 0; gap /= 2) {
    for (int i = gap; i < n; i++) {
        int temp = arr[i];
        int j = i;

        while (j >= gap && arr[j - gap] > temp) {
            arr[j] = arr[j - gap];
            j -= gap;
        }

        arr[j] = temp;
    }
}
```

### Remember it like this

`Shell Sort = fix far-away mistakes first, then close mistakes.`

### Good and bad

- Good because it uses no extra array.
- Usually faster than insertion sort.
- Hard to explain perfectly because speed depends on the gap choice.

## 4. Counting Sort

### Child picture

Imagine boxes labeled:

```text
0 1 2 3 4 5
```

Every time you see a number, put one stone in that number's box.
At the end, read the boxes from left to right.

### Tiny movie

```text
Array: [4, 2, 2, 1, 3]
```

Count each number:

```text
0 -> 0 times
1 -> 1 time
2 -> 2 times
3 -> 1 time
4 -> 1 time
```

Write numbers back:

```text
[1, 2, 2, 3, 4]
```

### Big idea

- Do not compare numbers with each other.
- Just count how many times each number appears.
- Then rebuild the sorted array.

### Step-by-step to code

1. Find the biggest value, call it `max_value`.
2. Create a `count` array of size `max_value + 1`.
3. Fill `count` with zeros.
4. For every number in `arr`, do:

```c
count[arr[i]]++;
```

5. Walk through the `count` array from `0` to `max_value`.
6. If `count[value]` is `3`, write that value three times into `arr`.

### Code shape

```c
int max_value = arr[0];
for (int i = 1; i < n; i++) {
    if (arr[i] > max_value) {
        max_value = arr[i];
    }
}

int *count = calloc(max_value + 1, sizeof(int));

for (int i = 0; i < n; i++) {
    count[arr[i]]++;
}

int index = 0;
for (int value = 0; value <= max_value; value++) {
    while (count[value] > 0) {
        arr[index++] = value;
        count[value]--;
    }
}
```

### Remember it like this

`Counting Sort = count first, write later.`

### Good and bad

- Very fast if the number range is small.
- Great for non-negative integers like `0` to `100`.
- Bad if the biggest number is huge, like `10000000`.
- This simple version is for non-negative numbers.

## 5. Radix Sort

### Child picture

Do not sort whole numbers at once.
Sort by one digit at a time.

Like this:

1. sort by the last digit
2. sort by the tens digit
3. sort by the hundreds digit

### Tiny movie

Use:

```text
[21, 13, 45, 11]
```

Sort by ones digit:

```text
21 -> 1
13 -> 3
45 -> 5
11 -> 1
```

After sorting by ones digit:

```text
[21, 11, 13, 45]
```

Now sort by tens digit:

```text
21 -> 2
11 -> 1
13 -> 1
45 -> 4
```

After sorting by tens digit:

```text
[11, 13, 21, 45]
```

Done.

### Very important rule

When two numbers have the same current digit, keep their old order.
This is called `stable` sorting.

### Big idea

- Sort by ones place.
- Then tens place.
- Then hundreds place.
- Keep going until there are no more digits.

### Step-by-step to code

1. Find `max_value`.
2. Start with `exp = 1`.
3. Current digit is:

```c
(arr[i] / exp) % 10
```

4. Use counting sort on that digit.
5. Multiply `exp` by `10`.
6. Repeat while `max_value / exp > 0`.

### Code shape

```c
for (int exp = 1; max_value / exp > 0; exp *= 10) {
    counting_sort_by_digit(arr, n, exp);
}
```

### Remember it like this

`Radix Sort = sort by one digit at a time.`

### Good and bad

- Good for non-negative integers.
- Good when many numbers have a limited number of digits.
- Needs extra memory.
- You must write the digit-counting step carefully.

## 6. TimSort

### Child picture

First clean small piles.
Then join the clean piles together.

### Honest note

Real TimSort is a smart, advanced algorithm used in real software.
The full version is bigger and more complex.

For learning, use a simpler TimSort-style idea:

1. cut the array into small parts
2. sort each small part with insertion sort
3. merge the parts together

### Tiny movie

```text
Start: [5, 1, 4, 2, 8, 3, 7, 6]
```

Split into two small runs:

```text
[5, 1, 4, 2]   [8, 3, 7, 6]
```

Sort each run:

```text
[1, 2, 4, 5]   [3, 6, 7, 8]
```

Merge them:

```text
[1, 2, 3, 4, 5, 6, 7, 8]
```

### Big idea

- Small groups are easy to sort with insertion sort.
- After each small group is sorted, merging joins them into one big sorted array.

### Step-by-step to code

1. Choose a run size like `32`.
2. Sort each run with insertion sort.
3. Merge run 1 and run 2.
4. Merge run 3 and run 4.
5. Then merge the bigger merged runs.
6. Keep doubling the merge size.

### Code shape

```c
for (int left = 0; left < n; left += RUN) {
    insertion_sort_range(arr, left, right);
}

for (int size = RUN; size < n; size *= 2) {
    merge_pairs_of_runs(...);
}
```

### Remember it like this

`TimSort = sort small groups first, then join the groups.`

### Good and bad

- Very good for real-world data.
- Very good when data is already partly sorted.
- Needs extra memory for merging.
- Harder than the simple sorts.

## 7. Gnome Sort

### Child picture

A little helper walks along the line.
If two children are in the wrong order, the helper swaps them and steps back.

### Tiny movie

```text
Start: [4, 2, 3, 1]
```

Check `4` and `2`:

```text
wrong -> swap
[2, 4, 3, 1]
```

Move forward.
Check `4` and `3`:

```text
wrong -> swap
[2, 3, 4, 1]
```

Move forward.
Check `4` and `1`:

```text
wrong -> swap
[2, 3, 1, 4]
```

Step back.
Check `3` and `1`:

```text
wrong -> swap
[2, 1, 3, 4]
```

Step back.
Check `2` and `1`:

```text
wrong -> swap
[1, 2, 3, 4]
```

Done.

### Big idea

- Walk forward if things look good.
- If not, swap and take one step back.
- Keep doing that until the whole line is fixed.

### Step-by-step to code

1. Start `index = 1`.
2. If `arr[index] >= arr[index - 1]`, move forward.
3. If not, swap them and move back.
4. If you reach `index == 0`, move to `1` again.
5. Stop when `index == n`.

### Code shape

```c
int index = 1;

while (index < n) {
    if (index == 0 || arr[index] >= arr[index - 1]) {
        index++;
    } else {
        swap(&arr[index], &arr[index - 1]);
        index--;
    }
}
```

### Remember it like this

`Gnome Sort = walk forward, swap, step back, try again.`

### Good and bad

- Tiny code.
- Easy to explain.
- Slow for big arrays.

## 8. Bubble Sort

### Child picture

Big bubbles float upward in water.
Here, the biggest number floats to the end of the array after each pass.

### Tiny movie

```text
Start: [5, 1, 4, 2]
```

Pass 1:

```text
compare 5 and 1 -> swap -> [1, 5, 4, 2]
compare 5 and 4 -> swap -> [1, 4, 5, 2]
compare 5 and 2 -> swap -> [1, 4, 2, 5]
```

Now `5` is at the end.

Pass 2:

```text
compare 1 and 4 -> no swap
compare 4 and 2 -> swap -> [1, 2, 4, 5]
```

Done.

### Big idea

- Compare neighbors.
- Swap if left is bigger than right.
- After one full pass, the biggest unsorted value reaches the end.

### Step-by-step to code

1. Run passes from left to right.
2. In each pass, compare neighboring elements.
3. Swap if needed.
4. Keep a `swapped` flag.
5. If one pass makes no swaps, stop early.

### Code shape

```c
for (int pass = 0; pass < n - 1; pass++) {
    int swapped = 0;

    for (int j = 0; j < n - 1 - pass; j++) {
        if (arr[j] > arr[j + 1]) {
            swap(&arr[j], &arr[j + 1]);
            swapped = 1;
        }
    }

    if (!swapped) {
        break;
    }
}
```

### Remember it like this

`Bubble Sort = the biggest number floats to the end each round.`

### Good and bad

- Very easy to learn.
- Good for teaching.
- Slow for big arrays.

## Which One Should I Pick

If you want the fastest choice for tiny data:

- use `Insertion Sort`

If you want no extra memory:

- use `Heap Sort` or `Shell Sort`

If numbers are small and non-negative:

- use `Counting Sort`

If numbers are non-negative and have many digits:

- use `Radix Sort`

If data is already partly sorted:

- use `TimSort` style

If you want the easiest teaching examples:

- use `Bubble Sort` or `Gnome Sort`

## Fast Memory Trick

Remember the algorithms like stories:

- `Insertion` = put one card in the right place
- `Heap` = biggest stays on top
- `Shell` = fix far, then near
- `Counting` = count first
- `Radix` = sort by digits
- `TimSort` = sort small groups, then merge
- `Gnome` = walk, swap, step back
- `Bubble` = biggest floats to the end

## If You Want to Code Them in C

Most of these functions look like:

```c
void sort_name(int *arr, int n);
```

Helpful helper functions:

```c
void swap(int *a, int *b);
void print_array(int *arr, int n);
```

Simple safety checks:

```c
if (arr == NULL || n <= 1) {
    return;
}
```

## Best Starting Order for Learning

Learn them in this order:

1. `Insertion Sort`
2. `Bubble Sort`
3. `Gnome Sort`
4. `Shell Sort`
5. `Heap Sort`
6. `Counting Sort`
7. `Radix Sort`
8. `TimSort`

That order goes from easiest idea to harder idea.

## Final Picture

All sorting algorithms do the same job:

```text
Take a messy line:
[7, 2, 9, 1]

Turn it into a neat line:
[1, 2, 7, 9]
```

They only differ in how they move numbers around.

If you want, I can now make a second Markdown file with:

1. very short revision notes
2. full C code for all 8 sorts
3. dry-run diagrams for each sort using one same array
