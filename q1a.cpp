#include <iostream>
#include <cstring>
using namespace std;

void ChangeLocation(char *Array, int b1, int b2) 
{
    // the abse case when teh indices meet or cross each other 
    if (b1 >= b2)
        return;

    //swap the characters in the respective indices
    char temp = Array[b1];
    Array[b1] = Array[b2];
    Array[b2] = temp;

    
    ChangeLocation(Array, b1 + 1, b2 - 1);
}

int main() {
    char Array[100];  
    cout << "Enter the string: ";
    cin >> Array;     //shud input a string in one go 

    int b1, b2;
    cout << "Enter lower and upper bounds (indices start from 1): ";
    cin >> b1 >> b2;

    int length = strlen(Array);

    //for conversion to 0 based indexing
    b1--;
    b2--;

    //error check
    if (b1 < 0 || b2 >= length || b1 >= b2) {
        cout << "Invalid bounds!" << endl;
        return 0;
    }

    
    ChangeLocation(Array, b1, b2);

    cout << "Array after changing locations: " << Array << endl;

    return 0;
}
