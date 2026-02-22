#include <iostream>
#include <string>

using namespace std;

bool loginUser(const string& username, const string& password) {
    const string validUsername = "admin";
    const string validPassword = "password123";

    return (username == validUsername && password == validPassword);
}

void loginModule() {
    string username;
    string password;

    cout << "Welcome to the College Computer Network Monitoring System" << endl;
    cout << "Please enter your username: ";
    cin >> username;
    cout << "Please enter your password: ";
    cin >> password;

    if (loginUser(username, password)) {
        cout << "Login successful!" << endl;
    } else {
        cout << "Invalid username or password. Please try again." << endl;
        loginModule(); // Retry login
    }
}