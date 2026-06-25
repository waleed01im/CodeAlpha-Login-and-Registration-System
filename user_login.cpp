#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class User
{
private:
    string username;
    string password;
    string confirm_password;

public:
    User() : username(""), password(""), confirm_password("") {};
    User(string uname, string pword, string cpassword) : username(uname), password(pword), confirm_password(cpassword) {};

    void Create_Account()
    {
        bool has_upper = false, has_lower = false, has_digit = false;
        bool length_valid = false;
        do
        {
            cout << "Enter username: ";
            cin >> username;
            cin.ignore();
            cout << "Enter new password: ";
            cin >> password;
            cin.ignore();
            cout << "Enter confirm password: ";
            cin >> confirm_password;
            cin.ignore();
            if (password.length() >= 8)
            {
                length_valid = true;
                for (char c : password)
                {
                    if (isupper(c))
                        has_upper = true;
                    else if (islower(c))
                        has_lower = true;
                    else if (isdigit(c))
                        has_digit = true;
                }
            }
            if (password != confirm_password)
            {
                cout << "\nPasswords do not match. Please try again." << endl;
            }
            if (!length_valid)
            {
                cout << "\nPassword must be at least 8 characters long." << endl;
            }
            if (!has_upper || !has_lower || !has_digit)
            {
                cout << "\nPassword must contain at least one uppercase letter, one lowercase letter, and one digit." << endl;
            }
        } while (has_upper == false || has_lower == false || has_digit == false || length_valid == false || password != confirm_password);
        cout << "\nUser Created Successfully!" << endl;
    }
    void load_from_file(string user )
    {
        string filename = "user_" + user + ".txt";
        ifstream file(filename);
        if (file.is_open())
        {
            while (file >> username >> password)
            {
            }
            file.close();
        }
        else
        {
            return;
        }
    }
    void login()
    {
        string name, pass;
        bool is_login = false;
        do
        {
            cin.ignore();
            cout << "Enter Username: ";
            getline(cin, name);
            cout << "Enter Password: ";
            getline(cin, pass);
            load_from_file(name);

            if (username == name && password == pass)
            {
                cout << "\n\nLogin Successful!" << endl;
                is_login = true;
                break;
            }
            else if (username != name && password == pass)
            {
                cout << "\nInvalid username. Please try again." << endl;
                // break;
            }
            else if (password != pass && username == name)
            {
                cout << "\nInvalid password. Please try again." << endl;
                // break;
            }
            else
            {
                cout << "\nInvalid username and password. Please try again." << endl;
            }
        } while (is_login);
    }
    void save_to_file()
    {
        string filename = "user_" + username + ".txt";
        ofstream file(filename, ios::app);
        if (file.is_open())
        {
            file << username << " " << password << endl;
            file.close();
        }
        else
        {
            cout << "Unable to open file." << endl;
        }
    }
    void Menu()
    {
        int choice;
        do
        {
            cout << "\n\n1. Login" << endl;
            cout << "2. Create Account" << endl;
            cout << "3. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                login();
                system("pause");
                break;
            case 2:
                Create_Account();
                save_to_file();
                system("pause");
                break;
            case 3:
                cout << "\nExiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
            }
        } while (choice != 3);
    }
};

int main()
{
    User user;
    user.Menu();
    return 0;
}