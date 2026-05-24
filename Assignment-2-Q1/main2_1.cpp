#include <iostream>
#include <string>
using namespace std;

struct Window {
    string title;
    string color;
    int width, height;
    Window* prev;
    Window* next;

    Window(string t, string c, int w = 800, int h = 600)
        : title(t), color(c), width(w), height(h), prev(nullptr), next(nullptr) {
    }
};

class WindowManager {
    Window* head;

public:
    WindowManager() : head(nullptr) {}

    ~WindowManager() {
        while (head) deleteWindow(head->title);
    }
    void createWindow(string title, string color) {
        Window* w = new Window(title, color);
        if (!head) {
            head = w;
        }
        else {
            w->next = head;
            head->prev = w;
            head = w;
        }
        cout << "Created window: \"" << title << "\" [" << color << "] "
            << w->width << "x" << w->height << "\n";
    }

    void activateWindow(string title) {
        Window* cur = head;
        while (cur && cur->title != title)
            cur = cur->next;

        if (!cur) { cout << "Window \"" << title << "\" not found.\n"; return; }
        if (cur == head) { cout << "\"" << title << "\" is already active.\n"; return; }

        if (cur->prev) cur->prev->next = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        cur->prev = nullptr;
        cur->next = nullptr;


        cur->next = head;
        head->prev = cur;
        head = cur;

        cout << "Activated window: \"" << title << "\"\n";
    }

    void resizeWindow(string title, int w, int h) {
        Window* cur = head;
        while (cur && cur->title != title)
            cur = cur->next;

        if (!cur) { cout << "Window \"" << title << "\" not found.\n"; return; }
        cur->width = w;
        cur->height = h;
        cout << "Resized \"" << title << "\" to " << w << "x" << h << "\n";
    }

    void deleteWindow(string title) {
        Window* cur = head;
        while (cur && cur->title != title)
            cur = cur->next;

        if (!cur) { cout << "Window \"" << title << "\" not found.\n"; return; }

        if (cur->prev) cur->prev->next = cur->next;
        else head = cur->next;

        if (cur->next) cur->next->prev = cur->prev;

        cout << "Deleted window: \"" << title << "\"\n";
        delete cur;
    }

    void display() {
        if (!head) { cout << "[No windows open]\n"; return; }
        cout << "\n--- Window Stack (front = active) ---\n";
        Window* cur = head;
        int i = 1;
        while (cur) {
            cout << i++ << ". \"" << cur->title << "\" | Color: " << cur->color
                << " | Size: " << cur->width << "x" << cur->height;
            if (cur == head) cout << "  <-- ACTIVE";
            cout << "\n";
            cur = cur->next;
        }
        cout << "--------------------------------------\n";
    }
};

int main() {
    WindowManager wm;

    wm.createWindow("File Explorer", "Blue");
    wm.createWindow("Browser", "Green");
    wm.createWindow("Text Editor", "White");
    wm.createWindow("Terminal", "Black");

    wm.display();

    wm.activateWindow("Browser");
    wm.display();

    wm.resizeWindow("Browser", 1280, 720);
    wm.display();

    wm.deleteWindow("Terminal");
    wm.display();

    return 0;
}