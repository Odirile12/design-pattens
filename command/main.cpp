#include <iostream>
using namespace std;

class Bulb{
    // Receiver
    public:
        void turnOn(){
            cout << "Bulb is ON" << endl;
        }
        void turnOff(){
            cout << "Bulb is OFF" << endl;
        }
};

class Command{
    // Command
    public:
        Command()=default;
        virtual void execute() = 0;
        virtual void undo()=0;
        virtual void redo()=0;

};

class TurnOn: public Command{
    private:
        Bulb* bulb;
    public:
        TurnOn(Bulb* b): bulb(b) {}
        void execute() override {
            this->bulb->turnOn();
        }
        void undo() override {
            this->bulb->turnOff();
        }
        void redo() override {
            this->execute();
        }
};

class TurnOff: public Command{
    private:
        Bulb* bulb;
    public:
        TurnOff(Bulb* b): bulb(b) {}
        void execute() override {
            this->bulb->turnOff();
        }
        void undo() override {
            this->bulb->turnOn();
        }
        void redo() override {
            this->execute();
        }
};

class RemoteControl{
    // Invoker
    private:
        Command* command;
    public:
        RemoteControl(Command* cmd){
            this->command = cmd;
        }
        void Submit(){
            this->command->execute();
        }

};

int main() {
    std::cout << "Command Pattern Demo" << std::endl;
    Bulb* bulb = new Bulb();

    Command* onCommand = new TurnOn(bulb);
    Command* offCommand = new TurnOff(bulb);

    RemoteControl* remote = new RemoteControl(onCommand);
    remote->Submit();

    remote = new RemoteControl(offCommand);
    remote->Submit();

    delete bulb;
    delete onCommand;
    delete offCommand;
    delete remote;

    return 0;
}