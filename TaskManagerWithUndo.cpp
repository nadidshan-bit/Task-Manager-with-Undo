// CSE207 Project: Task Manager with Undo
// Data Structures: Doubly Linked List (tasks) + Stack (undo history)
// Both are implemented manually using pointers.

#include <iostream>
#include <string>
using namespace std;

// ======================= DOUBLY LINKED LIST =======================
struct Task {
    string title;
    Task* prev;
    Task* next;
    Task(string t) {
        title = t;
        prev = nullptr;
        next = nullptr;
    }
};

class TaskList {
private:
    Task* head;
    Task* tail;
    int count;

public:
    TaskList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    ~TaskList() {
        Task* temp = head;
        while (temp != nullptr) {
            Task* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    int size() { return count; }

    // Get node at position (1-indexed). O(n)
    // Starts from the closer end (head or tail).
    Task* getNode(int pos) {
        if (pos < 1 || pos > count) return nullptr;
        Task* temp;
        if (pos <= count / 2) {
            temp = head;
            for (int i = 1; i < pos; i++) temp = temp->next;
        } else {
            temp = tail;
            for (int i = count; i > pos; i--) temp = temp->prev;
        }
        return temp;
    }

    // Insert at position (1 .. count+1). Beginning/End: O(1), Middle: O(n)
    bool insertAt(int pos, string title) {
        if (pos < 1 || pos > count + 1) return false;

        Task* newNode = new Task(title);

        if (count == 0) {                 // empty list
            head = tail = newNode;
        } else if (pos == 1) {            // insert at beginning
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        } else if (pos == count + 1) {    // insert at end
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        } else {                          // insert in middle
            Task* cur = getNode(pos);     // node currently at pos
            newNode->prev = cur->prev;
            newNode->next = cur;
            cur->prev->next = newNode;
            cur->prev = newNode;
        }
        count++;
        return true;
    }

    // Remove at position. Beginning/End: O(1), Middle: O(n)
    bool removeAt(int pos, string& removedTitle) {
        Task* cur = getNode(pos);
        if (cur == nullptr) return false;

        removedTitle = cur->title;

        if (cur->prev != nullptr) cur->prev->next = cur->next;
        else head = cur->next;            // removing head

        if (cur->next != nullptr) cur->next->prev = cur->prev;
        else tail = cur->prev;            // removing tail

        delete cur;
        count--;
        return true;
    }

    // Edit title at position. O(n)
    bool editAt(int pos, string newTitle, string& oldTitle) {
        Task* cur = getNode(pos);
        if (cur == nullptr) return false;
        oldTitle = cur->title;
        cur->title = newTitle;
        return true;
    }

    // Display from head to tail. O(n)
    void displayForward() {
        if (count == 0) { cout << "  (no tasks)\n"; return; }
        Task* temp = head;
        int i = 1;
        while (temp != nullptr) {
            cout << "  " << i << ". " << temp->title << "\n";
            temp = temp->next;
            i++;
        }
    }

    // Display from tail to head. O(n)
    void displayBackward() {
        if (count == 0) { cout << "  (no tasks)\n"; return; }
        Task* temp = tail;
        int i = count;
        while (temp != nullptr) {
            cout << "  " << i << ". " << temp->title << "\n";
            temp = temp->prev;
            i--;
        }
    }
};

// ============================= STACK ==============================
// Action types stored for undo
const int ADD = 1;
const int REMOVE = 2;
const int EDIT = 3;
const int MOVE = 4;

struct Action {
    int type;
    int pos1;
    int pos2;
    string text;
};

struct StackNode {
    Action data;
    StackNode* next;
};

class UndoStack {
private:
    StackNode* top;   // linked-list based stack
    int count;

public:
    UndoStack() {
        top = nullptr;
        count = 0;
    }

    ~UndoStack() {
        while (top != nullptr) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    bool isEmpty() { return top == nullptr; }
    int size() { return count; }

    // O(1)
    void push(Action a) {
        StackNode* n = new StackNode;
        n->data = a;
        n->next = top;
        top = n;
        count++;
    }

    // O(1)
    bool pop(Action& a) {
        if (top == nullptr) return false;   // underflow check
        StackNode* temp = top;
        a = temp->data;
        top = top->next;
        delete temp;
        count--;
        return true;
    }
};

// ========================= HELPER FUNCTIONS =======================
// Reads an integer safely (handles invalid input like letters)
int readInt(string message) {
    int x;
    cout << message;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! " << message;
    }
    cin.ignore(1000, '\n');   // remove leftover newline
    return x;
}

string readLine(string message) {
    string s;
    cout << message;
    getline(cin, s);
    return s;
}

void showMenu() {
    cout << "\n===== TASK MANAGER =====\n";
    cout << "1. Add task\n";
    cout << "2. Edit task\n";
    cout << "3. Move (reorder) task\n";
    cout << "4. Remove task\n";
    cout << "5. Undo last change\n";
    cout << "6. Display tasks (forward)\n";
    cout << "7. Display tasks (backward)\n";
    cout << "0. Exit\n";
}

// ============================== MAIN ==============================
int main() {
    TaskList list;
    UndoStack undo;
    int choice;

    do {
        showMenu();
        choice = readInt("Enter choice: ");

        if (choice == 1) {                         // ADD
            string title = readLine("Task title: ");
            if (title == "") {
                cout << "Title cannot be empty!\n";
            } else {
                list.insertAt(list.size() + 1, title);
                undo.push({ADD, list.size(), 0, title});
                cout << "Task added.\n";
            }
        }
        else if (choice == 2) {                    // EDIT
            if (list.size() == 0) { cout << "No tasks to edit!\n"; continue; }
            int pos = readInt("Task number to edit: ");
            string newTitle = readLine("New title: ");
            string oldTitle;
            if (newTitle == "") {
                cout << "Title cannot be empty!\n";
            } else if (list.editAt(pos, newTitle, oldTitle)) {
                undo.push({EDIT, pos, 0, oldTitle});
                cout << "Task edited.\n";
            } else {
                cout << "Invalid task number!\n";
            }
        }
        else if (choice == 3) {                    // MOVE
            if (list.size() < 2) { cout << "Need at least 2 tasks to reorder!\n"; continue; }
            int from = readInt("Move task number: ");
            int to = readInt("To position: ");
            if (from < 1 || from > list.size() || to < 1 || to > list.size()) {
                cout << "Invalid position!\n";
            } else if (from == to) {
                cout << "Task is already there.\n";
            } else {
                string title;
                list.removeAt(from, title);
                list.insertAt(to, title);
                undo.push({MOVE, from, to, ""});
                cout << "Task moved.\n";
            }
        }
        else if (choice == 4) {                    // REMOVE
            if (list.size() == 0) { cout << "No tasks to remove!\n"; continue; }
            int pos = readInt("Task number to remove: ");
            string title;
            if (list.removeAt(pos, title)) {
                undo.push({REMOVE, pos, 0, title});
                cout << "Task removed.\n";
            } else {
                cout << "Invalid task number!\n";
            }
        }
        else if (choice == 5) {                    // UNDO
            Action a;
            if (!undo.pop(a)) {
                cout << "Nothing to undo!\n";
            } else {
                string temp;
                if (a.type == ADD) {
                    list.removeAt(a.pos1, temp);          // undo add = remove it
                    cout << "Undo: removed added task \"" << temp << "\"\n";
                }
                else if (a.type == REMOVE) {
                    list.insertAt(a.pos1, a.text);        // undo remove = put back
                    cout << "Undo: restored task \"" << a.text << "\"\n";
                }
                else if (a.type == EDIT) {
                    list.editAt(a.pos1, a.text, temp);    // undo edit = old title
                    cout << "Undo: title restored to \"" << a.text << "\"\n";
                }
                else if (a.type == MOVE) {
                    list.removeAt(a.pos2, temp);          // undo move = move back
                    list.insertAt(a.pos1, temp);
                    cout << "Undo: task moved back to position " << a.pos1 << "\n";
                }
            }
        }
        else if (choice == 6) {
            cout << "\nTasks (Forward):\n";
            list.displayForward();
        }
        else if (choice == 7) {
            cout << "\nTasks (Backward):\n";
            list.displayBackward();
        }
        else if (choice != 0) {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}
