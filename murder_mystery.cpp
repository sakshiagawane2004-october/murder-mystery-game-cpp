#include <iostream>
#include <string>
#include <conio.h>

using namespace std;

class Person
{
public:
    string name, role, alibi;

    Person() {} // Default constructor

    Person(string n, string r, string a)
    {
        name = n;
        role = r;
        alibi = a;
    }

    void displaydata()
    {
        cout << "Name: " << name << "\n";
        cout << "Role: " << role << "\n";
        cout << "Alibi: " << alibi << "\n";
        cout << "--------------------------\n";
    }
};

class Character : public Person
{
public:
    Character() : Person() {} // Default constructor

    Character(string n, string r, string a) : Person(n, r, a) {}
};

class Mystery
{
public:
    string scenario, clue, killer;
    int scenarioNumber;

    Mystery() : scenarioNumber(0) {}

    void setscenario1()
    {
        scenario = "Mr. John was found dead in his mansion at 10 PM.\n"
                   "There were four people present at the time.\n"
                   "Each person has an alibi, but one of them is lying...";
        clue = "The security cameras were disabled between 9:45 PM to 10:45 PM.\n"
               "The person responsible likely had access to the security system.";
        killer = "butler";
        scenarioNumber = 1;
    }

    void setscenario2()
    {
        scenario = "Mrs. Rose was poisoned at the dinner table.\n"
                   "There were four guests seated nearby.\n"
                   "One of them slipped poison into her drink...";
        clue = "A bottle of poison was found in the kitchen trash.\n"
               "The person responsible likely had access to the kitchen.";
        killer = "chef";
        scenarioNumber = 2;
    }

    void displayscenario()
    {
        cout << "\n========== MURDER SCENARIO ==========\n";
        cout << scenario << "\n";
        cout << "=====================================\n";
    }

    void displayclue()
    {
        cout << "\n========== CLUE ==========\n";
        cout << clue << "\n";
        cout << "==========================\n";
    }

    string revealkiller(string guess)
    {
        if (guess == killer)
        {
            return "\nCorrect! The killer is the " + killer + ".\n";
        }
        else
        {
            return "\nWrong! That's not the killer.\n";
        }
    }

    void displayExplanation()
    {
        if (scenarioNumber == 1)
        {
            cout << "\nExplanation:\n";
            cout << "The butler had access to the security system.\n";
            cout << "He claimed to have been serving dinner,\n";
            cout << "but the kitchen staff confirmed that dinner had already been served earlier.\n";
        }
        else if (scenarioNumber == 2)
        {
            cout << "\nExplanation:\n";
            cout << "The chef had access to the kitchen.\n";
            cout << "He claimed to have left early, but the bottle of poison was found in the trash.\n";
            cout << "Only someone with access to the kitchen could have hidden it there.\n";
        }
    }
};

void welcomeScreen()
{
    clrscr();
    cout << "=============================\n";
    cout << "  Welcome to Murder Mystery  \n";
    cout << "=============================\n";
    cout << "Press any key to continue...\n";
    getch();
}

int main()
{
    Mystery game;
    Character suspects[4]; // Now works because of the default constructor

    welcomeScreen();

    int choice;
    clrscr();
    cout << "Choose a scenario:\n";
    cout << "1. Murder in the Mansion\n";
    cout << "2. Poison at the Dinner Table\n";
    cout << "Enter choice (1/2): ";
    cin >> choice;
    cin.ignore();

    if (choice == 1)
    {
        game.setscenario1();
        suspects[0] = Character("Anna", "Maid", "Was cleaning the kitchen.");
        suspects[1] = Character("James", "Butler", "Was serving dinner.");
        suspects[2] = Character("Robert", "Chef", "Was preparing dessert.");
        suspects[3] = Character("Michael", "Driver", "Was in the garage.");
    }
    else if (choice == 2)
    {
        game.setscenario2();
        suspects[0] = Character("Emma", "Housekeeper", "Was arranging flowers.");
        suspects[1] = Character("David", "Gardener", "Was trimming the hedge.");
        suspects[2] = Character("Sophia", "Secretary", "Was making business calls.");
        suspects[3] = Character("Robert", "Chef", "Was preparing dinner.");
    }
    else
    {
        cout << "\nInvalid choice. Exiting game.\n";
        return 0;
    }

    clrscr();
    game.displayscenario();
    cout << "\nPress any key to continue...";
    getch();

    clrscr();
    cout << "\n========== SUSPECTS LIST ==========\n";
    for (int i = 0; i < 4; i++)
    {
        suspects[i].displaydata();
    }
    cout << "\nPress any key to continue...";
    getch();

    clrscr();
    game.displayclue();
    cout << "\nPress any key to continue...";
    getch();

    clrscr();
    cout << "\nYou have 3 attempts to find the killer...\n";
    string guess;
    int attempts = 3;

    while (attempts > 0)
    {
        cout << "Who is the killer? ";
        cin >> guess;
        cout << game.revealkiller(guess);

        if (guess == game.killer)
        {
            game.displayExplanation();
            break;
        }
        else
        {
            attempts--;
            if (attempts > 0)
            {
                cout << "\nTry again! Attempts left: " << attempts << "\n";
            }
        }
    }

    if (guess != game.killer)
    {
        cout << "\nYou're out of attempts! The killer was the " << game.killer << ".\n";
        game.displayExplanation();
    }

    cout << "\nPress any key to exit...";
    getch();

    return 0;
}
