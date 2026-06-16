#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <windows.h>

using namespace std;

struct Card
{
    string rank;
    string suit;
    int rankValue;
    int suitValue;
};

const int DECK_SIZE = 52;
const int HAND_SIZE = 5;

// Function Prototypes
void buildDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void displayDeck(Card deck[]);
void displayHand(Card hand[]);
void dealHand(Card deck[], Card hand[]);
void sortHand(Card hand[]);
void sortByRank(Card deck[], int size);
void sortBySuit(Card deck[], int size);
void searchHand(Card hand[]);

int main()
{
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
            sortByRank(deck, DECK_SIZE);
            displayDeck(deck);
            break;

        case 3:
            sortBySuit(deck, DECK_SIZE);
            displayDeck(deck);
            break;

        case 4:
            dealHand(deck, hand);
            displayHand(hand);
            break;

        case 5:
            sortHand(hand);
            displayHand(hand);
            break;

        case 6:
            searchHand(hand);
            break;

        case 7:
            cout << "\nGoodbye!\n";
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}

// ================= BUILD DECK =================
void buildDeck(Card deck[])
{
    string ranks[13] =
    {
        "2","3","4","5","6","7","8","9","10","J","Q","K","A"
    };

    string suits[4] =
    {
        "H","C","D","S"
    };

    int index = 0;

    for (int s = 0; s < 4; s++)
    {
        for (int r = 0; r < 13; r++)
        {
            deck[index].rank = ranks[r];
            deck[index].suit = suits[s];
            deck[index].rankValue = r + 2;
            deck[index].suitValue = s + 1;

            index++;
        }
    }
}

// ================= SHUFFLE DECK =================
void shuffleDeck(Card deck[])
{
    for (int i = 0; i < 500; i++)
    {
        int a = rand() % DECK_SIZE;
        int b = rand() % DECK_SIZE;

        swap(deck[a], deck[b]);
    }

    cout << "\nDeck shuffled!\n";
}

// ================= DEAL HAND =================
void dealHand(Card deck[], Card hand[])
{
    for (int i = 0; i < HAND_SIZE; i++)
    {
        hand[i] = deck[i];
    }

    cout << "\nHand dealt!\n";
}

// ================= SORT HAND =================
//=================================================
void sortHand(Card hand[])
{
    for (int i = 0; i < HAND_SIZE - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < HAND_SIZE; j++)
        {
            if (hand[j].rankValue < hand[minIndex].rankValue)
            {
                minIndex = j;
            }
        }

        swap(hand[i], hand[minIndex]);
    }

    cout << "\nHand sorted!\n";
}

// ================= SORT DECK BY RANK =================
void sortByRank(Card deck[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (deck[j].rankValue < deck[i].rankValue)
            {
                swap(deck[i], deck[j]);
            }
        }
    }

    cout << "\nDeck sorted by number!\n";
}

// ================= SORT DECK BY SUIT =================
void sortBySuit(Card deck[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (deck[j].suitValue < deck[i].suitValue)
            {
                swap(deck[i], deck[j]);
            }
        }
    }

    cout << "\nDeck sorted by suit!\n";
}

// ================= SEARCH HAND =================
void searchHand(Card hand[])
{
    string rank;
    string suit;

    cout << "\nEnter rank (2-10, J, Q, K, A): ";
    cin >> rank;

    cout << "Enter suit (H C D S): ";
    cin >> suit;

    bool found = false;

    for (int i = 0; i < HAND_SIZE; i++)
    {
        if (hand[i].rank == rank &&
            hand[i].suit == suit)
        {
            cout << "\nCard found at position "
                << i + 1 << endl;

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nCard not found in hand.\n";
    }
}

// ================= DISPLAY DECK =================
void displayDeck(Card deck[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== DECK (52 CARDS) =====\n\n";

    for (int i = 0; i < DECK_SIZE; i++)
    {
        cout << deck[i].rank;

        if (deck[i].rank == "10")
            cout << "";
        else
            cout << " ";
    }

    cout << "\n";

    for (int i = 0; i < DECK_SIZE; i++)
    {
        if (deck[i].suit == "H" || deck[i].suit == "D")
            SetConsoleTextAttribute(hConsole, 12);
        else
            SetConsoleTextAttribute(hConsole, 7);

        cout << deck[i].suit;

        SetConsoleTextAttribute(hConsole, 7);

        cout << " ";
    }

    cout << "\n";
}

// ================= DISPLAY HAND =================
void displayHand(Card hand[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== PLAYER HAND =====\n";

    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }

    cout << endl;

    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "| " << hand[i].rank;

        if (hand[i].rank.length() == 1)
            cout << "   | ";
        else
            cout << "  | ";
    }

    cout << endl;

    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "|  ";

        if (hand[i].suit == "H" || hand[i].suit == "D")
            SetConsoleTextAttribute(hConsole, 12);
        else
            SetConsoleTextAttribute(hConsole, 7);

        cout << hand[i].suit;

        SetConsoleTextAttribute(hConsole, 7);

        cout << "  | ";
    }

    cout << endl;

    for (int i = 0; i < HAND_SIZE; i++)
    {
        if (hand[i].rank.length() == 1)
            cout << "|    " << hand[i].rank << "| ";
        else
            cout << "|   " << hand[i].rank << "| ";
    }

    cout << endl;

    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }

    cout << endl;
}