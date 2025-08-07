#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <limits>
#include <iomanip>
#include <string>
#include <algorithm>

using namespace std;

string trim(const string& str) {
    const string whitespace = " \t\n\r\f\v";
    size_t first = str.find_first_not_of(whitespace);
    if (first == string::npos) return ""; // all whitespace
    size_t last = str.find_last_not_of(whitespace);
    return str.substr(first, last - first + 1);
}

struct Node {
    string name;
    string phone_number;
    Node* next;
    Node* prev;
};

struct StackNode {
    string name;
    string phone_number;
    StackNode* next;
};

struct QueueNode {
    string name;
    string phone_number;
    QueueNode* next;
};

struct TreeNode {
    string name;
    string phone_number;
    TreeNode* left, * right;
};

struct SortedListNode {
    string name;
    string phone_number;
    SortedListNode* next;
};

class ContactBook {
    Node* head;
    StackNode* undoTop;
    QueueNode* front, * rear;
    TreeNode* root;
    SortedListNode* sortedHead;
    string x;
    string y;

public:
    ContactBook() {
        head = NULL;
        undoTop = NULL;
        front = rear = NULL;
        root = NULL;
        sortedHead = NULL;
        x = "";
        y = "";
    }

    string toLowerCase(const string& str) {
        string lower = str;
        for (size_t i = 0; i < lower.size(); i++) {
            lower[i] = tolower(lower[i]);
        }
        return lower;
    }

    bool isValidName(const string& name) {
        for (char c : name) {
            if (!isalpha(c) && !isspace(c)) return false;
        }
        return !name.empty();
    }

    bool isValidPhoneNumber(const string& phone) {
        if (phone.empty()) return false;
        for (char c : phone) {
            if (!isdigit(c)) return false;
        }
        return true;
    }

    bool isDuplicate(const string& name, const string& phone) {
        Node* temp = head;
        string lowerName = toLowerCase(name);
        while (temp) {
            if (toLowerCase(temp->name) == lowerName) {
                return true;
            }
            if (temp->phone_number == phone) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void pushUndo(string name, string number) {
        StackNode* temp = new StackNode{ name, number, undoTop };
        undoTop = temp;
    }

    void enqueueRecent(string name, string number) {
        QueueNode* temp = new QueueNode{ name, number, NULL };
        if (rear == NULL) front = rear = temp;
        else {
            rear->next = temp;
            rear = temp;
        }
    }

    TreeNode* insertTree(TreeNode* node, string name, string number) {
        if (node == NULL) return new TreeNode{ name, number, NULL, NULL };
        if (toLowerCase(name) < toLowerCase(node->name))
            node->left = insertTree(node->left, name, number);
        else
            node->right = insertTree(node->right, name, number);
        return node;
    }

    void insertBST(string name, string number) {
        root = insertTree(root, name, number);
    }

    void insertSorted(string name, string number) {
        SortedListNode* temp = new SortedListNode{ name, number, NULL };
        if (sortedHead == NULL || toLowerCase(name) < toLowerCase(sortedHead->name)) {
            temp->next = sortedHead;
            sortedHead = temp;
        }
        else {
            SortedListNode* current = sortedHead;
            while (current->next != NULL && toLowerCase(current->next->name) < toLowerCase(name))
                current = current->next;
            temp->next = current->next;
            current->next = temp;
        }
    }

    void displayUndo() {
        StackNode* temp = undoTop;
        cout << "\n=========== Undo History==========\n";
        cout << "|           NAME           |  PHONE   |\n";
        cout << "---------------------------------------\n";
        if (!temp) cout << "|        No undo history.       |\n";
        while (temp) {
            cout << "| " << setw(25) << left << temp->name
                << "| " << setw(9) << temp->phone_number << " |\n";
            temp = temp->next;
        }
        cout << "==========================================\n";
    }

    void displayQueue() {
        QueueNode* temp = front;
        cout << "\n======== Recently Added Contacts========\n";
        cout << "|           NAME           |  PHONE   |\n";
        cout << "---------------------------------------\n";
        if (!temp) cout << "|      No recent contacts.      |\n";
        while (temp) {
            cout << "| " << setw(25) << left << temp->name
                << "| " << setw(9) << temp->phone_number << " |\n";
            temp = temp->next;
        }
        cout << "============================================\n";
    }

    void inorderTree(TreeNode* node) {
        if (node == NULL) return;
        inorderTree(node->left);
        cout << "| " << setw(25) << left << node->name
            << "| " << setw(9) << node->phone_number << " |\n";
        inorderTree(node->right);
    }

    void displaySortedContacts() {
        cout << "\n=======Contacts in Alphabetical Order =======\n";
        cout << "|           NAME           |  PHONE   |\n";
        cout << "---------------------------------------\n";
        if (root == NULL) cout << "|     No contacts available.     |\n";
        else inorderTree(root);
        cout << "==================================================\n";
    }

    void displayFirstContact() {
        cout << "\n====== Lexicographically Smallest ======\n";
        cout << "|           NAME           |  PHONE   |\n";
        cout << "---------------------------------------\n";
        if (sortedHead) {
            cout << "| " << setw(25) << left << sortedHead->name
                << "| " << setw(9) << sortedHead->phone_number << " |\n";
        }
        else {
            cout << "|        No contacts.         |\n";
        }
        cout << "==========================================\n";
    }

    void clearBST(TreeNode* node) {
        if (node == NULL) return;
        clearBST(node->left);
        clearBST(node->right);
        delete node;
    }

    void CreateNode() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        do {
            cout << "  Name of Contact: ";
            getline(cin, x);
            if (!isValidName(x))
                cout << "  Invalid name! Please enter only letters and spaces.\n";
        } while (!isValidName(x));

        do {
            cout << "  Phone Number: ";
            getline(cin, y);
            if (!isValidPhoneNumber(y)) {
                cout << "  Invalid phone number! Please enter digits only.\n";
            }
            else {
                break;
            }
        } while (true);

        if (isDuplicate(x, y)) {
            cout << "  Contact NOT added due to duplication.\n";
            return;
        }

        Node* newer = new Node{ x, y, NULL, NULL };
        if (head == NULL) head = newer;
        else {
            Node* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newer;
            newer->prev = temp;
        }

        pushUndo(x, y);
        enqueueRecent(x, y);
        insertBST(x, y);
        insertSorted(x, y);

        cout << "  Contact Added\n";
    }

    void Display() {
        Node* temp = head;
        if (temp == NULL) {
            cout << "\n No Contacts Available. Please Add Some Contacts First.\n";
            return;
        }

        cout << "\n All Contacts\n";
        cout << "=======================================\n";
        cout << "|           NAME           |  PHONE   |\n";
        cout << "---------------------------------------\n";
        while (temp) {
            cout << "| " << setw(25) << left << temp->name
                << "| " << setw(9) << temp->phone_number << " |\n";
            temp = temp->next;
        }
        cout << "=======================================\n";
    }

    void Search() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string searchName;
        do {
            cout << "  Enter name or part of name to search: ";
            getline(cin, searchName);
            if (!isValidName(searchName))
                cout << "  Invalid input! Please enter only letters and spaces.\n";
        } while (!isValidName(searchName));

        searchName = toLowerCase(searchName);
        Node* temp = head;
        bool found = false;
        while (temp) {
            if (toLowerCase(temp->name).find(searchName) != string::npos) {
                cout << "  Found: " << temp->name << " - " << temp->phone_number << endl;
                found = true;
            }
            temp = temp->next;
        }

        if (!found) {
            cout << "  No matching contact found.\n";
        }
    }

    void deleteFromStack(const string& name) {
        StackNode* current = undoTop;
        StackNode* prev = NULL;
        string lname = toLowerCase(name);
        while (current) {
            if (toLowerCase(current->name) == lname) {
                StackNode* toDelete = current;
                if (prev == NULL) undoTop = current->next;
                else prev->next = current->next;
                current = current->next;
                delete toDelete;
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    }

    void deleteFromQueue(const string& name) {
        QueueNode* current = front;
        QueueNode* prev = NULL;
        string lname = toLowerCase(name);
        while (current) {
            if (toLowerCase(current->name) == lname) {
                QueueNode* toDelete = current;
                if (prev == NULL) {
                    front = current->next;
                    if (front == NULL) rear = NULL;
                }
                else {
                    prev->next = current->next;
                    if (prev->next == NULL) rear = prev;
                }
                current = current->next;
                delete toDelete;
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    }

    TreeNode* deleteFromBST(TreeNode* node, const string& name) {
        if (!node) return NULL;
        string lname = toLowerCase(name);
        string nodeName = toLowerCase(node->name);

        if (lname < nodeName) {
            node->left = deleteFromBST(node->left, name);
        }
        else if (lname > nodeName) {
            node->right = deleteFromBST(node->right, name);
        }
        else {
            if (!node->left) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            else {
                TreeNode* temp = node->right;
                while (temp->left) temp = temp->left;
                node->name = temp->name;
                node->phone_number = temp->phone_number;
                node->right = deleteFromBST(node->right, temp->name);
            }
        }
        return node;
    }

    void deleteFromSortedList(const string& name) {
        string lname = toLowerCase(name);
        SortedListNode* current = sortedHead;
        SortedListNode* prev = NULL;

        while (current) {
            if (toLowerCase(current->name) == lname) {
                SortedListNode* toDelete = current;
                if (prev == NULL) {
                    sortedHead = current->next;
                }
                else {
                    prev->next = current->next;
                }
                current = current->next;
                delete toDelete;
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    }

    void Delete() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        while (true) {
            Display();
            string delName;
            do {
                cout << "  Enter name to delete (or type 'exit' to cancel): ";
                getline(cin, delName);
                if (toLowerCase(delName) == "exit") return;
                if (!isValidName(delName))
                    cout << "  Invalid name! Please enter only letters and spaces.\n";
            } while (!isValidName(delName));

            string target = toLowerCase(delName);
            bool deletedAny = false;

            Node* temp = head;
            while (temp) {
                if (toLowerCase(temp->name) == target) {
                    cout << "  Are you sure you want to delete the contact \"" << temp->name << "\"? (y/n): ";
                    char confirm;
                    cin >> confirm;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (tolower(confirm) == 'y') {
                        Node* toDelete = temp;
                        temp = temp->next;

                        if (toDelete->prev) toDelete->prev->next = toDelete->next;
                        else head = toDelete->next;
                        if (toDelete->next) toDelete->next->prev = toDelete->prev;

                        deleteFromStack(toDelete->name);
                        deleteFromQueue(toDelete->name);
                        root = deleteFromBST(root, toDelete->name);
                        deleteFromSortedList(toDelete->name);

                        delete toDelete;
                        cout << "  Contact Deleted.\n";
                        deletedAny = true;
                        continue;
                    }
                    else {
                        cout << "  Delete cancelled.\n";
                        return;
                    }
                }
                temp = temp->next;
            }

            if (!deletedAny) {
                cout << "  Contact not found. Please try again.\n";
            }
            else {
                return;
            }
        }
    }

    bool isDuplicateExcept(const string& name, const string& phone, const string& excludeName) {
        Node* temp = head;
        string lowerName = toLowerCase(name);
        string lowerExclude = toLowerCase(excludeName);

        while (temp) {
            string currentLower = toLowerCase(temp->name);
            if (currentLower == lowerExclude) {
                temp = temp->next;
                continue;
            }

            if (!name.empty() && currentLower == lowerName) {
                return true;
            }
            if (!phone.empty() && temp->phone_number == phone) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void Edit() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        while (true) {
            string editName;
            do {
                cout << "  Enter name to edit (or type 'exit' to cancel): ";
                getline(cin, editName);
                if (toLowerCase(editName) == "exit") return;
                if (!isValidName(editName))
                    cout << "  Invalid name! Please enter only letters and spaces.\n";
            } while (!isValidName(editName));

            Node* temp = head;
            string lowerEdit = toLowerCase(editName);
            bool found = false;

            while (temp) {
                if (toLowerCase(temp->name) == lowerEdit) {
                    found = true;
                    string oldName = temp->name;
                    string oldPhone = temp->phone_number;
                    string newName = oldName;
                    string newPhone = oldPhone;

                    int choice;
                    cout << "\n  What would you like to edit?\n";
                    cout << "   1. Name only\n";
                    cout << "   2. Phone number only\n";
                    cout << "   3. Both name and phone number\n";
                    cout << "   4. Add another number to this contact\n";
                    cout << "  Enter choice (1-4): ";
                    cin >> choice;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    bool nameChanged = false;
                    bool phoneChanged = false;

                    if (choice == 1 || choice == 3) {
                        do {
                            cout << "  Enter new name: ";
                            getline(cin, newName);
                            if (!isValidName(newName)) {
                                cout << "  Invalid name! Please enter only letters and spaces.\n";
                                continue;
                            }
                            if (toLowerCase(newName) != lowerEdit && isDuplicateExcept(newName, "", oldName)) {
                                cout << "  Contact with this name already exists!\n";
                                continue;
                            }
                            nameChanged = true;
                            break;
                        } while (true);
                    }

                    if (choice == 2 || choice == 3) {
                        do {
                            cout << "  Enter new phone number: ";
                            getline(cin, newPhone);
                            if (!isValidPhoneNumber(newPhone)) {
                                cout << "  Invalid phone number! Please enter digits only.\n";
                                continue;
                            }
                            if (newPhone != oldPhone && isDuplicateExcept("", newPhone, oldName)) {
                                cout << "  Phone number already exists for another contact!\n";
                                continue;
                            }
                            phoneChanged = true;
                            break;
                        } while (true);
                    }

                    if (choice == 4) {
                        string additionalPhone;
                        do {
                            cout << "  Enter new phone number to add: ";
                            getline(cin, additionalPhone);
                            if (!isValidPhoneNumber(additionalPhone)) {
                                cout << "  Invalid phone number! Please enter digits only.\n";
                                continue;
                            }
                            if (newPhone.find(additionalPhone) != string::npos) {
                                cout << "  This number already exists for this contact.\n";
                                cout << "  Try again? (y/n): ";
                                char yn;
                                cin >> yn;
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                if (yn == 'y' || yn == 'Y') continue;
                                else break;
                            }
                            newPhone += "," + additionalPhone;
                            phoneChanged = true;
                            cout << "  Phone number added.\n";
                            break;
                        } while (true);
                    }

                    if (nameChanged || phoneChanged) {
                        deleteFromStack(oldName);
                        deleteFromQueue(oldName);
                        root = deleteFromBST(root, oldName);
                        deleteFromSortedList(oldName);

                        temp->name = newName;
                        temp->phone_number = newPhone;

                        pushUndo(newName, newPhone);
                        enqueueRecent(newName, newPhone);
                        insertBST(newName, newPhone);
                        insertSorted(newName, newPhone);

                        cout << "  Contact updated successfully.\n";
                    }
                    else {
                        cout << "  No changes were made.\n";
                    }
                    return;
                }
                temp = temp->next;
            }

            if (!found) {
                cout << "  Contact not found. Please try again.\n";
            }
        }
    }

    void SaveToFile() {
        ofstream fout("contacts.txt");
        if (!fout) {
            cout << "  Error opening file for writing.\n";
            return;
        }
        Node* temp = head;
        while (temp) {
            fout << temp->name << "," << temp->phone_number << "\n";
            temp = temp->next;
        }
        fout.close();
        cout << "  Contacts saved to contacts.txt\n";
    }

    void LoadFromFile() {
        ifstream fin("contacts.txt");
        if (!fin) {
            cout << "  No saved file found.\n";
            return;
        }

        clearAll();

        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            string name, phone;
            if (getline(ss, name, ',') && getline(ss, phone)) {
                if (!isValidName(name) || !isValidPhoneNumber(phone)) continue;
                Node* newer = new Node{ name, phone, NULL, NULL };
                if (head == NULL) head = newer;
                else {
                    Node* temp = head;
                    while (temp->next) temp = temp->next;
                    temp->next = newer;
                    newer->prev = temp;
                }
                pushUndo(name, phone);
                enqueueRecent(name, phone);
                insertBST(name, phone);
                insertSorted(name, phone);
            }
        }
        fin.close();
        cout << "  Contacts loaded from contacts.txt\n";
    }

    void clearAll() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        while (undoTop) {
            StackNode* temp = undoTop;
            undoTop = undoTop->next;
            delete temp;
        }
        while (front) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = NULL;

        clearBST(root);
        root = NULL;

        while (sortedHead) {
            SortedListNode* temp = sortedHead;
            sortedHead = sortedHead->next;
            delete temp;
        }
    }

    void DeleteAllContacts() {
        cout << "  Are you sure you want to delete ALL contacts? This action cannot be undone. (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (tolower(confirm) == 'y') {
            clearAll();
            SaveToFile();
            cout << "  All contacts deleted successfully.\n";
        }
        else {
            cout << "  Deletion cancelled.\n";
        }
    }

    void menu() {
        int option = 0;
        do {
            cout << "\n======== CONTACT BOOK ========\n";
            cout << "1. Add Contact\n";
            cout << "2. Display All Contacts\n";
            cout << "3. Search Contact\n";
            cout << "4. Edit Contact\n";
            cout << "5. Delete Contact\n";
            cout << "6. Save Contacts to File\n";
            cout << "7. Load Contacts from File\n";
            cout << "8. Display Undo History\n";
            cout << "9. Display Recently Added Contacts\n";
            cout << "10. Display Sorted Contacts (BST)\n";
            cout << "11. Display First Contact (Sorted List)\n";
            cout << "12. Delete All Contacts\n";
            cout << "13. Exit\n";
            cout << "Choose an option (1-13): ";

            if (!(cin >> option)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter a NUMBER between 1-13.\n";
                continue;
            }

            switch (option) {
            case 1: CreateNode(); break;
            case 2: Display(); break;
            case 3: Search(); break;
            case 4: Edit(); break;
            case 5: Delete(); break;
            case 6: SaveToFile(); break;
            case 7: LoadFromFile(); break;
            case 8: displayUndo(); break;
            case 9: displayQueue(); break;
            case 10: displaySortedContacts(); break;
            case 11: displayFirstContact(); break;
            case 12: DeleteAllContacts(); break;
            case 13:
                cout << "Exiting...\n";
                clearAll();
                break;
            default:
                cout << "Invalid option! Please enter a number between 1-13.\n";
            }
        } while (option != 13);
    }
};

int main() {
    ContactBook cb;
    cout << "\n===========================================\n";
    cout << "WELCOME TO SMART CONTACT BOOK SYSTEM \n";
    cout << "===========================================\n";
    cb.LoadFromFile();
    cout << "\n  Existing Contacts:\n";
    cb.Display();
    cb.menu();
    return 0;
}
