#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// ================= CONSTANTS =================
const int DECK_SIZE = 52;
const int HAND_SIZE = 5;

// ================= CARD STRUCT =================
struct Card
{
    string rank;
    string suit;
    int rankValue;
    int suitValue;
};

// ================= FUNCTION PROTOTYPES =================
void buildDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void displayDeckCompact(Card deck[]);
void displayHand(Card hand[]);
void dealHand(Card deck[], Card hand[]);
void sortHand(Card hand[]);
void sortByRank(Card deck[], int size);
void sortBySuitThenRank(Card deck[], int size);
void shuffleDeckVisual(Card deck[]);
void searchHand(Card hand[]);

// ================= MAIN =================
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
        cout << "0. Shuffle Deck Visually\n";
        cout << "1. Shuffle Deck (compact view)\n";
        cout << "2. Sort Deck by Number\n";
        cout << "3. Sort Deck by Suit then Number\n";
        cout << "4. Deal Hand (5 cards)\n";
        cout << "5. Sort Hand\n";
        cout << "6. Search Hand\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 0:
            shuffleDeckVisual(deck);
            break;
        case 1:
            shuffleDeck(deck);
            displayDeckCompact(deck);
            break;

        case 2:
            sortByRank(deck, DECK_SIZE);
            displayDeckCompact(deck);
            break;

        case 3:
            sortBySuitThenRank(deck, DECK_SIZE);
            displayDeckCompact(deck);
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
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}

// ================= BUILD DECK =================
void buildDeck(Card deck[])
{
    string ranks[] = { "2","3","4","5","6","7","8","9","10","J","Q","K","A"};
    string suits[] = { "H", "C", "D", "S" };

    int index = 0;

    for (int s = 0; s < 4; s++)                 //4 loops
    {
        for (int r = 0; r < 13; r++)            //13 loops
        {
            deck[index].rank = ranks[r];        //2 to A (strings)
            deck[index].rankValue = r + 2;      //2 to 14 (int)
            deck[index].suit = suits[s];        //H, C, D, S (strings)
            deck[index].suitValue = s;          //0 to 3 (int)

            index++;                            //index takes values from 0 to 51, (52 cards)
                                                //4 loops X 13 loops = 52 cards
        }
    }
}

// ================= SHUFFLE =================
void shuffleDeck(Card deck[])
{
    for (int i = 0; i < 200; i++) // number of random swaps
    {
        int a = rand() % DECK_SIZE;
        int b = rand() % DECK_SIZE;

        swap(deck[a], deck[b]);
    }

    cout << "\nDeck shuffled!\n";
}


// ================= COMPACT DECK DISPLAY (FIXED ONE-LINE ALIGNMENT) =================
void displayDeckCompact(Card deck[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== DECK (COMPACT VIEW) =====\n\n";

    // ================= ROW 1: RANKS =================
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

    // ================= ROW 2: SUITS =================
    for (int i = 0; i < DECK_SIZE; i++)
    {
        if (deck[i].suit == "H" || deck[i].suit == "D")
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

// ================= DEAL HAND =================
void dealHand(Card deck[], Card hand[])
{
    for (int i = 0; i < HAND_SIZE; i++)
        hand[i] = deck[i];

    cout << "\nHand dealt!\n";
}

// ================= FULL HAND DISPLAY =================
void displayHand(Card hand[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== PLAYER HAND =====\n";

    // ================= TOP BORDER =================
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }
    cout << endl;

    // ================= TOP RANK =================
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "| " << hand[i].rank;

        if (hand[i].rank.length() == 1)
            cout << "   | ";
        else
            cout << "  | ";
    }
    cout << endl;

    // ================= SUIT ROW =================
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "|  ";

        // red suits
        if (hand[i].suit == "H" || hand[i].suit == "D")
            SetConsoleTextAttribute(hConsole, 12);
        else
            SetConsoleTextAttribute(hConsole, 7);

        cout << hand[i].suit;

        SetConsoleTextAttribute(hConsole, 7);

        cout << "  | ";
    }
    cout << endl;

    // ================= BOTTOM RANK =================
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

// ================= SORT HAND =================
void sortHand(Card hand[])
{
    for (int i = 0; i < HAND_SIZE - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < HAND_SIZE; j++)
        {
            if (hand[j].rankValue < hand[minIndex].rankValue)
                minIndex = j;
        }

        swap(hand[i], hand[minIndex]);
    }
}

// ================= SORT BY RANK =================
void sortByRank(Card deck[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (deck[j].rankValue < deck[i].rankValue)
                swap(deck[i], deck[j]);
        }
    }
}

// ================= SORT BY SUIT THEN RANK =================
void sortBySuitThenRank(Card deck[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (deck[j].suitValue < deck[i].suitValue ||
                (deck[j].suitValue == deck[i].suitValue &&
                    deck[j].rankValue < deck[i].rankValue))
            {
                swap(deck[i], deck[j]);
            }
        }
    }
}

void shuffleDeckVisual(Card deck[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "\n===== SHUFFLE VISUALIZER =====\n";

    for (int i = 0; i < 100; i++)   // number of visible steps
    {
        int a = rand() % DECK_SIZE;
        int b = rand() % DECK_SIZE;

        swap(deck[a], deck[b]);

        // clear screen for animation effect
        system("cls");

        cout << "SHUFFLING... Step " << i + 1 << "\n\n";

        // ================= TOP ROW (RANKS) =================
        for (int k = 0; k < DECK_SIZE; k++)
        {
            cout << deck[k].rank;

            if (deck[k].rank == "10")
                cout << "";
            else
                cout << " ";

            cout << "";
        }

        cout << "\n";

        // ================= SUIT ROW =================
        for (int k = 0; k < DECK_SIZE; k++)
        {
            if (deck[k].suit == "H" || deck[k].suit == "D")
                SetConsoleTextAttribute(hConsole, 12);
            else
                SetConsoleTextAttribute(hConsole, 7);

            cout << deck[k].suit;

            SetConsoleTextAttribute(hConsole, 7);

            if (deck[k].rank == "10")
                cout << " ";
            else
                cout << " ";

            cout << "";
        }

        cout << "\n";

        if (i == 0) {
            Sleep(3000);
        }
        else {
            Sleep(100); // speed control (increase = slower, better for teaching)
        }
    }

    cout << "\nShuffle complete!\n";
}

void searchHand(Card hand[])
{
    string input;

    cout << "\nEnter card to search (e.g. 6H, AD, QS, 10C): ";
    cin >> input;

    // ================= PARSE INPUT =================
    string rankInput = "";
    char suitInput;

    if (input.length() == 3)
    {
        rankInput = input.substr(0, 2); // 10
        suitInput = input[2];
    }
    else
    {
        rankInput = input.substr(0, 1);
        suitInput = input[1];
    }

    // ================= CONVERT SUIT =================
    string suit;

    switch (suitInput)
    {
    case 'H': suit = "H"; break;
    case 'D': suit = "D"; break;
    case 'C': suit = "C"; break;
    case 'S': suit = "S"; break;
    default:
        cout << "Invalid suit input!\n";
        return;
    }

    // ================= SEARCH HAND =================
    for (int i = 0; i < HAND_SIZE; i++)
    {
        if (hand[i].rank == rankInput && hand[i].suit == suit)
        {
            cout << "\nCard " << rankInput << suitInput << " FOUND in your HAND at position " << i << "!\n";
            return;
        }
    }

    cout << "\nCard " << rankInput << suitInput << " not in your HAND!\n";
}