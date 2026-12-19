#include <stdlib.h>
#include <time.h>
//#include <string.h>
#include <stdio.h>
#define DECK_SIZE 52
#define MAX_HAND 12

int CurrentCard = 0; // Index of the current card in the deck

// Define a structure to represent a card
typedef struct {
    int rank; /* 1 = As, 2..10, 11 = J, 12 = Q, 13 = K */
    int suit; /* 0..3 */
} Card;
// Define a structure to represent a hand of cards
typedef struct {
    Card cards[MAX_HAND];
    int count;
} Hand;
 

//Initialize hands for player and dealer
Hand playerHand;
Hand dealerHand;

// Function to shuffle the deck of cards
static const char *SUITS[4] = { "H", "S", "D", "C" };
static const char *RANKS[13] = {
    "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"
};
// Function to shuffle the deck of cards
void shuffle(Card deck[], int n)
{
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}



int countHand(Hand *hand)
{
    int total = 0;
    int aces = 0;
    for (int i = 0; i < hand->count; i++) {
        int rank = hand->cards[i].rank;
        if (rank >= 2 && rank <= 10) {
            total += rank;
        } else if (rank >= 11 && rank <= 13) {
            total += 10;
        } else if (rank == 1) { // Ace
            total += 11;
            aces++;
        }
    }
    // Adjust for Aces if total is greater than 21
    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }
    return total;
}

void printInfo()
{
    int i;
    //printing cards for player and dealer
    printf("Player's hand: ");
    for (i = 0; i < playerHand.count; i++) {
        printf("%s%s ", RANKS[playerHand.cards[i].rank - 1], SUITS[playerHand.cards[i].suit]);
    }
    printf("\nDealer's hand: ");
    for (i = 0; i < dealerHand.count; i++) {
        printf("%s%s ", RANKS[dealerHand.cards[i].rank - 1], SUITS[dealerHand.cards[i].suit]);
    }
    //debbuging code
    printf("\nPlayer's hand value: %d\n", countHand(&playerHand));
    printf("Dealer's hand value: %d\n", countHand(&dealerHand));
    printf("Current card index: %d\n", CurrentCard);
    //end of debbuging code
}

void startGame(void)
{
    srand(time(NULL));
    Card deck[DECK_SIZE];
    int i;

    // Initialize the deck of cards
    for (i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = (i % 13) + 1;
        deck[i].suit = i / 13;
    }
    shuffle(deck, DECK_SIZE);
    playerHand.count = 0;
    dealerHand.count = 0;
    //first two cards for player and dealer
    playerHand.cards[playerHand.count++] = deck[CurrentCard++];
    dealerHand.cards[dealerHand.count++] = deck[CurrentCard++];
    playerHand.cards[playerHand.count++] = deck[CurrentCard++];
    dealerHand.cards[dealerHand.count++] = deck[CurrentCard++];

    printInfo();

    //hit stand loop for player
    for ( ; ; )
    {
        printf("Hit or Stand? (h/s): ");
        char choice;
        scanf(" %c", &choice);
        if (choice == 'h') {
            playerHand.cards[playerHand.count++] = deck[CurrentCard++];
            countHand(&playerHand);
            printf("Player's hand: ");
            for (i = 0; i < playerHand.count; i++) {
                printf("%s%s ", RANKS[playerHand.cards[i].rank - 1], SUITS[playerHand.cards[i].suit]);
            }
            printf("\n");
            if (countHand(&playerHand) > 21) {
                printf("Player busts! Dealer wins.\n");
                CurrentCard = 0;
                return;
            }
        } else if (choice == 's') {
            break;
        }
    }

    while (countHand(&dealerHand) < 17) {
        dealerHand.cards[dealerHand.count++] = deck[CurrentCard++];
        countHand(&dealerHand);
        if (countHand(&dealerHand) > 21) {
            printf("Dealer busts! Player wins.\n");
            CurrentCard = 0;
            return;
        }
        printf("Dealer's hand: ");
        for (i = 0; i < dealerHand.count; i++) {
            printf("%s%s ", RANKS[dealerHand.cards[i].rank - 1], SUITS[dealerHand.cards[i].suit]);
        }
        printf("\n");
    }

    if (countHand(&playerHand) <= 21 && (countHand(&dealerHand) > 21 || countHand(&playerHand) > countHand(&dealerHand))) {
        printf("Player wins!\n");
    } else if (countHand(&playerHand) == countHand(&dealerHand)) {
        printf("It's a tie!\n");
    } else {
        printf("Dealer wins!\n");
    }
    CurrentCard = 0;
    return; // Reset the current card index for the next game
}

int main(void)
{
    startGame();
    printInfo();
    
    // printf("Deck of cards:\n");
    // for (i = 0; i < DECK_SIZE; i++) {
    //     printf("%s%s ", RANKS[deck[i].rank], SUITS[deck[i].suit]);
    // }
    return 0;
}