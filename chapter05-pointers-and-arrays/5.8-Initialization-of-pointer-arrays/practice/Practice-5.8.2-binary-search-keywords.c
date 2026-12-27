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

int my_strcmp(char *a, char *b);
void print_table(char *arr[], int n);
int is_sorted(char *arr[], int n);
void my_swap(char *arr[], int i, int j);
void qsort_str(char *arr[], int left, int right);
int binsearch_word(char *word, char *arr[], int n, int *ncmp);

// PART 1 — data (top of file, outside functions) create the list as static pointer array.
static char *arr[] = {"while", "break", "case", "char", "continue", "const", "default", "do",
    "double", "else", "enum", "extern", "for", "float", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "auto"};

int main(){

    // PART 7 — main
    /*
    1. Count the words.
    2. Show your original (messy) order.
    3. Check the order and fix it if needed.
    4. Set up the test words.
    5. Search each test word and print the result.
    */

    // 1. Count the words.
    int num_word = sizeof(arr) / sizeof(arr[0]); // sizeof(arr) / sizeof(arr[0])   → 256 / 8 = 32

    // 2. Show your original (messy) order.
    print_table(arr, num_word);

    // 3. Check the order and fix it if needed.
    if(is_sorted(arr, num_word) == 0){
        printf("The array is NOT in alphabetical order !!!\n"
               "Fixing...\n");
        qsort_str(arr, 0, num_word - 1);
        printf("Printing new order now: \n");
        print_table(arr, num_word);
    }else{
        printf("Array is in correct alphabetical order !!!\n");
    }

    // 4. Set up the test words.
    char *test_word[] = {"int", "while", "auto", "volatile", "banana", "a", "zzz"};
    int num_testword = sizeof(test_word) / sizeof(test_word[0]);
    printf("\nTest words:\n");
    print_table(test_word, num_testword);

    int cmp; // is a variable in main that holds the comparison count for each search.

    // 5. Search each test word and print the result.
    for(int i = 0; i < num_testword; i++){
        int idx = binsearch_word(test_word[i], arr, num_word, &cmp);
        if(idx == -1){
            printf("%s is not in the array (checked %d times with binary search).\n", test_word[i], cmp);
        }else{
            printf("%s is found at slot [%d] of the sorted array after %d binary search attempts.\n", test_word[i], idx, cmp);
        }
    }

    return 0;
}

// PART 2 — my_strcmp(s, t) is to campare the number of each letter so we can sort in alphabetical order.
int my_strcmp(char *a, char *b){
    while((*a == *b) && (*a != '\0')){
        a++;
        b++;
    }
    return *a - *b;
}

// PART 3 — print_table(tab, n) is tho print the table of 32 word before and after sort in alphabetical order, void function because it doesnt return anything.
// parameter (name of array , how many element is in the array)
void print_table(char *arr[], int n){
    for(int i = 0; i < n; i++){
        printf("[%d]: %s\n", i, arr[i]);
    }
}

// PART 4 — is_sorted(tab, n) is ONLY to check if the list have been sort in alphabetical order yet or not , so it return 0 or 1.
int is_sorted(char *arr[], int n){
    for(int i = 0; i < n - 1; i++){
        if(my_strcmp(arr[i], arr[i+1]) > 0){
            return 0;
        }
    }
    return 1;
}

// PART 5 — swap + qsort_str

// Swap
void my_swap(char *arr[], int i, int j){
    char *temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;                  // Remember: the left side of = is what changes.
}

/* Quick sort
step 1: base case (left >= right → return)       
step 2: mid, swap mid into left, last = left       
step 3: loop: compare each word with arr[left]   
step 4: swap pivot into slot last
step 5: two recursive calls (left side, right side)
*/

void qsort_str(char *arr[], int left, int right){  // left and right is the position of the slot number so they're integer
    // step 1 - the function and base case
    /* base case = stop when there's 1 word or fewer. That simplifies to left >= right, so STOP
       left = 5, right = 5 → 5 − 5 + 1 = 1 word
       left = 0, right = 31 → 31 − 0 + 1 = 32 words
    */
    if(left >= right){
        return;
    }
    // step 2 declare pivot as the middle number, then swap that mid-pivot with slot 0 which is arr[left]
    int mid = (left + right) / 2;  // first we chose slot middle
    my_swap(arr, left, mid);       // second we swap middle slot to slot 0
    int pivot = left;              // third, slot 0 after swap is become pivot now, we use the value of slot 0 (pivot) to compare with the value of the slot 1 to last slot.
    // during comparison if other slot value is bigger then value of slot 0 be dont touch it because it suppose to stay at the right of slot 0.

    /*
    Two cases:
        Bigger: nothing happens. No +1, no swap. pivot stays the same.
        Smaller: pivot + 1 first, then swap slot pivot ↔ slot i.
    */

    /* Pivot only point at the slot that (have already compare with slot 0 AND smaller than slot 0 value), 
        if new slot is bigger pivot still at the slot that are smaller, no swap, we compare next slot to slot 0
        if next slot is smaller pivot + 1, now pivot is at the next slot which the fist slot that hold value that bigger than slot 0, 
        and swap that bigger value with the new smaller value slot we just found, after the swap the new smaller value slop become pivot again.
        NoTE: ignore slot 0, [slot 0] , [Smaller] , [Smaller] , [Newest smaller] , [Bigger] , [Bigger] , [currently compare] , [next comparion] , [Not yet compare] , ...
                                                                [Pivot is here]
    */   // step 3     
   
    // step 3: loop: compare each word with arr[left]   
    // now we use strcmp inside a for loop to compare from slot 1 - slot 9 with the value of slot 0
    for(int i = left + 1; i <= right; i++){
        if(my_strcmp(arr[left], arr[i]) > 0){
            pivot ++;
            my_swap(arr, pivot, i);
        }
    }

    // step 4: swap pivot into slot last
    /*
    after swap the entirer array the value of slot 0 need to be in the middle , to the right of ALL SMALLER and to the LEFT of ALL BIGGER.
    the value of slot 0 should be bigger then ALL SMALLER of the left and smaller than ALL BIGGER of the right, So we swap slot 0 to the 
    RIGHT most OF THE SMALLER.
    
    before:
    [slot 0] , [Smaller] , [Smaller] , [Newest smaller] , [Bigger] , [Bigger] , [currently compare] , [next comparion] , [Not yet compare] , ...
                                       [Pivot is here]

    after:
    [Newest Smaller] , [Smaller] , [Smaller] , [smaller], [slot 0] , [Bigger] , [Bigger] , [Bigger] , [Bigger] , [ last Bigger] | end of array
    [here]                   swap                         [here]
     */
    my_swap(arr, pivot, left);

    // step 5: two recursive calls (left side, right side)
    /*
    qsort_str(arr, left, pivot - 1)     ← sort the small side
    qsort_str(arr, pivot + 1, right)    ← sort the big side

    so after the swap now pivot is at the middle again , between big and small
    so we call this function it self again but this time parameter is different because all the small (not including pivot) is at a separate 
    array and all the bigger (not including pivot) is also at different array and, by calling void qsort_str() this quick sort function again
     it will sort those new array and call it self when it slit into new function again and again until the function is small enough where 
     there is left >= right ( left slot and right slot is less than 2 element) that is when we break out and stop this qsort_str() function
    */
   qsort_str(arr, left, pivot - 1);  // [Newest Smaller] , [Smaller] , [Smaller] , [smaller]| end of new array
                                     // Left out [Pivot]
   qsort_str(arr, pivot + 1, right); // [Bigger] , [Bigger] , [Bigger] , [Bigger] , [ last Bigger] | end of new array
}

// PART 6 — binsearch_word(word, tab, n, ncmp)
int binsearch_word(char *word, char *arr[], int n, int *ncmp){ // n is the number of words in the array (32 for you)
    int low = 0;             // low is a slot number, not a value of slot number
    int high = n - 1;        // high is a slot number, not a value of slot number
    int count = 0;
    /*
    while low is less than or equal high ,
        (low + high) / 2 = middle
        count + 1; to reflec ncmp ( n = number , cmp = comparison)
        result = my_cmp(word, mid);

        if result == 0 → *ncmp = count, return mid   // found it , both word are the same
        if result <  0 → high = mid - 1              // word comes before arr[mid]      -     search left: high = mid - 1
        if result >  0 → low  = mid + 1              // word comes after arr[mid]       -     search right: low = mid + 1
                Example: my_strcmp("int", "do") → 'i' - 'd' = positive → "int" comes after "do" → throw away the left half → low = mid + 1.

        and this complete binary search
    */
    
    while(low <= high){
        int mid = (low + high) / 2;  // mid is also arr[mid] slot number
        count ++;
        int result = my_strcmp(word, arr[mid]);

        if(result == 0){
            *ncmp = count;
            return mid;        // return the slot number to show where the test word is located in the new array
        }else if(result < 0){  // word comes before arr[mid] 
            high = mid - 1;    // get rid of slot from mid to high
        }else{ //result > 0    // word comes after arr[mid]
            low = mid + 1;     // get rid of slot from mid to low
        }
    }
    *ncmp = count;    // Both else-if and else is mean the word is not matching
    return -1;
}

// Part 7 is inside main