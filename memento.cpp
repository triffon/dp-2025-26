#include <string>
#include <vector>

class Content {
std::string text;
unsigned position;
unsigned color;
public:
    Content() : color(2), text(""), position(0) {}

    void setColor(unsigned newColor) {
        color = newColor;
    }

    bool moveForward() {
        if (position == text.length())
            return false;
        ++position;
        return true;
    }

    void appendText(std::string moreText) {
        text += moreText;
    }

    void replaceText(std::string newText) {
        text = newText;
        if (position > newText.length())
            position = newText.length();
    }

    class Memento {
        std::string savedText;
        unsigned savedPosition;
    public:
        Memento(Content const& content) : savedText(content.text),
                                          savedPosition(content.position) {}
        void restore(Content& content) {
            content.text = savedText;
            content.position = savedPosition;
        }
    };
};

class Editor {
    Content content;
    std::vector<Content::Memento> history;

public:
    void append(std::string word) {
        history.push_back(Content::Memento(content));
        content.appendText(word);
    }

    void replace(std::string word) {
        history.push_back(Content::Memento(content));
        content.replaceText(word);
    }

    void undo() {
        history.back().restore(content);
        // ако не искаме redo
        history.pop_back();
    }
};