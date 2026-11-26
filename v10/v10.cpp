#include <iostream>
#include <string>
using namespace std;

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "Russian");

    int start = stoi(argv[1]);
    int end = stoi(argv[2]);

    if (start > end)
    {
        int t = start;
        start = end;
        end = t;
    }

    int count = 0;

    for (int i = start; i <= end; i++)
    {
        int number = i;
        if (number < 0) number = -number;

        int even = 0, odd = 0;

        do
        {
            int d = number % 10;
            if (d % 2 == 0) even++;
            else odd++;
            
            number = number / 10;
        } while (number > 0);

        if (even == odd)
        {
            cout << i << "\n";
            count++;
        }
    }

    cout << "\nНайдено чисел: " << count << "\n";
    cin.get();
    cin.get();

    return 0;
}