
#include <iostream>
using namespace std;
#include <stack>
// class Memento;

class Memento {
    private:
        string text;
    
    public:
     Memento(string text){
         this->text=text;
         
     }
     string getSaved(){
         return this->text;
     }
    
};

class TextArea{
    
    friend Memento;
    
    private:
        string text;
        
        
    public:
        TextArea(){
            this->text="";
        }
        string getText(){
            return this->text;
        }
        void setText(string text){
            this->text=text;
        }
        Memento takeScreenshot(){
            return  Memento(this->text);
        }
        
        void restore(Memento memento){
            this->text=memento.getSaved();
        }
        
};

class Editor{
    private:
        stack<Memento> history;
        stack<Memento> redoHistory;
        TextArea textArea;
    public:
        Editor(){
            this->history=stack<Memento>();
            this->textArea=TextArea();
        }
        void write(string text){
            this->textArea.setText(text);
            history.push(this->textArea.takeScreenshot());
            currentText();
        }
        void redo(){
            if(!redoHistory.empty()){
                Memento memento=redoHistory.top();
                redoHistory.pop();
                this->textArea.restore(memento);
            } else {
                cout<<"Nothing to redo"<<endl;
            }
        }
        void currentText(){
            cout<<this->textArea.getText()<<endl;
        }
        void undo(){
            if(!history.empty()){
                Memento memento=history.top();

                redoHistory.push(history.top());
                history.pop();
                this->textArea.restore(memento);
                
            } else {
                cout<<"Nothing to undo"<<endl;
            }
        }

};



int main()
{
    std::cout<<"Hello World"<<endl;
    Editor editor;
    editor.write("my name is John");
    editor.write("im form South Africa");
    editor.undo();
    editor.undo();

        editor.redo();
    editor.redo();
    editor.redo();
    editor.redo();
    // editor.currentText();
    

    return 0;
}