#include <iostream>
#include <vector>
#include <typeinfo>
using namespace std;

class Message {
public:
    virtual void printInfo() const {
        cout << "Tse bazove povidomlennia." << endl;
    }
    virtual ~Message() {}
};

class TextMessage : public Message {
    string text;
public:
    TextMessage(const string& t) : text(t) {}

    void printInfo() const override {
        cout << "TextMessage: " << text << endl;
    }
};

class ImageMessage : public Message {
    string imagePath;
public:
    ImageMessage(const string& p) : imagePath(p) {}

    void printInfo() const override {
        cout << "ImageMessage: shliakh do foto — " << imagePath << endl;
    }
};

int main() {
    vector<Message*> msgs;

    msgs.push_back(new TextMessage("Pryvit!"));
    msgs.push_back(new ImageMessage("img001.png"));
    msgs.push_back(new TextMessage("Yak spravy?"));
    msgs.push_back(new ImageMessage("photo22.jpg"));

    cout << "=== Vyvid informatsii pro povidomlennia ===" << endl;

    for (auto* m : msgs) {
        m->printInfo();
        cout << "Realnyi typ: " << typeid(*m).name() << endl;
        cout << "---------------------------------\n";
    }

    cout << "\n=== Pidrahunok ImageMessage ===" << endl;

    int imgCount = 0;
    for (auto* m : msgs) {
        ImageMessage* im = dynamic_cast<ImageMessage*>(m);
        if (im != nullptr) {
            imgCount++;
        }
    }

    cout << "Kilkist ImageMessage: " << imgCount << endl;

    for (auto* m : msgs) {
        delete m;
    }

    return 0;
}
