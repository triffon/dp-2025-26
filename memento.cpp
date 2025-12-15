#include <string>
#include <vector>

class Application;

class Colleague {
protected:
    Application* application;
    Colleague(Application* app = nullptr) : application(app) {}
};

class Application {
public:
    virtual void notify(Colleague* colleague, std::string const& message, std::string const& context) = 0;
    virtual ~Application() {}
};


class Content : public Colleague {
std::string text;
unsigned position;
unsigned color;
public:
    Content(Application* app) : Colleague(app), color(2), text(""), position(0) {}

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
        void restore(Content& content) const {
            content.text = savedText;
            content.position = savedPosition;
        }
    };
};

class History : public Colleague {
    std::vector<Content::Memento> history;
public:
    History(Application* app) : Colleague(app) {}
    void addMemento(Content::Memento&& memento) {
        history.push_back(memento);
    }

    Content::Memento const* latestMemento() const {
        if (history.empty())
            return nullptr;
        return &history.back();
    }

    void forgetMemento() {
        history.pop_back();
        application->notify(this, "undo", "");
    }
};

class Editor : public Colleague {
public:

    Editor(Application* app) : Colleague(app) {}

    void append(std::string word) {
        application->notify(this, "add", word);
    }

    void replace(std::string word) {
        application->notify(this, "replace", word);
    }

    void undo() {
        application->notify(this, "undo", "");
    }
};

class EditorApplication : public Application {
    Editor editor;
    History history;
    Content content;

public:
    EditorApplication() : editor(this), history(this), content(this) {}

    void notify(Colleague* colleague, std::string const& message, std::string const& context) {
        if (static_cast<Editor*>(colleague) == &editor) {
            history.addMemento(Content::Memento(content));
            if (message == "add") {
                content.appendText(context);
            } else if (message == "replace") {}
                  content.replaceText(context);
            } else if (message == "undo") {
                history.latestMemento()->restore(content);
                // ако не искаме redo
                history.forgetMemento();
            }
        }
    }
};