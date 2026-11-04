/*
Practice 5.8.1 — Sentinel-Terminated Lookup Table (Parallel Arrays)

Build a state-abbreviation lookup using TWO static pointer arrays
that line up index-for-index:

    abbr[]  = { "CA", "TX", "NY", ... , NULL }
    full[]  = { "California", "Texas", "New York", ... , NULL }

abbr[i] and full[i] always describe the same state.
Both tables end with NULL instead of a stored count.

Write:
  int   my_strcmp(char *s, char *t);       your own version from 5.5
  int   table_len(char **tab);             count entries by walking to NULL
  char *state_name(char *code);            "CA" -> "California",
                                           unknown -> "Unknown state"

Rules:
  - Put at least 8 states in the tables.
  - table_len must walk with a char ** pointer (p++), NOT with tab[i].
  - state_name finds the INDEX in abbr[], then uses that index in full[].
  - No strcmp from <string.h>; no sizeof to find the length.

Test in main with: "CA", "TX", "NY", "FL", "ZZ", "", "ca"
Print one line per test, e.g.   CA -> California
Then print the table length.

Questions to answer before coding (write them as comments):
  1. In table_len, what is the type of *p, and what does p++ move past?
  2. Why can't you just compare code == abbr[i]?
  3. What should "ca" (lowercase) return with your my_strcmp, and why?

DSA:        Linear search over parallel arrays; sentinel-terminated arrays
Best way:   Single pass: compare each abbr[i] until match or NULL
Complexity: O(n) time per lookup (n = number of states), O(1) extra space
*/
/*
#include <stdio.h>

int   my_strcmp(char *s, char *t);
int   table_len(char **tab);
char *state_name(char *code);

int main()
{
    // Student writes code here
    return 0;
}
*/
//

/*
=== PSEUDOCODE: Practice 5.8.1 ===

SECTION 1 — DATA (outside all functions, static)
    abbr = array of char*: 8 state codes ... NULL
    full = array of char*: 8 full names  ... NULL
    rule: abbr[i] and full[i] = same state (same order!)
    NULL = end of table, tells loops when to stop

SECTION 2 — my_strcmp(s, t)
    loop while letter at s == letter at t:
        if letter at s is '\0' → return 0     (same string)
        move s and t to next letter
    return (letter at s) - (letter at t)      (different)

SECTION 3 — table_len(tab)
    tab = whatever table the caller passes in
    p starts at tab (slot 0)
    count starts at 0
    while slot p points at is not NULL:
        count + 1
        p moves to next slot
    return count

SECTION 4 — state_name(code)
    code = one test string passed in by main
    i starts at 0
    loop while abbr[i] is not NULL:
        if my_strcmp(code, abbr[i]) is 0 → return full[i]
        i + 1
    return "Unknown state"          (searched all, no match)

SECTION 5 — main
    tests = "CA","TX","NY","FL","ZZ","","ca", NULL
    n = table_len(tests)            → 7
    loop i from 0 to n-1:
        name = state_name(tests[i])
        print tests[i] -> name
    print "Table length:" table_len(abbr)    → 8
    return 0

CALL FLOW:
    main ──> state_name ──> my_strcmp
      └────> table_len
*/

#include <stdio.h>

/* state-abbreviation mean:
TX - abbreviation
Texas - state
*/
// SECTION 1 — DATA
static char *abbr[] = { "CA" , "TX" , "NY" , "FL" , "IL" , "WA" , "OH" , "GA" , NULL};
static char *full[] = { "California" , "Texas" , "New York" , "Florida" , "Illinois" , "Washington" , "Ohio" , "Georgia" , NULL};

int   my_strcmp(char *s, char *t);
int   table_len(char **tab);
char *state_name(char *code);

int main()
{
    // Student writes code here
    // SECTION 5 — main
    
    int choice;
    char buf[3]; // user input store here
    int i = 0; // use for case 2

    while(choice != 3){
        printf("\nOption 1: Look up a state\n"
               "Option 2: Show all states\n"
               "Option 3: Quit\n"
               "Your choice: ");
        // scanf("%d", &choice); // this will loop if user input is a letter not number, fix below:
                if (scanf("%d", &choice) != 1) {   // scanf refused (not a number)
            while (getchar() != '\n');      // throw away the junk up to Enter
            choice = 0;                    // make switch go to default
        // When you type a letter, scanf can’t use it, so it stays stuck. 
        // The getchar loop throws the stuck letters away so the program can ask again.
        }

        switch(choice){
            case 1:
                printf("Your state: ");
                scanf("%2s", buf);
                printf("You're in: %s\n", state_name(buf));
                break;

            case 2:
                i = 0;
                while(abbr[i] != NULL){
                    printf("%s - %s\n", abbr[i] , full[i]);
                    i++;
                }
                break;

            case 3: // the while loop consition already set case 3 = return 0 so we can add some thing to it since they ask for listing the table or total of state and say goodbye!
                printf("There are %d states in America.\n", table_len(abbr));
                printf("Goodbye!!!\n");
                return 0;
                break;

            default:
                printf("Invalid choice !!! Try again !!!\n");
        }
    }

    return 0;
}

// SECTION 2 — my_strcmp(s, t)
int   my_strcmp(char *s, char *t){
    while((*s == *t) && (*s != '\0')){
        s++;
        t++;
    }
    return *s - *t;
}

// SECTION 3 — table_len(tab)
// Why char **tab (two stars)?
// Each * = one level of "pointing to"
//
//   tab ──> [slot] ──> "CA"
//   char**   char*      char
//
// char    = a letter, 'C'
// char *  = points to a letter (each slot of abbr)
// char ** = points to a SLOT, which points to a letter (tab)
//
// tab    → a slot
// *tab   → what's in the slot = address of "CA"
// **tab  → the letter 'C'
//
// Two arrows from tab to a letter = two stars
int   table_len(char **tab){
    char **p = tab;
    int count = 0;
    while(*p != NULL){
        p++;
        count++;
    }
    return count;
}

// SECTION 4 — state_name(code) , code is user input
char *state_name(char *code){
    for(int i = 0; abbr[i] != NULL; i++){
        if ((my_strcmp(code, abbr[i])) == 0){
        return full[i];
        }
    }
    return "Unknown state";
}