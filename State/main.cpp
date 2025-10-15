#include <iostream>
#include <string>
using namespace std;

class State {
public:
    virtual ~State() {}
    virtual State* onHome() = 0;
    virtual State* onOffOn() = 0;
    virtual const char* name() const = 0;
};

class OffState : public State {
public:
    State* onHome() { return this; } // no change
    State* onOffOn();
    const char* name() const { return "Off"; }
};

class ReadyState : public State {
public:
    State* onHome();
    State* onOffOn();
    const char* name() const { return "Ready"; }
};

class LockedState : public State {
public:
    State* onHome();
    State* onOffOn();
    const char* name() const { return "Locked"; }
};

// transitions
State* OffState::onOffOn() { 
    std::cout<<"OffState was pressed"<<std::endl;
    return new LockedState(); }
    
State* ReadyState::onHome() { 
    std::cout<<"ReadyState was pressed"<<std::endl;
    return new LockedState(); }

State* ReadyState::onOffOn() {
    std::cout<<"ReadyState was pressed"<<std::endl; 
    
    return new OffState(); }

State* LockedState::onHome() { 
    std::cout<<"LockedState was pressed"<<std::endl;
    return new ReadyState(); }

State* LockedState::onOffOn() { 
    std::cout<<"LockedState was pressed"<<std::endl;
    
    return new OffState(); }

// Context
class Phone {
private:
    State* state;
public:
    Phone(): state(new OffState()) {}
    ~Phone() { delete state; }

    void pressHome() {
        State* next = state->onHome();
        if (next != state) { delete state; state = next; }
        cout << "State: " << state->name() << endl;
    }

    void pressOffOn() {
        State* next = state->onOffOn();
        if (next != state) { delete state; state = next; }
        cout << "State: " << state->name() << endl;
    }
};

int main() {
    Phone phone;
    phone.pressHome();   // no action, stays Off
    phone.pressOffOn();  // Off -> Locked
    phone.pressHome();   // Locked -> Ready
    phone.pressHome();   // Ready -> Locked
    phone.pressOffOn();  // Locked -> Off
    phone.pressOffOn(); 
    phone.pressOffOn(); 
for(int i=0; i<5; i++) {
    phone.pressHome();   
    phone.pressOffOn();  
}
    return 0;
}
