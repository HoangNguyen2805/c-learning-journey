/*
Practice 5.8.2 — Binary Search on a Keyword Table (with auto-fix)

Make a static pointer array of C keywords (at least 15, no NULL):

    static char *keywords[] = { "auto", "break", "case", ... };

Pick from these 32 real C keywords:
    auto break case char const continue default do
    double else enum extern float for goto if
    int long register return short signed sizeof static
    struct switch typedef union unsigned void volatile while

TIP: put a few OUT of order on purpose (e.g. "while" near the start)
so you can watch the program catch it and fix it.

Write:
  int my_strcmp(char *s, char *t);
        reuse yours from 5.8.1

  int is_sorted(char *tab[], int n);
        returns 1 if every tab[i] comes before tab[i+1], else 0

  void qsort_str(char *v[], int left, int right);
  void swap(char *v[], int i, int j);
        reuse your quicksort from 5.6 (it swaps POINTERS, not strings)

  void print_table(char *tab[], int n);
        prints every word with its index:  [0] auto  [1] break ...

  int binsearch_word(char *word, char *tab[], int n, int *ncmp);
        returns the index of word in tab, or -1 if not found
        uses low / high / mid, comparing with my_strcmp
        *ncmp = how many comparisons this search took

Program flow (main):
  1. n = sizeof(keywords) / sizeof(keywords[0])
  2. print_table → show the order you typed
  3. if is_sorted says NO:
        print "Order is wrong — sorting..."
        qsort_str the table
        print_table → show the NEW order
     else:
        print "Order is correct."
  4. search each test word, print where it is in the (sorted) table

Test words: "int", "while", "auto", "volatile", "banana", "a", "zzz"

Output style:
    int       -> found at index 9    (3 comparisons)
    banana    -> not found           (4 comparisons)
(Index numbers depend on your table — check one by hand.)

Rules:
  - No strcmp/qsort from the library — use your own.
  - Explain in a comment why binsearch_word can't use sizeof itself.

Questions to answer before coding (write them as comments):
  1. my_strcmp returns <0, 0, or >0. Which way does each move low/high?
  2. Loop condition: low < high or low <= high?
     Walk through a 1-element table to decide.
  3. For n = 32, what's the max number of comparisons? Why?
  4. Why must is_sorted / qsort_str run BEFORE any search?

-------------------------------------------------------------------
STRUCTURE + PSEUDOCODE (write in this order, compile after each part)

PART 1 — data (top of file, outside functions)
    keywords = 15+ C keywords, a few OUT of order on purpose

PART 2 — my_strcmp(s, t)
    my_strcmp(s, t):
    while letter at s == letter at t  AND  letter at s is not '\0':
        move s forward
        move t forward
    return (letter at s) - (letter at t)

PART 3 — print_table(tab, n)
    for i from 0 to n-1:
        print "[i] tab[i]"
    print newline

PART 4 — is_sorted(tab, n)
    for i from 0 to n-2:              (stop early so tab[i+1] exists)
        if my_strcmp(tab[i], tab[i+1]) > 0:
            return 0                  (not sorted)
    return 1                          (sorted)

PART 5 — swap + qsort_str
    copy from 5.6

PART 6 — binsearch_word(word, tab, n, ncmp)
    low = 0, high = n - 1, count = 0
    while low <= high:
        mid = middle of low and high
        count + 1
        result = my_strcmp(word, tab[mid])
        if result == 0 → *ncmp = count, return mid      (found)
        if result <  0 → high = mid - 1                 (go left)
        if result >  0 → low  = mid + 1                 (go right)
    *ncmp = count
    return -1                                           (not found)

PART 7 — main
    n = sizeof(keywords) / sizeof(keywords[0])
    print "Your order:" + print_table
    if NOT is_sorted:
        print "Order is wrong — sorting..."
        qsort_str(keywords, 0, n-1)
        print "New order:" + print_table
    else:
        print "Order is correct."
    tests = "int","while","auto","volatile","banana","a","zzz"
    for each test word:
        idx = binsearch_word(word, keywords, n, &cmp)
        idx == -1 → print "word -> not found (cmp comparisons)"
        else      → print "word -> found at index idx (cmp comparisons)"
    return 0
-------------------------------------------------------------------

DSA:        Binary search, sortedness check, quicksort (reused)
Complexity: is_sorted O(n); qsort_str O(n log n) average;
            binsearch O(log n) comparisons per word; O(1) extra space
*/
/*
#include <stdio.h>

int  my_strcmp(char *s, char *t);
int  is_sorted(char *tab[], int n);
void qsort_str(char *v[], int left, int right);
void swap(char *v[], int i, int j);
void print_table(char *tab[], int n);
int  binsearch_word(char *word, char *tab[], int n, int *ncmp);

int main()
{
    // Student writes code here
    return 0;
}
*/

#include <stdio.h>

// PART 1 — data (top of file, outside functions)
static char *keywords[] = {"while" , "auto" , "break" , "case" , "char" , "int" , "const" , "do" , "else" , "for" , "if" , "return" , "static" , "void" , "volatile"};

int  my_strcmp(char *s, char *t);
int  is_sorted(char *tab[], int n);
void qsort_str(char *v[], int left, int right);
void swap(char *v[], int i, int j);
void print_table(char *tab[], int n);
int  binsearch_word(char *word, char *tab[], int n, int *ncmp);

int main()
{
    // Student writes code here
    return 0;
}

// PART 2 — my_strcmp(s, t)
int  my_strcmp(char *s, char *t){
  while ((*s == *t) && (*s != '\0')){
    s++;
    t++;
  }
  return *s - *t;
}

// Part 3: print_table(tab, n)