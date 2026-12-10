#include <iostream> 
#include <string>
using namespace std;

struct TreeNode{
 
    int id;
    string name;
    int roomNumber;
    int seatNumber;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* treeRoot = NULL;

TreeNode* insertStudentNode(TreeNode* treePtr , int id , string name ,int roomNumber, int seatNumber){
    if (treePtr == NULL){
        TreeNode* newNodePtr = new TreeNode;
        newNodePtr->id = id;
        newNodePtr->name = name;
        newNodePtr->roomNumber = roomNumber;
        newNodePtr->seatNumber = seatNumber;
        newNodePtr->left = NULL;
        newNodePtr->right = NULL;
        return newNodePtr;

    }
    
    if(id < treePtr->id ){
        treePtr->left = insertStudentNode(treePtr->left ,id, name ,roomNumber , seatNumber);
    }
    else if ( id > treePtr->id ){
         treePtr->right = insertStudentNode(treePtr->right ,id, name ,roomNumber , seatNumber);
    }
    
    return treePtr;
}

void insertStudent( int id , string name ,int roomNumber, int seatNumber){
    treeRoot = insertStudentNode(treeRoot ,id, name ,roomNumber , seatNumber);
    
}

void searchStudent(int id){
    TreeNode* treePtr = treeRoot;
    
    if(treePtr == NULL){
        cout<< "Student tree is empty " <<endl;
        return;
    }

    while(treePtr != NULL){
        if (id == treePtr->id ){
           cout<< "Student found "<<endl;
           cout<< "Name: "<< treePtr->name <<endl;
           cout<< "Room: "<< treePtr->roomNumber <<endl;
           cout<< "Seat: "<< treePtr->seatNumber <<endl;
           return;
        }
        else if(id < treePtr->id){

            treePtr = treePtr->left;
        }
        else
        {
            treePtr = treePtr->right;
        }
    }
    cout << "student was not found in the allocated students tree."<<endl;
}

TreeNode* findMinimum(TreeNode* treePtr){

    while(treePtr != NULL && treePtr->left !=NULL){
        treePtr = treePtr->left;
    }
    return treePtr; 
}

TreeNode* deleteStudentNode(TreeNode* treePtr, int id ,bool& found){
    if( treePtr == NULL){
        return NULL;
    }

    if(id < treePtr->id ){
        treePtr->left = deleteStudentNode(treePtr-> left , id , found);
    }
    else if( id > treePtr->id){
        treePtr->right = deleteStudentNode(treePtr->right, id ,found);
    }
    else{
        found = true;

        if (treePtr->left == NULL){
            TreeNode* rightPtr = treePtr->right;
            delete treePtr;
            return rightPtr;
        }
        else if (treePtr->right == NULL){
            TreeNode* leftPtr = treePtr->left;
            delete treePtr;
            return leftPtr;
        }
        else{

            TreeNode* minPtr = findMinimum(treePtr->right);

            treePtr->id = minPtr->id;
            treePtr->name = minPtr->name;
            treePtr->roomNumber = minPtr->roomNumber;
            treePtr->seatNumber = minPtr->seatNumber;

            bool ignored = false;
            treePtr->right = deleteStudentNode(treePtr->right, minPtr->id , ignored);
        }
    }
    return treePtr;
}

bool deleteStudent(int id){
    bool found = false;
    treeRoot = deleteStudentNode(treeRoot , id ,found);

    if(found){
        cout<<"Student deleted from the BST."<<endl;
    }
    else{
        cout<<"Student was not found in the BST."<<endl;
    }
   return found;
}

void displayInOrder(TreeNode* treePtr){

    if(treePtr != NULL){
        displayInOrder(treePtr->left);
        
        cout<< "ID: "<<   treePtr->id
            << " | Name: " << treePtr->name
            << " | Room: " << treePtr->roomNumber
            << " | Seat: " << treePtr->seatNumber <<endl;
 
            displayInOrder(treePtr->right);
    }
}

void displayPreOrder(TreeNode* treePtr){
    if (treePtr != NULL){
        cout<< "ID: "<< treePtr->id 
            << " | Name: " << treePtr->name
            << " | Room: " << treePtr->roomNumber
            << " | Seat: " << treePtr->seatNumber <<endl;
 
            displayPreOrder( treePtr->left);
            displayPreOrder( treePtr->right);
    }
}

void displayBST(){
    if(treeRoot == NULL){
        cout<<"Student tree is empty"<<endl;
    }
    else
    {
      cout<< "Allocated students (Inorder):"<<endl;
      displayInOrder(treeRoot);
    }
}

void displayPreOrderBST(){

    if( treeRoot == NULL)
    {
        cout<< "student tree is empty "<<endl;
    }
    else
    {
       cout<<"Allocated students (Preorder): "<<endl;
       displayPreOrder(treeRoot);
    }
}
