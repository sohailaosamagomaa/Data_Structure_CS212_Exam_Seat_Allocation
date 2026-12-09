#include <iostream>
using namespace std;

int history [100];
int topIndex = -1;

bool isEmptyStack () {
    return topIndex == -1;
}

int StackSize(){
       return topIndex +1;
}

void pushHistory (int studentID){
    if (topIndex == 99){
        cout<<"History stack is full \n";
    }
    
    else{
        topIndex ++;
        history[topIndex] = studentID;
    }
}

void popHistory() {
    if (isEmptyStack())
    {
        cout<<"History stack is empty . \n";
    }
    else {
        cout<<"removed from history : "<<history[topIndex]<<endl;
        topIndex -- ;
    }
}

void peekHistory(){
    if (isEmptyStack()){
        cout<<"History stack is empty. \n";
    }
    else {
        cout<<"Top student ID : "<<history[topIndex]<<endl;
    }
    
}

void displayHistory()
{
    if (isEmptyStack()){
        cout<<"History stack is empty \n";
    }
    
    else{
        cout<<"allocation History(latest first):\n";
        for (int i = topIndex; i>=0 ; i--)
        {
            cout<<history[i]<<endl;
        }
        cout<<"Stack size :"<<StackSize()<<endl;
    }
}



