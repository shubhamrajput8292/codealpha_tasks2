#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

const string DATABASE_FILE = "user_credentials.txt";

// Function to load user credentials from the file
unordered_map<string, string> loadCredentials() {
    unordered_map<string, string> credentials;
    ifstream file(DATABASE_FILE);
    if (file.is_open()) {
        string username, password;
        while (file >> username >> password) {
            credentials[username] = password;
        }
        file.close();
    }
    return credentials;
}

// Function to save user credentials to the file
void saveCredentials(const unordered_map<string, string>& credentials) {
    ofstream file(DATABASE_FILE);
    if (file.is_open()) {
        for (const auto& pair : credentials) {
            file << pair.first << " " << pair.second << endl;
        }
        file.close();
    }
}

// Registration function
void registerUser() {
    string username, password;
    cout << "Enter a username: ";
    cin >> username;
    cout << "Enter a password: ";
    cin >> password;

    unordered_map<string, string> credentials = loadCredentials();

    if (credentials.find(username) != credentials.end()) {
        cout << "Error: Username already exists. Please choose a different username." << endl;
        return;
    }

    credentials[username] = password;
    saveCredentials(credentials);
    cout << "Registration successful!" << endl;
}

// Login function
void loginUser() {
    string username, password;
    cout << "Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;

    unordered_map<string, string> credentials = loadCredentials();

    if (credentials.find(username) != credentials.end() && credentials[username] == password) {
        cout << "Login successful! Welcome, " << username << "!" << endl;
    } else {
        cout << "Error: Invalid username or password." << endl;
    }
}

int main() {
    int choice;
    do {
        cout << "\nLogin and Registration System" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting the system. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 3);

    return 0;
}