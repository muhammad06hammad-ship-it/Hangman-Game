#include <iostream>
#include<fstream>
#include<cstring>
#include<cstdlib>
#include<ctime>
#include <string>
#include<windows.h>
using namespace std;
 const int MAX = 100;
struct Word
{
    char category[30];
    char word[30];
};

struct Game {
    char secret_word[30];
    char hidden_word[30];
    char secret_category[30];
    char guessed_alphabets[26];
    int total_guessed;
    int total_wrong;
    int total_hints;
};

struct Statistics {
    int total_games=0;
    int games_won=0;
    int games_lost=0;
    int total_wrong_guesses=0;
};

struct MathQuestion
{
    string category;
    string question;
    int answer;
};

struct GeneralQuestion
{
    char category[30];
    char question[200];
    char answer[100];
};

void update_statistics(Statistics &stats, const Game &game, bool won);
void show_statistics(const Statistics &stats);
void start_game(Game &game, char word[], char category[]);
void guess_alphabet(Game &game, char alphabet);
bool check_win(const Game &game);
void show_word(const Game &game);
void to_upper_case(char word[]);
int load_words(Word words[]);
void show_categories(Word words[], int count);
void print_hangman(int wrong);
void computer_mode(Statistics &stats);
void main_menu();
bool read_int(int &value);
void two_player_mode(Statistics &stats);
void game_hint(Game &game);
void number_guessing_mode(Statistics &stats);
int load_math_questions(MathQuestion questions[]);
void show_math_categories(MathQuestion questions[], int count);
void play_number_game(MathQuestion questions[], int count, string category, Statistics &stats);
int load_general_questions(GeneralQuestion general_questions[]);
void show_general_question_categories(GeneralQuestion general_questions[], int count);
void select_random_general_questions(GeneralQuestion general_questions[], int count,char selected_category[],int selected_indexes[]);
bool check_general_question_answer(Game &game, GeneralQuestion general_question);
void general_questions_mode(Game &game, Statistics &stats);

void set_color(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


void clean_category(char category[])
{
    int start=0;
    while(category[start]==' ')
    {
        start++;
    }
    int i=0;
    while(category[start]!='\0')
    {
        category[i]=category[start];
        i++;
        start++;
    }
    category[i]='\0';
    int len=strlen(category);
    while(len>0 && category[len-1]==' ')
    {
        category[len-1]='\0';
        len--;
    }
    to_upper_case(category);
}

void update_statistics(Statistics &stats, const Game &game, bool won) {
    stats.total_games++;
    stats.total_wrong_guesses += game.total_wrong;
    if (won)
    {
        stats.games_won++;
    }
    else
    {
        stats.games_lost++;
    }
}

void show_statistics(const Statistics &stats) {
    set_color(11);
    cout << "\n================================" << endl;
    cout << "        GAME STATISTICS         " << endl;
    cout << "================================" << endl;
    set_color(15);
    cout << "Total Games: " << stats.total_games << endl;
    set_color(10);
    cout << "Games Won: " << stats.games_won << endl;
    set_color(12);
    cout << "Games Lost: " << stats.games_lost << endl;
    set_color(14);
    cout << "Total Wrong Guesses: " << stats.total_wrong_guesses << endl;
    set_color(15);
}


void start_game(Game &game,char word[],char category[]) {
   strcpy(game.secret_word,word);
    strcpy(game.secret_category,category);
    int len=strlen(word);
    for (int i=0;i<len;i++) {
        game.hidden_word[i]='_' ;
    }
    game.hidden_word[len]='\0';
    game.total_guessed=0;
    game.total_wrong=0;
    game.total_hints=0;
    for (int i = 0; i < 26; i++)
    {
        game.guessed_alphabets[i] = '\0';
    }
}

void guess_alphabet(Game &game, char alphabet) {
    if (alphabet>='a'&&alphabet<='z') {
        alphabet=alphabet-32;
    }

    if (alphabet<'A'||alphabet>'Z') {
        cout<<"enter a valid alphabet"<<endl;
        return;
    }

    for (int i=0;i<game.total_guessed;i++) {
        if (game.guessed_alphabets[i]==alphabet) {
            cout<<"You have already guessed this alphabet"<<endl;
            return;
        }
    }

    if (game.total_guessed < 26)
    {
        game.guessed_alphabets[game.total_guessed] = alphabet;
        game.total_guessed++;
    }

    bool found=false;

    for (int i=0;game.secret_word[i]!='\0';i++) {
        if (game.secret_word[i]==alphabet) {
            game.hidden_word[i]=alphabet;
          found=true;
        }
    }

    if (found) {
        set_color(10);
        cout<<"CORRECT GUESS"<<endl;
    }
    else {
        set_color(12);
        cout<<"WRONG GUESS"<<endl;
        game.total_wrong++;
    }
    set_color(15);

}

bool check_win(const Game &game) {
    return strcmp(game.secret_word,game.hidden_word)==0;
}

void show_word(const Game &game) {
    cout<<endl;
    cout<<"CATEGORY: "<<game.secret_category<<endl;
    cout<<"WORD: ";
    for (int i=0;game.hidden_word[i]!='\0' ;i++) {
        cout<<game.hidden_word[i]<<" ";
    }
    cout<<endl;
    cout<<"WRONG GUESSES: "<<game.total_wrong<<"/6"<<endl;
}

void show_keyboard(const Game &game)
{
    set_color(14);
    cout << "\n========== ALPHABET KEYBOARD ==========\n\n";
    set_color(15);
    for (char alphabet = 'A'; alphabet <= 'Z'; alphabet++)
    {
        bool guessed = false;
        bool correct = false;
        for (int i = 0; i < game.total_guessed; i++)
        {
            if (game.guessed_alphabets[i] == alphabet)
            {
                guessed = true;
                break;
            }
        }
        if (guessed)
        {
            for (int i = 0; game.secret_word[i] != '\0'; i++)
            {
                if (game.secret_word[i] == alphabet)
                {
                    correct = true;
                    break;
                }
            }
        }
        if (guessed && correct)
        {
            set_color(10);         }
        else if (guessed && !correct)
        {
            set_color(12);        }
        else
        {
            set_color(15);
        }
        cout << " " << alphabet << " ";
        if (alphabet == 'G'||alphabet == 'N' || alphabet == 'U')
        {
            cout << endl;
        }
    }
    set_color(14);
    cout <<"\n======================================\n";
    set_color(15);
}

void to_upper_case(char word[])
{
    for (int i = 0; word[i] != '\0'; i++)
    {
        if (word[i] >= 'a' && word[i] <= 'z')
        {
            word[i] = word[i] - 32;
        }
    }
}

int load_words(Word words[])
{
    ifstream file("words.txt");

    if (!file)
    {
        cout << "File not found!\n";
        return 0;
    }

    int count = 0;

    while (count < MAX &&
           file.getline(words[count].category, 30, ':'))
    {
        if (!file.getline(words[count].word, 30))
        {
            break;
        }

        clean_category(words[count].category);
        to_upper_case(words[count].word);

        count++;
    }

    file.close();

    return count;
}


void show_categories(Word words[], int count) {
    cout<<endl;
    cout<<"AVAILABLE CATEGORIES:"<<endl;
    for (int i = 0; i < count; i++) {
        bool duplicate=false;
        for (int j = 0; j < i; j++) {
           if (strcmp(words[i].category, words[j].category)==0) {
               duplicate=true;
               break;
           }
        }
        if (!duplicate) {
            cout<<words[i].category<<endl;
        }
    }

}

void play_number_game(MathQuestion questions[],int count,string category,Statistics &stats) {
    int selected_questions[5],selected_count=0,choice;
    while(selected_count<5)
    {
        choice=rand()%count;
        if(questions[choice].category==category)
        {
            bool already_selected=false;
            for(int i=0;i<selected_count;i++)
            {
                if(selected_questions[i]==choice)
                {
                    already_selected=true;
                    break;
                }
            }
            if(!already_selected)
            {
                selected_questions[selected_count]=choice;
                selected_count++;
            }
        }
    }
    int wrong=0;
    bool won=true;
    for(int i=0;i<5;i++)
    {
        cout<<endl<<"Question "<<i+1<<" of 5"<<endl;
        cout<<questions[selected_questions[i]].question<<endl;
        bool correct=false;
        while(!correct && wrong<6)
        {
            int answer;
            cout<<"Enter your answer: ";
            if(!(cin>>answer))
            {
                cin.clear();
                cin.ignore(1000,'\n');
                cout<<"Please enter numbers only!"<<endl;
                continue;
            }

            if(answer==questions[selected_questions[i]].answer)
            {
                cout<<"Correct answer!"<<endl;
                correct=true;
            }
            else
            {
                wrong++;
                cout<<"Wrong answer! Try again."<<endl;
                print_hangman(wrong);
            }

            if(wrong==6)
            {
                won=false;
                break;
            }
        }
        if(!won)
        {
            break;
        }
    }

    if(won) {
        cout<<endl<<"Congratulations! You completed all 5 questions!"<<endl;
    }
    else {
        cout<<endl<<"Game Over! You reached 6 wrong answers."<<endl;
    }

    stats.total_games++;

    if(won) {
        stats.games_won++;
    }
    else {
        stats.games_lost++;
    }

    stats.total_wrong_guesses+=wrong;
}


void number_guessing_mode(Statistics &stats)
{
    MathQuestion question[MAX];
    int count=load_math_questions(question);
    if(count==0)
    {
        cout<<"NO MATH QUESTIONS FOUND"<<endl;
        return;
    }
    show_math_categories(question,count);
    string category;
    cout<<endl<<"ENTER CATEGORY YOU WANT TO PLAY: ";
    cin>>category;
    for(int i=0;category[i]!='\0';i++)
    {
        if(category[i]>='a' && category[i]<='z')
        {
            category[i]-=32;
        }
    }
    int category_count=0;
    for(int i=0;i<count;i++)
    {
        if(question[i].category==category)
        {
            category_count++;
        }
    }
    if(category_count<5)
    {
        cout<<"INVALID CATEGORY OR NOT ENOUGH QUESTIONS!"<<endl;
        return;
    }
    play_number_game(question,count,category,stats);
}


void welcome_screen()
{
    system("cls");

    set_color(11);

    cout << "\n";
    cout << "============================================\n";
    cout << "                                            \n";
    cout << "       HHH   HHH   AAAAA   N   N  GGGGG     \n";
    cout << "       HHH   HHH  AAAAAAA  NN  N  G         \n";
    cout << "       HHHHHHHHH  AA   AA  N N N  G  GGG    \n";
    cout << "       HHH   HHH  AAAAAAA  N  NN  G    G    \n";
    cout << "       HHH   HHH  AA   AA  N   N   GGGGG    \n";
    cout << "                                            \n";
    cout << "              HANGMAN GAME                  \n";
    cout << "============================================\n";
    set_color(14);
    cout << "\n          WELCOME TO THE GAME!\n";
    set_color(10);
    cout << "\n         Guess the word and WIN!\n";
    set_color(15);
    cout << "\n";
    system("pause");
}



void print_hangman(int wrong)
{
    cout << endl;

    set_color(11);
    cout << "       __________" << endl;
    cout << "        |/     |" << endl;

    set_color(14);
    if (wrong >= 1) {
        cout << "        |      O" << endl;
    }
    else {
        cout << "        |" << endl;
    }
    set_color(10);
    cout << "        |     ";
    if (wrong >= 3) cout << "/";
    else cout << " ";
    if (wrong >= 2) cout << "|";
    else cout << " ";
    if (wrong >= 4) cout << "\\";
    cout << endl;
    cout << "        |     ";
    if (wrong >= 5) cout << "/";
    else cout << " ";
    cout << " ";
    if (wrong >= 6) cout << "\\";
    cout << endl;
    set_color(11);
    cout << "        |" << endl;
    cout << "       _|_________" << endl;
    set_color(15);
}

void select_random_general_questions(GeneralQuestion general_questions[],int count,char selected_category[],int selected_indexes[])
{
    int available_indexes[MAX];
    int available_count = 0;
    for (int i=0;i<count; i++)
    {
        if (strcmp(general_questions[i].category, selected_category) == 0)
        {
            available_indexes[available_count]=i;
            available_count++;
        }
    }
    for (int i=0;i<5;i++)
    {
        int random_index=rand()%available_count;
        selected_indexes[i]=available_indexes[random_index];
        available_indexes[random_index]=available_indexes[available_count - 1];
        available_count--;
    }
}

bool check_general_question_answer(Game &game, GeneralQuestion general_question)
{
    char user_answer[100];
    cout <<"YOUR ANSWER: ";
    cin.getline(user_answer, 100);
    for (int i = 0; user_answer[i] !='\0'; i++)
    {
        if (user_answer[i]>='a' && user_answer[i]<='z')
        {
            user_answer[i]=user_answer[i]-32;
        }
    }
    if (strcmp(user_answer,general_question.answer)== 0)
    {
        cout<<"CORRECT ANSWER!"<<endl;
        return true;
    }
    else
    {
        cout<<"WRONG ANSWER! TRY AGAIN."<<endl;
        game.total_wrong++;
        print_hangman(game.total_wrong);
        return false;
    }
}

void general_questions_mode(Game &game, Statistics &stats){
    game.total_wrong=0;
    GeneralQuestion general_questions[MAX];
    int count;
    count = load_general_questions(general_questions);
    if (count==0)
    {
        cout << "No questions available :( !"<<endl;
        return;
    }
    show_general_question_categories(general_questions, count);
    char selected_category[30];
    cout<<endl;
    cout << "Enter category: ";
    cin.getline(selected_category, 30);
    clean_category(selected_category);
    int category_count=0;

    for(int i=0;i<count;i++)
    {
        if(strcmp(general_questions[i].category,selected_category)==0)
        {
            category_count++;
        }
    }
    if(category_count<5)
    {
        cout<<"INVALID CATEGORY OR NOT ENOUGH QUESTIONS! -_- "<<endl;
        return;
    }
    int selected_indexes[5];
    select_random_general_questions(general_questions, count, selected_category, selected_indexes);
    for (int i = 0; i<5; i++)
    {
        if (game.total_wrong >=6)
        {
            cout <<endl<< "GAME OVER! -_- "<<endl;
            break;
        }
        cout <<endl<<"========== QUESTION# " << i + 1 << " =========="<<endl;
        cout << general_questions[selected_indexes[i]].question << endl;

        bool correct=false;
        while(!correct && game.total_wrong<6)
        {
            correct=check_general_question_answer(game, general_questions[selected_indexes[i]]);
        }
        if(correct)
        {
            cout<<"YOU ANSWERED CORRECTLY!"<<endl;
        }
    }
    if (game.total_wrong >=6)
    {
        cout <<endl <<"YOU LOST , SO SAD :( !"<<endl;
    }
    else
    {
        cout << "THIS MODE COMPLETED,BOOM!.YOU ANSWERED ALL THE QUESTIONS CORRECTLY!"<<endl;
    }
    update_statistics(stats, game, game.total_wrong < 6);
}

void computer_mode(Statistics &stats) {
    Game game;
    char word[30];
    char category[30];
    cout<<"===== COMPUTER MODE ====="<<endl;
    cout<<"PLAYER:" << endl;
    cout<<"Enter category: ";
    cin.width(30);
    cin>>category;
    cin.ignore(1000, '\n');
    to_upper_case(category);
    cout<<"Enter secret word: ";
    cin.width(30);
    cin>>word;
    cin.ignore(1000, '\n');
    to_upper_case(word);
    start_game(game,word,category);
    cout<<endl<<"COMPUTER'S TURN"<<endl;

    while (game.total_wrong<6 && !check_win(game)) {
        show_word(game);
        print_hangman(game.total_wrong);
        show_keyboard(game);
        if (game.total_guessed >= 26)
        {
            break;
        }
        char alphabet;
        bool already_guessed;
        do {
            alphabet='A'+rand()%26;
            already_guessed=false;
            for (int i=0;i<game.total_guessed;i++) {
                if (game.guessed_alphabets[i]==alphabet) {
                    already_guessed=true;
                    break;
                }
            }
        }while (already_guessed);
        Sleep(1500);
        cout<<endl<<"Computer guesses: "<<alphabet<<endl;
        guess_alphabet(game,alphabet);
        Sleep(1000);
    }
    show_word(game);
    print_hangman(game.total_wrong);
    if (check_win(game)) {
        set_color(10);
        cout<<endl<<"COMPUTER WINS!"<<endl;
        update_statistics(stats, game, true);
    }
    else {
        set_color(12);
        cout<<endl<<"COMPUTER LOSES!"<<endl;
        cout<<"The actual word was: "<<game.secret_word<<endl;
        update_statistics(stats, game, false);
    }
    set_color(15);
}

void main_menu() {
    set_color(11);
    cout << "\n";
    cout << "========================================\n";
    cout << "             HANGMAN GAME               \n";
    cout << "========================================\n";
    set_color(14);
    cout << "              MAIN MENU                 \n";
    set_color(10);
    cout<<"1. Play Game"<<endl;
    cout<<"2. Display Categories"<<endl;
    cout<<"3. Two Player Mode"<<endl;
    cout<<"4. Computer Mode"<<endl;
    cout<<"5. Number Guessing Mode"<<endl;
    cout<<"6. General Questions Mode"<<endl;
    cout<<"7. Game Statistics"<<endl;
    set_color(12);
    cout<<"8. Exit"<<endl;
    set_color(11);
    cout<<"========================================\n"<<endl;
    set_color(15);
    cout<<"Enter choice: ";
}
bool read_int(int &value)
{
    if (cin >> value)
    {
        char extra;
        if (cin.get(extra) && extra != '\n')
        {
            cin.clear();
            cin.ignore(1000, '\n');
            return false;
        }
        return true;
    }
    cin.clear();
    cin.ignore(1000, '\n');
    return false;
}



void two_player_mode(Statistics &stats) {
    Game game;
    char word[30];
    char category[30];

    cout<<"====TWO PLAYER MODE===="<<endl;
    cout<<"PLAYER 1:"<<endl;
    cout<<"Enter category:";
    cin.width(30);
    cin>>category;
    cin.ignore(1000,'\n');
    to_upper_case(category);
    cout<<endl<<"Enter word:";
    cin.width(30);
    cin>>word;
    cin.ignore(1000,'\n');
    to_upper_case(word);


    start_game(game,word,category);

    cout<<"PLAYER 2:"<<endl;

    while (game.total_wrong <6 && !check_win(game)) {
        show_word(game);
        print_hangman(game.total_wrong);
        show_keyboard(game);
        char entered_word[30];

        cout << "Enter an alphabet (or ? for hint): ";
        cin.width(30);
        cin >> entered_word;

        if (strcmp(entered_word, "?") == 0)
        {
            game_hint(game);
            continue;
        }

        if (strlen(entered_word) != 1)
        {
            cout << "Enter only one alphabet!" << endl;
            continue;
        }

        guess_alphabet(game, entered_word[0]);

    }

    show_word(game);
    print_hangman(game.total_wrong);

    if (check_win(game)) {
        set_color(10);
        cout<<"PLAYER 2 WINS!!!"<<endl;
        update_statistics(stats, game, true);
    }
    else {
        set_color(12);
        cout<<"PLAYER 2 LOSES!!!"<<endl;
        cout<<"The actual word was "<<game.secret_word<<endl;
        update_statistics(stats, game, false);
    }
    set_color(15);
}


void game_hint(Game &game) {
    if (game.total_wrong >= 6 || check_win(game))
    {
        cout << "No hint available! The game is over." << endl;
        return;
    }
    if (game.total_hints >= 3)
    {
        cout << "You have already used all 3 hints!" << endl;
        return;
    }
    bool given_hint=false;

    for (int i=0;game.secret_word[i]!='\0';i++) {
        if (game.hidden_word[i] == '_') {
            char alphabet=game.secret_word[i];

            for (int j=0;game.secret_word[j]!='\0';j++) {

                if (game.secret_word[j] == alphabet) {
                    game.hidden_word[j] = alphabet;
                }
            }
            bool already_guessed = false;

            for (int j = 0; j < game.total_guessed; j++)
            {
                if (game.guessed_alphabets[j] == alphabet)
                {
                    already_guessed = true;
                    break;
                }
            }
            if (!already_guessed && game.total_guessed < 26)
            {
                game.guessed_alphabets[game.total_guessed] = alphabet;
                game.total_guessed++;
            }
            game.total_wrong++;
            game.total_hints++;
            cout<<"THE SECRET ALPHABET IS: "<<alphabet<<endl;
            cout<<"You used one hint. One wrong attempt added!"<<endl;
            cout<<"HINTS USED: "<<game.total_hints<<"/3"<<endl;
            print_hangman(game.total_wrong);
            given_hint = true;
            break;
        }
    }
    if (!given_hint) {
        cout<<"THE WHOLE WORD IS ALREADY GUESSED!, NO HINT AVAILABLE"<<endl;
    }
}



int load_math_questions(MathQuestion questions[])
{
    ifstream file("numbers.txt");
    if (!file)
    {
        cout<<"Unable to open numbers.txt!"<<endl;
        return 0;
    }
    int count=0;
    while(count<MAX && getline(file,questions[count].category,':'))
    {
        if(!getline(file,questions[count].question,':'))
        {
            break;
        }
        file>>questions[count].answer;
        file.ignore(1000,'\n');
        while(questions[count].category.length()>0 &&
              questions[count].category[0]==' ')
        {
            questions[count].category.erase(0,1);
        }
        while(questions[count].category.length()>0 &&
              questions[count].category[questions[count].category.length()-1]==' ')
        {
            questions[count].category.erase(questions[count].category.length()-1);
        }
        for(int i=0;questions[count].category[i]!='\0';i++)
        {
            if(questions[count].category[i]>='a' &&
               questions[count].category[i]<='z')
            {
                questions[count].category[i]-=32;
            }
        }
        count++;
    }
    file.close();
    return count;
}



void show_math_categories(MathQuestion questions[],int count)
{
    cout<<endl<<"MATH QUESTION CATEGORIES:"<<endl;
    for(int i=0;i<count;i++)
    {
        bool already_shown=false;
        for(int j=0;j<i;j++)
        {
            if(questions[i].category==questions[j].category)
            {
                already_shown=true;
                break;
            }
        }
        if(!already_shown)
        {
            cout<<questions[i].category<<endl;
        }
    }
}


int load_general_questions(GeneralQuestion general_questions[])
{
    ifstream file("questions.txt");

    if (!file)
    {
        cout<<"Error opening in questions.txt!"<<endl;
        return 0;
    }
    int count=0;
    while(count<MAX &&file.getline(general_questions[count].category,30,'|') &&file.getline(general_questions[count].question,200,'|') &&file.getline(general_questions[count].answer,100))
    {
        clean_category(general_questions[count].category);
        to_upper_case(general_questions[count].answer);
        count++;
    }
    file.close();
    return count;
}

void show_general_question_categories(GeneralQuestion general_questions[], int count)
{
    cout<<endl;
    cout << "Available Categories:"<<endl;
    for (int i = 0; i < count; i++)
    {
        bool already_displayed = false;
        for (int j = 0; j < i; j++)
        {
            if (strcmp(general_questions[i].category,general_questions[j].category) == 0)
            {
                already_displayed = true;
                break;
            }
        }
        if (!already_displayed)
        {
            cout << general_questions[i].category << endl;
        }
    }
}

int main()
{
    srand(time(NULL));
    Word words[MAX];
    Game game;
    Statistics stats;
    int count = load_words(words);
    welcome_screen();
    int choice=-1;

    while (true)
    {
        main_menu();

        if (!read_int(choice))
        {
            cout << "Please enter numbers only!" << endl;
            continue;
        }

        if (choice < 1 || choice > 8)
        {
            cout << "Please enter a valid choice!" << endl;
            continue;
        }

        if (choice == 8)
        {
            cout << "GAME END!-THANKS FOR PLAYING! (^_^) " << endl;
            break;
        }

    switch (choice) {
        case 1: {
            if (count == 0)
            {
                cout<<"No words available!"<<endl;
                break;
            }
            int random_number=rand()%count;
            char random_word[30];
            char random_category[30];

            strcpy(random_word,words[random_number].word);
            strcpy(random_category,words[random_number].category);

            start_game(game, random_word, random_category);

            while (game.total_wrong < 6 && !check_win(game)) {
                show_word(game);
                print_hangman(game.total_wrong);
                show_keyboard(game);

                char entered_word[30];

                cout << "\nEnter one alphabet (or ? for hint): ";
                cin.width(30);
                cin >> entered_word;

                if (strcmp(entered_word, "?") == 0)
                {
                    game_hint(game);
                    continue;
                }

                if (strlen(entered_word) != 1)
                {
                    cout << "Please enter only ONE character!"<<endl;
                    continue;
                }
                guess_alphabet(game, entered_word[0]);
            }

            show_word(game);
            print_hangman(game.total_wrong);

            if (check_win(game))
            {
                set_color(10);
                cout << "\n******** YOU WIN! ********" << endl;
                update_statistics(stats, game, true);
            }
            else
            {
                set_color(12);
                cout << "\n******** YOU LOSE! ********" << endl;
                cout << "The Actual word was: "
                     << game.secret_word << endl;
                update_statistics(stats, game, false);
            }
            set_color(15);
            break;
        }
        case 2: {
            if (count == 0)
            {
                cout << "No categories available!" << endl;
                break;
            }
            show_categories(words, count);
            break;
        }
        case 3:
        {
            two_player_mode(stats);
            break;
        }
        case 4:
        {
            computer_mode(stats);
            break;
        }
        case 5: {
            number_guessing_mode(stats);
            break;
        }
        case 6: {
            general_questions_mode(game, stats);
            break;
        }
        case 7: {
            show_statistics(stats);
            break;
        }

        }
    }

    return 0;
}
