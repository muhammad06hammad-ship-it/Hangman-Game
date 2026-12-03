#include <iostream>
using namespace std;

void print_hangman(int wrong) {
cout<<endl<<"__________"<<endl;
    cout<<" |/     |"<<endl;
    if (wrong>=1) {
        cout<<" |      O"<<endl;
    }
    else
        cout<<" |"<<endl;

    if (wrong>=2) {
        cout<<" |      |"<<endl;
    }
    else
        cout<<" |"<<endl;
    if (wrong>=3) {
        cout<<" |     /";
    }
    else
        cout<<" |      ";
    if (wrong>=2) {
        cout<<"|";
    }
    else
        cout<<" "<<endl;
    if (wrong>=4)
        cout<<"\\"<<endl;
    if (wrong>=5)
        cout<<" |     /";
    else
        cout << " |      ";
    if (wrong>=6)
        cout<<" \\"<<endl;
    cout << " |\n";
    cout << "_|_________\n";
}


int main() {
    print_hangman(6);
    return 0;
}
