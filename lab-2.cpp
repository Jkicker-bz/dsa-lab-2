/* Lab-2: Authorization */
// *using lab#1 code as a foundation
#include <iostream>
#include <string>
using namespace std;

struct User {
    string username;
    string password;
    string role;      // Authorization role:"admin", "editor", "viewer"
    User* next;

 User(const string& u, const string& p, const string& r = "viewer") {
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};

// Inserts a new (username, password) at the END of the list.
// If username already exists, do NOT insert a duplicate; return false.
// Otherwise insert and return true.
// Time Complexity: O(n)
bool insertUser(User*& head, const string& username, const string& password) {
   User* current = head;

	while (current != nullptr) {
	if (current->username == username){
	    return false;
	}
	current = current->next;
     }
	User* newUser = new User(username, password);
	if(head == nullptr) {
	    head = newUser;
	    return true;
	}

	current = head;
	while (current->next != nullptr){
	    current = current->next;
	}
	current->next = newUser;

    return true;
}

// Returns true if (username, password) matches an existing node; false otherwise.
bool authenticate(User* head, const string& username, const string& password) {
   User* current = head;
	while(current != nullptr){
	    if(current->username == username && current->password == password){
		return true;
	    }
	current = current->next;
	}
    return false;
}

// Prints usernames in order, separated by " -> " then " -> NULL".
// Example: alice -> bob -> charlie -> NULL
// Time Complexity: O(n)
void printUsers(User* head) {
	cout << "User List: ";
	User* current = head;
	while (current != nullptr){
	    cout << current->username << " | " << current->role << " -> ";
	    current = current->next;
	}
	cout << "NULL\n";
}

int main() {
    // Write code here to test your implementation
	User* head = nullptr;

	cout << (insertUser(head, "alice", "1234") ? "Inserted\n" : "Duplicate\n");
	printUsers(head);

	cout << (insertUser(head, "bob", "abcd") ? "Inserted\n" : "Duplicate\n");
	printUsers(head);

	cout << (insertUser(head, "alice", "xxxx") ? "Inserted\n" : "Duplicate\n");
	printUsers(head);

	cout << (insertUser(head, "charlie", "pass") ? "Inserted\n" : "Duplicate\n");
	printUsers(head);

	cout << (insertUser(head, "david", "password123") ? "Inserted\n" : "Duplicate\n");
	printUsers(head);

	printUsers(head);
    return 0;
}
