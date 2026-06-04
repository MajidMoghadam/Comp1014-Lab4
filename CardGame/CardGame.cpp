#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    // Enable UTF-8 output
    SetConsoleOutputCP(CP_UTF8);

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    srand(time(0));

    string ranks[] =
    {
        "A", "2", "3", "4", "5", "6",
        "7", "8", "9", "10", "J", "Q", "K"
    };

    string suits[] =
    {
        "♥", "♦", "♣", "♠"
    };

    const int HAND_SIZE = 5;

    string handRanks[HAND_SIZE];
    string handSuits[HAND_SIZE];

    // Generate random cards
    for (int i = 0; i < HAND_SIZE; i++)
    {
        int randomRank = rand() % 13;
        int randomSuit = rand() % 4;

        handRanks[i] = ranks[randomRank];
        handSuits[i] = suits[randomSuit];
    }

    // Top border
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }
    cout << endl;

    // Top rank
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "|" << handRanks[i];

        if (handRanks[i].length() == 1)
        {
            cout << "    | ";
        }
        else
        {
            cout << "   | ";
        }
    }
    cout << endl;

    // Suit row
    for (int i = 0; i < HAND_SIZE; i++)
    {
        SetConsoleTextAttribute(hConsole, 7); // white
        cout << "|  ";

        if (handSuits[i] == "♥" || handSuits[i] == "♦")
        {
            SetConsoleTextAttribute(hConsole, 12); // red
        }
        else
        {
            SetConsoleTextAttribute(hConsole, 7); // white
        }
        cout << handSuits[i];
        SetConsoleTextAttribute(hConsole, 7); // white
        cout << "  | ";
        
    }
    cout << endl;
    

    // Bottom rank
    for (int i = 0; i < HAND_SIZE; i++)
    {
        if (handRanks[i].length() == 1)
        {
            cout << "|    " << handRanks[i] << "| ";
        }
        else
        {
            cout << "|   " << handRanks[i] << "| ";
        }
    }
    cout << endl;

    // Bottom border
    for (int i = 0; i < HAND_SIZE; i++)
    {
        cout << "+-----+ ";
    }
    cout << endl;

    return 0;
}