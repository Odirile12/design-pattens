#include <iostream>
#include <list>
#include <string>
using namespace std;

// ----------------- Mediator Interface -----------------
class Mediator {
public:
    virtual void sendMessage(const string& message, class Colleague* sender) = 0;
    virtual ~Mediator() {}
};

// ----------------- Colleague Base Class -----------------
class Colleague {
protected:
    Mediator* mediator;
public:
    Colleague(Mediator* m) : mediator(m) {}
    virtual void receive(const string& message) = 0;
    void send(const string& message) {
        mediator->sendMessage(message, this);
    }
    virtual ~Colleague() {}
};

// ----------------- Concrete Mediator -----------------
class ChatMediator : public Mediator {
private:
    list<Colleague*> colleagues;
public:
    void addColleague(Colleague* c) {
        colleagues.push_back(c);
    }

    void sendMessage(const string& message, Colleague* sender) {
        for (list<Colleague*>::iterator it = colleagues.begin(); it != colleagues.end(); ++it) {
            if (*it != sender) {
                (*it)->receive(message);
            }
        }
    }
};

// ----------------- Concrete Colleagues -----------------
class User : public Colleague {
private:
    string name;
public:
    User(Mediator* m, const string& n) : Colleague(m), name(n) {}
    
    void receive(const string& message) {
        cout << name << " received: " << message << endl;
    }

    void sendMessage(const string& msg) {
        cout << name << " sends: " << msg << endl;
        send(msg);
    }
};

// ----------------- Client Code -----------------
int main() {
    ChatMediator mediator;

    User* alice = new User(&mediator, "Alice");
    User* bob   = new User(&mediator, "Bob");
    User* carol = new User(&mediator, "Carol");

    mediator.addColleague(alice);
    mediator.addColleague(bob);
    mediator.addColleague(carol);

    alice->sendMessage("Hello everyone!");
    bob->sendMessage("Hi Alice!");
    carol->sendMessage("Hey friends!");

    delete alice;
    delete bob;
    delete carol;
    return 0;
}
