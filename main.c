#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#define DECK_SIZE 52

typedef struct {
    int rank; /* 1 = As, 2..10, 11 = J, 12 = Q, 13 = K */
    int suit; /* 0..3 */
} Card;
 
static const char *SUITS[4] = { "H", "S", "D", "C" };
static const char *RANKS[14] = {
    "?", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" , "A"
};

int main(void)
{
    
    Card deck[DECK_SIZE];
    int i;

    for (i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = (i % 13) + 1;
        deck[i].suit = i / 13;
    }

    // printf("Deck of cards:\n");
    // for (i = 0; i < DECK_SIZE; i++) {
    //     printf("%s%s ", RANKS[deck[i].rank], SUITS[deck[i].suit]);
    // }
}