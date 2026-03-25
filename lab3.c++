#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Page {
    string url;
    string title;
    int accessTime[3];   
    Page* next;
    Page* prev;

    Page(string u, string t, int h, int m, int s) {
        url = u;
        title = t;
        accessTime[0] = h;
        accessTime[1] = m;
        accessTime[2] = s;
        next = prev = nullptr;
    }
};

void visit(Page*& head, Page*& current, string url, string title, int h, int m, int s) {
    Page* newPage = new Page(url, title, h, m, s);
    if (!head) {
        head = newPage;
    } else {
        current->next = newPage;
        newPage->prev = current;
    }
    current = newPage;
}

void back(Page*& current) {
    if (current && current->prev) {
        current = current->prev;
    } else {
        cout << "No previous page.\n";
    }
}

void forward(Page*& current) {
    if (current && current->next) {
        current = current->next;
    } else {
        cout << "No next page.\n";
    }
}

void deleteEntry(Page*& head, Page*& current) {
    if (!current) return;

    if (current->prev) current->prev->next = current->next;
    if (current->next) current->next->prev = current->prev;

    if (current == head) head = current->next;

    Page* temp = current;
    if (current->next) current = current->next;
    else current = current->prev;

    delete temp;
}
void displayHistory(Page* head, Page* current) {
    Page* temp = head;
    while (temp) {
        cout << (temp == current ? "-> " : "   ");
        cout << temp->title << " (" << temp->url << ") ";
        cout << "[Visited at ";
        for (int i = 0; i < 3; i++) {
            cout << temp->accessTime[i];
            if (i < 2) cout << ":";
        }
        cout << "]\n";
        temp = temp->next;
    }
}

void clearHistory(Page*& head) {
    while (head) {
        Page* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Page* head = nullptr;
    Page* current = nullptr;

    cout << "Browser History Manager\n";
    cout << "Commands: VISIT <url> <title> <hour> <minute> <second>, BACK, FORWARD, DELETE, DISPLAY, EXIT\n";

    string command;
    while (true) {
        cout << "\nEnter command: ";
        getline(cin, command);

        stringstream ss(command);
        string action;
        ss >> action;

        if (action == "VISIT") {
            string url, title;
            int h, m, s;
            ss >> url >> title >> h >> m >> s;
            visit(head, current, url, title, h, m, s);
        } else if (action == "BACK") {
            back(current);
        } else if (action == "FORWARD") {
            forward(current);
        } else if (action == "DELETE") {
            deleteEntry(head, current);
        } else if (action == "DISPLAY") {
            displayHistory(head, current);
        } else if (action == "EXIT") {
            clearHistory(head);
            cout << "Exiting... History cleared.\n";
            break;
        } else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}
