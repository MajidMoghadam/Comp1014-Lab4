#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// ==== CONSTANTS ====
const int DECK_SIZE = 52;
const int HAND_SIZE = 5;

// ==== CARD STRUCT ====
struct Card
{
    string rank;
    string suit;
    int rankValue;
    int suitValue;
};

// ==== FUNCTION PROTOTYPES ====
void buildDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void displayDeck(Card deck[]);
void displayHand(Card hand[]);


// ==== MAIN ====
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    srand(time(0));

    Card deck[DECK_SIZE];
    Card hand[HAND_SIZE];

    buildDeck(deck);

    int choice;

    do
    {
        cout << "\n===== CARD MENU =====\n";
        cout << "1. Shuffle Deck\n";
        cout << "2. Sort Deck by Number\n";
        cout << "3. Sort Deck by Suit\n";
        cout << "4. Deal Hand (5 cards)\n";
        cout << "5. Sort Hand\n";
        cout << "6. Search Hand\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            shuffleDeck(deck);
            displayDeck(deck);
            break;

        case 2:
            //sortByRank(deck, DECK_SIZE);
            displayDeck(deck);
            break;

        case 3:
            //sortBySuit(deck, DECK_SIZE);
            displayDeck(deck);
            break;

        case 4:
            //dealHand(deck, hand);
            displayHand(hand);
            break;

        case 5:
            //sortHand(hand);
            displayHand(hand);
            break;

        case 6:
            //searchHand(hand);
            break;

        case 7:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
} //end of main

// ==== BUILD DECK FUNCTION ====
///===========================================

void buildDeck(Card deck[])
{
    string ranks[] =
    {
        "2","3","4","5","6","7","8","9","10","J","Q","K","A"
    };

    string suits[] = { "♥", "♣", "♦", "♠" };

    int index = 0;

    for (int s = 0; s < 4; s++)
    {
        for (int r = 0; r < 13; r++)
        {
            deck[index].rank = ranks[r];
            deck[index].rankValue = r + 2;
            deck[index].suit = suits[s];
            deck[index].suitValue = s;
            index++;
        }
    }
}

// ==== SHUFFLE FUNCTION ====
void shuffleDeck(Card deck[])
{
    // 200 random swaps of two 
    // cards from the deck
    for (int i = 0; i < 200; i++) 
    {
        int a = rand() % DECK_SIZE;     //random index between 0 - 51
        int b = rand() % DECK_SIZE;     //random index between 0 - 51

        //swap cards at indicies a and b
        swap(deck[a], deck[b]);         //built in C++ function
    }

    cout << "\nDeck shuffled!\n";
}


// ==== DECK DISPLAY FUNCTION ====
void displayDeck(Card deck[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== DECK (52 CARDS) =====\n\n";

    // ==== ROW 1: RANKS ====
    for (int i = 0; i < DECK_SIZE; i++)
    {
        cout << deck[i].rank;

        // FIX: alignment per slot
        if (deck[i].rank == "10")
            cout << "";   // 2-char rank
        else
            cout << " ";  // 1-char rank padding

        cout << "";       // spacing between cards
    }

    cout << "\n";

    // ==== ROW 2: SUITS ====
    for (int i = 0; i < DECK_SIZE; i++)
    {
        if (deck[i].suit == "♥" || deck[i].suit == "♦")
            SetConsoleTextAttribute(hConsole, 12); // red
        else
            SetConsoleTextAttribute(hConsole, 7);

        cout << deck[i].suit;

        SetConsoleTextAttribute(hConsole, 7);

        // FIX: must match rank spacing exactly
        if (deck[i].rank == "10")
            cout << " ";   // align under 10
        else
            cout << " ";

        cout << "";       // spacing between cards
    }

    cout << "\n";
}

// ================= DISPLAY HAND FUNCTION =================
void displayHand(Card hand[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== PLAYER HAND =====\n";

    // ==== TOP BORDER ====
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }
    cout << endl;

    // ==== TOP RANK ====
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "| " << hand[i].rank;

        if (hand[i].rank.length() == 1)
            cout << "   | ";
        else
            cout << "  | ";
    }
    cout << endl;

    // ==== SUIT ROW ====
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "|  ";

        // red suits
        if (hand[i].suit == "♥" || hand[i].suit == "♦")
            SetConsoleTextAttribute(hConsole, 12);
        else
            SetConsoleTextAttribute(hConsole, 7);

        cout << hand[i].suit;

        SetConsoleTextAttribute(hConsole, 7);

        cout << "  | ";
    }
    cout << endl;

    // ==== BOTTOM RANK ====
    for (int i = 0; i < HAND_SIZE; i++)
    {
        if (hand[i].rank.length() == 1)
        {
            cout << "|    " << hand[i].rank << "| ";
        }
        else
        {
            cout << "|   " << hand[i].rank << "| ";
        }
    }
    cout << endl;

    // ================= BOTTOM BORDER =================
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }
    cout << endl;
}

