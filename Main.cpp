// Header files for standard input/output and file handling
#include <iostream>  // For console input and output
#include <fstream>   // For file input and output operations
#include <string>    // For string data type
#include <vector>    // For dynamic array (vector) container
#include <filesystem> // For filesystem operationsr

using namespace std;

// Structure to represent a user with username and password
struct User {
    string username;  // User's login username
    string password;  // User's login password
};

// Constant for the file where user credentials are stored
const string USERS_FILE = "users.txt";

// Function to save a new user to the users file
// Parameters: user - the User object containing username and password
// Appends the user data to the file in comma-separated format
void saveUser(const User& user) {
    ofstream file(USERS_FILE, ios::app);  // Open file in append mode
    if (file.is_open()) {
        file << user.username << "," << user.password << endl;  // Write username and password separated by comma
        file.close();
    }
}

// Function to load all users from the users file
// Returns: a vector of User objects read from the file
// Parses comma-separated username and password pairs
vector<User> loadUsers() {
    vector<User> users;  // Container to store loaded users
    ifstream file(USERS_FILE);  // Open file for reading
    string line;
    
    // Read each line from the file
    while (getline(file, line)) {
        // Find the comma separator position
        size_t commaPos = line.find(',');
        
        // Check if comma exists in the line
        if (commaPos != string::npos) {
            User user;
            // Extract username (before comma)
            user.username = line.substr(0, commaPos);
            // Extract password (after comma)
            user.password = line.substr(commaPos + 1);
            users.push_back(user);
        }
    }
    file.close();
    return users;
}

// Function to verify user credentials
// Parameters: username - username to verify, password - password to verify, users - list of all users
// Returns: true if credentials match an existing user, false otherwise
bool authenticate(const string& username, const string& password, const vector<User>& users) {
    // Iterate through all users to find a matching username and password
    for (const auto& user : users) {
        if (user.username == username && user.password == password) {
            return true;  // Credentials match
        }
    }
    return false;  // No matching user found
}

// Function to register a new user
// Prompts user for username and password, checks for duplicates, and saves if valid
void registerUser() {
    string username, password;
    
    // Get username from user
    cout << "Enter username: ";
    cin >> username;
    
    // Get password from user
    cout << "Enter password: ";
    cin >> password;

    // Load existing users from file
    vector<User> users = loadUsers();
    
    // Check if username already exists
    for (const auto& user : users) {
        if (user.username == username) {
            cout << "Username already exists!" << endl;
            return;  // Exit if username is taken
        }
    }

    // Create new user object and save to file
    User newUser = {username, password};
    saveUser(newUser);
    cout << "Registration successful!" << endl;
}

// Function to authenticate and log in a user
// Prompts for username and password, verifies against stored credentials
void loginUser() {
    string username, password;
    
    // Get username from user
    cout << "Enter username: ";
    cin >> username;
    
    // Get password from user
    cout << "Enter password: ";
    cin >> password;

    // Load all users from file for authentication
    vector<User> users = loadUsers();
    
    // Check if credentials are valid
    if (authenticate(username, password, users)) {
        cout << "Login successful! Welcome, " << username << "!" << endl;
    } else {
        cout << "Invalid username or password!" << endl;
    }
}

// Main function - Entry point of the program
// Displays menu and handles user selection until exit
int main() {
    int choice;
    
    // Loop continues until user selects exit (choice 3)
    do {
        // Display main menu
        cout << "\n=== Login Page ===" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        // Process user's choice
        switch (choice) {
            case 1:
                registerUser();  // Call register function
                break;
            case 2:
                loginUser();  // Call login function
                break;
            case 3:
                cout << "Goodbye!" << endl;  // Exit message
                break;
            default:
                cout << "Invalid choice!" << endl;  // Invalid input handling
        }
    } while (choice != 3);  // Continue loop until user exits

    return 0;  // Program ends successfully
}

