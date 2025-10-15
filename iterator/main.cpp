#include <iostream>
using namespace std;

class MyIterator{
    public:
        virtual void first() = 0;
        virtual void next() = 0;
        virtual bool isDone() = 0;
        virtual int currentItem() = 0;
        virtual ~MyIterator() {}
};

class concreteIterator : public MyIterator{
    private:
        int* _array;
        int _size;
        int _current;
    public:
        concreteIterator(int* array, int size) : _array(array), _size(size), _current(0) {}
        
        void first() override {
            _current = 0;
        }
        
        void next() override {
            if (_current < _size) {
                _current++;
            }
        }
        
        bool isDone() override {
            return _current >= _size;
        }
        
        int currentItem() override {
            if (isDone()) {
                throw out_of_range("Iterator out of range");
            }
            return _array[_current];
        }
};
class MyAggregate{
    public:
        virtual MyIterator* createIterator() = 0;
        virtual ~MyAggregate() {}
};

class concreteAggregate : public MyAggregate{
    private:
        int* _array;
        int _size;
    public:
        concreteAggregate(int* array, int size) : _array(array), _size(size) {}
        
        MyIterator* createIterator() override {
            return new concreteIterator(_array, _size);
        }
        
        ~concreteAggregate() {
            delete[] _array;
        }
};

int main() {
    int* array = new int[5]{1, 2, 3, 4, 5};
    MyAggregate* aggregate = new concreteAggregate(array, 5);
    MyIterator* iterator = aggregate->createIterator();
    
    for (iterator->first(); !iterator->isDone(); iterator->next()) {
        cout << iterator->currentItem() << " ";
    }
    cout << endl;
    
    delete iterator;
    delete aggregate;
    
    return 0;
}