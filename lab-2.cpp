/* Lab-2: Authorization */
// *using lab#1 code as a foundation
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct User {
    string username;
    string password;
    vector<string> permissions;      // Fine-grained authorization for permissions : "admin" , "viewer", "editor"
    User* next;

 User(const string& u, const string& p, const vector<string>& perms = {"view"}) {
        username = u;
        password = p;
        permissions = perms;
        next = nullptr;
    }
};

// Inserts a new (username, password) at the END of the list.
bool insertUser(User*& head, const string& username, const string& password, const vector<string>& permissions = {"view"}) {
   User* current = head;

	while (current != nullptr) {
	if (current->username == username){
	    return false;
	}
	current = current->next;
     }
	User* newUser = new User(username, password, permissions);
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
}// Find User
User* findUser(User* head, const string& username) {

    User* current = head;
	while (current != nullptr) {
	    if(current->username == username){
		return current;
	    }
	current = current->next;
	}

    return nullptr;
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
	    cout << current->username << "({";
		for(size_t i = 0; i < current->permissions.size(); i++){
		    cout << current->permissions[i];
		    if(i != current->permissions.size()-1) cout << ", ";
		}
	    cout << "}) -> ";
	    current = current->next;
	}
	cout << "NULL\n";
}
/*
// Authorize Function
bool authorize(User* head, const string& username, const string& action){
	User* current = head;
	if (findUser(head, username) == nullptr){
	   return false;
	}
	else current = findUser(head, username);

	if(current->role == "admin"){
	  return true;
	}
        else if (current->role == "editor") {
            if (action == "view" || action == "edit" || action == "create") {
                   return true;
            }
                return false;
        }
	else if (current->role == "viewer" ){
    	return (action == "view");
	}
	else
    	return false;
}
*/
int main() {
    // Write code here to test your implementation
	User* head = nullptr;

	cout << (insertUser(head, "alice", "1234", {"create", "edit", "delete", "view"}) ? "Inserted\n" : "Duplicate\n");
	cout << (insertUser(head, "bob", "abcd") ? "Inserted\n" : "Duplicate\n");
	cout << (insertUser(head, "charlie", "pass", {"view", "edit"}) ? "Inserted\n" : "Duplicate\n");
	cout << (insertUser(head, "david", "password123") ? "Inserted\n" : "Duplicate\n");
	printUsers(head);

  //  cout << (authorize(head, "alice", "create") ? "Allowed\n" : "Denied\n");
  //  cout << (authorize(head, "david", "edit") ? "Allowed\n" : "Denied\n");
  //  cout << (authorize(head, "charlie", "create") ? "Allowed\n" : "Denied\n");

    return 0;
}
