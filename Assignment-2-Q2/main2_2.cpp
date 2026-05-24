#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Line {
    string text;
    Line* prev;
    Line* next;
    Line(string t = "") : text(t), prev(nullptr), next(nullptr) {}
};

class TextEditor {
    Line* head;
    Line* curLine;
    int    curPos;
    int    curLineNum;
    string filename;
    bool   modified;

    string font;
    int    fontSize;
    string textColor;

    vector<string> recentFiles;

    int totalLines() {
        int n = 0; Line* l = head; while (l) { ++n; l = l->next; } return n;
    }

    Line* getLine(int n) {
        Line* l = head; int i = 1;
        while (l && i < n) { l = l->next; ++i; }
        return l;
    }

    void printMenu() {
        cout << "\n+--------------------------------------+\n";
        cout << "|         SIMPLE TEXT EDITOR           |\n";
        cout << "+--------------------------------------+\n";
        cout << "| FILE: new | open | save | saveas |   |\n";
        cout << "|       close | recent | exit          |\n";
        cout << "| EDIT: type | delete | insert |       |\n";
        cout << "|       find | replace | selectall     |\n";
        cout << "| VIEW: show | goto                    |\n";
        cout << "| FMT:  font | size | color | wrap     |\n";
        cout << "| NAV:  home | end | pgup | pgdn       |\n";
        cout << "| HELP: menu                           |\n";
        cout << "+--------------------------------------+\n";
    }

public:
    TextEditor() : head(nullptr), curLine(nullptr), curPos(0),
        curLineNum(1), filename("untitled.txt"), modified(false),
        font("Arial"), fontSize(12), textColor("Black") {

        head = new Line("");
        curLine = head;
    }

    ~TextEditor() {
        Line* l = head;
        while (l) { Line* nx = l->next; delete l; l = nx; }
    }

    void newFile() {
        if (modified) cout << "[Warning] Unsaved changes discarded.\n";

        Line* l = head;
        while (l) { Line* nx = l->next; delete l; l = nx; }

        head = new Line("");
        curLine = head;
        curPos = 0;
        curLineNum = 1;

        filename = "untitled.txt";
        modified = false;

        cout << "New file created.\n";
    }

    void openFile(string fname) {

        newFile();

        filename = fname;

        curLine->text = "(Content of " + fname + " loaded here)";
        curPos = curLine->text.size();

        modified = false;

        if (find(recentFiles.begin(), recentFiles.end(), fname) == recentFiles.end())
            recentFiles.push_back(fname);

        cout << "Opened: " << fname << "\n";
    }

    void saveFile() {
        cout << "Saved: " << filename << "\n";
        modified = false;
    }

    void saveAs(string fname) {
        filename = fname;

        if (find(recentFiles.begin(), recentFiles.end(), fname) == recentFiles.end())
            recentFiles.push_back(fname);

        saveFile();
    }

    void closeFile() {
        if (modified) cout << "[Warning] Unsaved changes.\n";

        newFile();

        cout << "File closed.\n";
    }

    void showRecent() {

        if (recentFiles.empty()) {
            cout << "No recent files.\n";
            return;
        }

        cout << "Recent files:\n";

        for (int i = 0; i < (int)recentFiles.size(); i++)
            cout << "  " << i + 1 << ". " << recentFiles[i] << "\n";
    }

    void typeText(const string& input) {

        for (char c : input) {

            if (c == '\n') {

                string rest = curLine->text.substr(curPos);

                curLine->text = curLine->text.substr(0, curPos);

                Line* nl = new Line(rest);

                nl->next = curLine->next;
                nl->prev = curLine;

                if (curLine->next)
                    curLine->next->prev = nl;

                curLine->next = nl;

                curLine = nl;
                curPos = 0;
                curLineNum++;
            }

            else {
                curLine->text.insert(curPos, 1, c);
                curPos++;
            }
        }

        modified = true;
    }

    void backspace() {

        if (curPos > 0) {

            curLine->text.erase(curPos - 1, 1);
            curPos--;
        }

        else if (curLine->prev) {

            Line* prev = curLine->prev;

            curPos = prev->text.size();

            prev->text += curLine->text;

            prev->next = curLine->next;

            if (curLine->next)
                curLine->next->prev = prev;

            delete curLine;

            curLine = prev;
            curLineNum--;
        }

        modified = true;
    }

    void deleteChar() {

        if (curPos < (int)curLine->text.size()) {

            curLine->text.erase(curPos, 1);
        }

        else if (curLine->next) {

            curLine->text += curLine->next->text;

            Line* nxt = curLine->next;

            curLine->next = nxt->next;

            if (nxt->next)
                nxt->next->prev = curLine;

            delete nxt;
        }

        modified = true;
    }

    void findAndReplace(const string& find, const string& replace) {

        int count = 0;

        Line* l = head;

        while (l) {

            size_t pos = 0;

            while ((pos = l->text.find(find, pos)) != string::npos) {

                l->text.replace(pos, find.size(), replace);

                pos += replace.size();

                count++;
            }

            l = l->next;
        }

        if (count) {
            modified = true;
            cout << "Replaced " << count << " occurrence(s).\n";
        }

        else
            cout << "\"" << find << "\" not found.\n";
    }

    void selectAll() {

        cout << "=== All Text ===\n";

        Line* l = head;
        int i = 1;

        while (l) {
            cout << i++ << ": " << l->text << "\n";
            l = l->next;
        }

        cout << "================\n";
    }

    void goHome() {
        curPos = 0;
        cout << "Cursor at start of line.\n";
    }

    void goEnd() {
        curPos = curLine->text.size();
        cout << "Cursor at end of line.\n";
    }

    void pageUp() {

        for (int i = 0; i < 10 && curLine->prev; i++) {
            curLine = curLine->prev;
            curLineNum--;
        }

        curPos = min(curPos, (int)curLine->text.size());

        cout << "Page up -> line " << curLineNum << "\n";
    }

    void pageDown() {

        for (int i = 0; i < 10 && curLine->next; i++) {
            curLine = curLine->next;
            curLineNum++;
        }

        curPos = min(curPos, (int)curLine->text.size());

        cout << "Page down -> line " << curLineNum << "\n";
    }

    void gotoLine(int n) {

        if (n < 1) {
            cout << "Invalid line number: " << n << "\n";
            return;
        }

        Line* l = getLine(n);

        if (!l) {
            cout << "Line " << n << " does not exist.\n";
            return;
        }

        curLine = l;
        curLineNum = n;

        curPos = min(curPos, (int)curLine->text.size());

        cout << "Moved to line " << n << "\n";
    }

    const vector<string> FONTS = { "Arial", "Times", "Courier", "Verdana", "Georgia" };

    const vector<int> SIZES = { 8, 10, 12, 14, 16, 18, 24, 36 };

    const vector<string> COLORS = { "Black", "Red", "Blue", "Green", "White", "Yellow", "Gray" };

    void showFonts() {
        cout << "Available fonts:  Arial  Times  Courier  Verdana  Georgia\n";
    }

    void showSizes() {
        cout << "Available sizes:  8  10  12  14  16  18  24  36\n";
    }

    void showColors() {
        cout << "Available colors: Black  Red  Blue  Green  White  Yellow  Gray\n";
    }

    void setFont(const string& f) {

        for (const string& x : FONTS)

            if (x == f) {
                font = f;
                cout << "Font set to: " << font << "\n";
                return;
            }

        cout << "Font \"" << f << "\" not in list. ";
        showFonts();
    }

    void setSize(int s) {

        for (int x : SIZES)

            if (x == s) {
                fontSize = s;
                cout << "Size set to: " << fontSize << "pt\n";
                return;
            }

        cout << "Size " << s << " not in list. ";
        showSizes();
    }

    void setColor(const string& c) {

        for (const string& x : COLORS)

            if (x == c) {
                textColor = c;
                cout << "Color set to: " << textColor << "\n";
                return;
            }

        cout << "Color \"" << c << "\" not in list. ";
        showColors();
    }

    void wordWrap(int width = 80) {

        Line* l = head;

        while (l) {

            if ((int)l->text.size() > width) {

                int cut = width;

                while (cut > 0 && l->text[cut] != ' ')
                    cut--;

                if (cut == 0)
                    cut = width;

                string rest = l->text.substr(cut + 1);

                l->text = l->text.substr(0, cut);

                Line* nl = new Line(rest);

                nl->next = l->next;
                nl->prev = l;

                if (l->next)
                    l->next->prev = nl;

                l->next = nl;
            }

            l = l->next;
        }

        cout << "Word wrap applied (width=" << width << ").\n";
    }

    void show() {

        cout << "\n[File: " << filename << (modified ? "*" : "") << "]"
            << "  Font: " << font << " " << fontSize << "pt  Color: " << textColor << "\n";

        Line* l = head;
        int i = 1;

        while (l) {
            cout << (curLine == l ? ">" : " ") << i++ << " | " << l->text << "\n";
            l = l->next;
        }

        cout << "Cursor: Line " << curLineNum << ", Col " << curPos + 1 << "\n";
    }

    void run() {

        printMenu();

        string cmd;

        while (true) {

            cout << "\n> ";

            cin >> cmd;

            if (cmd == "new")
                newFile();

            else if (cmd == "open") {
                string f;
                cin >> f;
                openFile(f);
            }

            else if (cmd == "save")
                saveFile();

            else if (cmd == "saveas") {
                string f;
                cin >> f;
                saveAs(f);
            }

            else if (cmd == "close")
                closeFile();

            else if (cmd == "recent")
                showRecent();

            else if (cmd == "exit") {
                if (modified)
                    cout << "[Warning] Unsaved changes.\n";
                break;
            }

            else if (cmd == "type") {

                cin.ignore();

                string t;

                getline(cin, t);

                string parsed;

                for (int i = 0; i < (int)t.size(); i++) {

                    if (t[i] == '\\' &&
                        i + 1 < (int)t.size() &&
                        t[i + 1] == 'n') {

                        parsed += '\n';
                        i++;
                    }

                    else
                        parsed += t[i];
                }

                typeText(parsed);
            }

            else if (cmd == "delete")
                deleteChar();

            else if (cmd == "backspace")
                backspace();

            else if (cmd == "find") {
                string f, r;
                cin >> f >> r;
                findAndReplace(f, r);
            }

            else if (cmd == "replace") {
                string f, r;
                cin >> f >> r;
                findAndReplace(f, r);
            }

            else if (cmd == "selectall")
                selectAll();

            else if (cmd == "home")
                goHome();

            else if (cmd == "end")
                goEnd();

            else if (cmd == "pgup")
                pageUp();

            else if (cmd == "pgdn")
                pageDown();

            else if (cmd == "goto") {
                int n;
                cin >> n;
                gotoLine(n);
            }

            else if (cmd == "font") {
                showFonts();
                string f;
                cin >> f;
                setFont(f);
            }

            else if (cmd == "size") {

                showSizes();

                int s;

                if (cin >> s) {
                    setSize(s);
                }

                else {
                    cout << "Invalid size. Enter a number.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
            }

            else if (cmd == "color") {
                showColors();
                string c;
                cin >> c;
                setColor(c);
            }

            else if (cmd == "wrap") {
                wordWrap();
            }

            else if (cmd == "show")
                show();

            else if (cmd == "menu")
                printMenu();

            else
                cout << "Unknown command. Type 'menu' for help.\n";
        }

        cout << "Editor closed.\n";
    }
};

int main() {
    TextEditor editor;
    editor.run();
    return 0;
}