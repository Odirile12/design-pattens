#include <iostream>
using namespace std;

class Bloon{
    private:
        string color;
        int health;
        float speed;
        int reward;
    public:
        Bloon(string color,int health,float speed,int reward):
        color(color),health(health),speed(speed),reward(reward){
            cout << "Bloon created with color: " << color << ", health: " << health 
                 << ", speed: " << speed << ", reward: " << reward << endl;
        }
        virtual void pop()=0;
        virtual void move() {
            cout << "Bloon is moving at speed: " << speed << endl;
        }

};

class RedBloon: public Bloon{
    private:


    public:
        RedBloon():Bloon("Red",1,1.0f,1){
            cout << "RedBloon created." << endl;
        }
        void pop() override{
            cout << "RedBloon popped!" << endl;
        }

        

};

class BlueBloon: public Bloon{
    private:
    public:
        BlueBloon():Bloon("Blue",2,1.5f,2){
            cout << "BlueBloon created." << endl;
        }
        void pop() override{
            cout << "BlueBloon popped!" << endl;
        }
    
};


int main(){
    RedBloon redBloon;
    BlueBloon blueBloon;

    

    return 0;
}