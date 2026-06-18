#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

//--------------------------------------
// Function 1: Count occurrences of 75
//--------------------------------------
int countSeventyFives(int arr[], int size)
{
    int count = 0;

    for (int i = 0; i < size; i++)
    {
        if (arr[i] == 75)
        {
            count++;
        }
    }

    return count;
}
//--------------------------------------------------
//--------------------------------------
// Function 2: Sort array (ascending)
//--------------------------------------
void sortArray(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

//--------------------------------------
// Main
//--------------------------------------
int main()
{
    srand(time(0));

    int numbers[100];

    // Fill array with random values (1–100)
    for (int i = 0; i < 100; i++)
    {
        numbers[i] = rand() % 100 + 1;
    }

    // ----------------------------
    // Question 1
    // ----------------------------
    int result = countSeventyFives(numbers, 100);
    cout << "Number occurrences of 75: " << result << endl;

    cout << endl;

    // ----------------------------
    // Question 2
    // ----------------------------
    sortArray(numbers, 100);

    cout << "Sorted array:" << endl;

    for (int i = 0; i < 100; i++)
    {
        cout << numbers[i] << " ";
    }

    cout << endl;

    return 0;
}