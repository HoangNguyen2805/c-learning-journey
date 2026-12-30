/*
Practice 5.8.3 — Integer to Roman Numerals with Place-Value Tables

Convert 1..3999 to a Roman numeral string using FOUR static pointer
arrays — one for each decimal place:

    ones[]      = { "", "I", "II", "III", "IV", "V", ... "IX" }
    tens[]      = { "", "X", "XX", ... "XC" }
    hundreds[]  = { "", "C", "CC", ... "CM" }
    thousands[] = { "", "M", "MM", "MMM" }

Index = that digit. 1994 -> thousands[1] hundreds[9] tens[9] ones[4]
                          =  "M"          "CM"        "XC"    "IV"
                          =  "MCMXCIV"

Write:
  char *append(char *dst, char *src);
        copy src onto dst; return a pointer to the new '\0' in dst
        (pointer arithmetic, no strcat/strcpy)
  int   to_roman(int n, char *out);
        fill out with the numeral; return 0 on success,
        -1 if n is outside 1..3999 (leave out as "")

Rules:
  - Extract digits with / and %, then index the tables.
  - Chain append calls by reusing its return value — that's why it
    returns a pointer and not void.
  - out buffer lives in main. Work out its minimum safe size and
    justify it in a comment (longest numeral under 4000 + '\0').

Test with: 1, 4, 9, 14, 40, 90, 400, 1994, 2024, 3888, 3999, 0, 4000, -5
Print:   1994 -> MCMXCIV

Questions to answer before coding (write them as comments):
  1. Why does each table start with "" at index 0?
  2. append returns where '\0' landed. Why is that faster than
     calling strlen on out before every copy?
  3. Which input gives the longest numeral? How long is it?

DSA:        Table-driven lookup (decomposition by place value)
Best way:   4 digit extractions + 4 table lookups + 4 appends
Complexity: O(1) time (fixed 4 places, output <= 15 chars),
            O(1) extra space
*/
/*
#include <stdio.h>

char *append(char *dst, char *src);
int   to_roman(int n, char *out);

int main()
{
    // Student writes code here
    return 0;
}
*/

/*
=== PSEUDOCODE: Practice 5.8.3 ===

PART 1 — tables (top of file, outside functions)
    ones[]      = "", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"
    tens[]      = "", "X", ... "XC"
    hundreds[]  = "", "C", ... "CM"
    thousands[] = "", "M", "MM", "MMM"
    "" at index 0 = placeholder for digit 0 (adds nothing; Romans have no zero)

PART 2 — append(dst, src): glue src onto the end of dst
    dst points at the '\0' at the end of the string so far
    while letter at src is not '\0':
        copy letter at src into dst
        move dst forward
        move src forward
    put '\0' at dst            (close the string)
    return dst                 (points at new '\0', ready for next append)

PART 3 — to_roman(n, out): build the Roman numeral in out
    out[0] = '\0'              (start empty)
    if n < 1 or n > 3999:
        return -1              (invalid — check BEFORE any math)
    get the 4 digits:
        th = n / 1000
        h  = (n / 100) % 10
        t  = (n / 10) % 10
        o  = n % 10
    p = out                    (where the next text goes)
    p = append(p, thousands[th])
    p = append(p, hundreds[h])
    p = append(p, tens[t])
    p = append(p, ones[o])
    return 0                   (success)

PART 4 — main
    out = char buffer (size = longest numeral + 1 for '\0')
    tests = 1, 4, 9, 14, 40, 90, 400, 1994, 2024, 3888, 3999, 0, 4000, -5
    count tests with sizeof
    for each test number:
        if to_roman(number, out) == -1 → print "number -> invalid"
        else                            → print "number -> out"
    return 0

CALL FLOW:
    main ──> to_roman ──> append (x4)
*/

#include <stdio.h>

// PART 1 — tables (top of file, outside functions)
  static char *one[]={"", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};
  static char *tens[] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
  static char *hundreds[]  = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
  static char *thousands[] = {"", "M", "MM", "MMM"};
// Append means add to the end. append(dst, src) copies the letters of src onto the end of the string

char *append(char *dst, char *src);
int to_roman(int n, char *out);

int main(){


  return 0;
}

// PART 2 — append(dst, src): glue src onto the end of dst
char *append(char *dst, char *src){ // this function copy every single string from the math
  while(*src != '\0'){               // return it to destination where the destination will
    *dst = *src;                    // be assign a correct numerical number
    src++; // src = source, where the letters come from (a table string like "CM")
    dst++; // dst = destination, where the letters go (the out buffer)
  }
  *dst = '\0'; //append(p, "CM"):  copy 'C', copy 'M', write '\0', return pointer to that '\0'
  return dst;
}

/* PART 3 — to_roman(n, out): build the Roman numeral in out
Part 3 is to_roman, the function that turns one number into a Roman numeral.

Given 1994, it:

Checks it's between 1 and 3999. If not, it returns -1 (error).
Does the math to get the 4 digits: 1, 9, 9, 4.
Looks up each digit in its table: "M", "CM", "XC", "IV".
Calls append 4 times to glue them into out: "MCMXCIV".
Returns 0 (success).*/
int to_roman(int n, char *out){

}
