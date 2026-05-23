#include<iostream>
#include<string>
#include<vector>
# include<cctype> // used in to lower case 

using namespace std;

//============================= Dina ============================= 
string tolowerStr( string s){
    for(char &c :s){
        c= tolower(c);
    }
    return s;
}
//class meal
class meal{
    private:
    string name;
    float calories;
    float protein;
    double ratio;
    string goal;
    public:
    meal():name(""),calories(0.0),protein(0.0),ratio(0.0),goal(""){}
    meal(string n, float c, float p,string g){
        this->name=n;
        this->calories=c;
        this->protein=p;
        this->goal=g;
        setRatio();
    }
    
    string getName() const{
        return name;
    }
    
    float getCalories()const{
        return calories;
    }
    
    float getProtein()const{
        return protein;
    }
    
    double getRatio()const{
        return ratio;
    }
    
    string getGoal()const{
        return goal;
    }

void setCalories(float ca){
    if(ca>0.0){
        calories=ca;
        setRatio();
    }
    else
    {
        cout<<"Invalid input"<<endl;
    }
}

void setProtein(float pr){
    if(pr>0.0){
        protein=pr;
        setRatio();
    }
    else
    {
        cout<<"invalid input"<<endl;
    }
}

void setRatio(){
    if(calories>0){
        ratio= (double)protein/calories;
}
else{
    cout<<"calories can't be zero"<<endl;
}
}

void setGoal(string go ){
    if(go!=""){
        goal=go;
    }
    else{
        cout<<"invalid input"<<endl;
    }
}

// display function
void displayMeals()const{
    cout<<"Name: "<<name<<endl;
    cout<<"Calories: "<<calories<<endl;
    cout<<"Protein: "<<protein<<endl;
    cout<<"Ratio: "<<ratio<<endl;
    cout<<"Goal: "<<goal<<endl;
    cout<<"__________________"<<endl;
}};
#include "database.h"

// add meal function
void addMeal(vector<meal>&Meals){
    string name;
    float calories;
    float protein;
    string goal;
    cin.ignore();
    cout<<"Enter the name of the meal: "<<endl;
    getline(cin,name);
    name=tolowerStr(name);
    while(name==""){
        cout<<"Invalid name!..Enter again: "<<endl;
        getline(cin,name);
        
    }
        cout<<"Enter amount of calories in the meal: "<<endl;
        cin>>calories;
    while(calories<=0.0){
        cout<<"Invalid calories!..Enter again: "<<endl;
        cin>>calories;
}
        cout<<"Enter amount of protein in the meal: "<<endl;
        cin>>protein;
    while(protein<=0.0){
        cout<<"Invalid protein!..Enter again: "<<endl;
        cin>>protein;
}

cin.ignore();

cout<<"Enter goal: ";
getline(cin,goal);
goal= tolowerStr(goal);
while(goal==""){
    cout<<"Invalid input!... Enter again"<<endl;
    getline(cin,goal);
    
}
meal m(name,calories,protein,goal);
Meals.push_back(m);
cout<<"meal added successfully"<<endl;
}


// delete function (by name) 

void deleteMeal(vector<meal>&Meals){
    string name;
    cout<<"Enter name to delete: ";
    cin.ignore();
    getline(cin, name);
    name = tolowerStr(name);
    for(int i =0;i<Meals.size();i++){
        if(Meals[i].getName()==name){
            Meals.erase(Meals.begin()+i);
            cout<<"Meal deleted successfully"<<endl;
            return;
        }
    }
    cout<<"Meal not found!"<<endl;
}


// update function

void updateMeal(vector<meal>&Meals){
    string name;
    cout<<"Enter name to update: "<<endl;
    cin.ignore();
    getline(cin,name);
    name= tolowerStr(name);
    for(int i =0;i<Meals.size();i++){
        if(Meals[i].getName()==name){
            float calories;
            float protein;
            string goal;
            cout<<"Enter new calories: "<<endl;
            cin>>calories;
            while(calories<=0.0){
                cout<<"Invalid Calories!...Enter again: "<<endl;
                cin>>calories;
            }
            cout<<"Enter new protein: "<<endl;
            cin>>protein;
            while(protein<=0.0){
                cout<<"Invalid protein!...Enter again: "<<endl;
                cin>>protein;
            }
            cin.ignore();
            cout<<"enter new goal:"<<endl;
            getline(cin,goal);
            goal=tolowerStr(goal);
            while(goal==""){
                cout<<"Invalid input!... Enter again"<<endl;
                getline(cin,goal);
            }
            Meals[i].setCalories(calories);
            Meals[i].setProtein(protein);
            Meals[i].setGoal(goal);
        
        cout<<"Meal updated successfully"<<endl;
        return;
        }
    }
            cout<<"Meal not found"<<endl;
}


//============================= Barthena =============================


// display sorted meals
void sortedMeals(vector<meal>&Meals){
    cout<<endl<<"--- sorted Meals ---"<<endl;
    for(int i =0;i<Meals.size();i++){
    cout<<"Name: "<<Meals[i].getName()<<endl;
    cout<<"Calories: "<<Meals[i].getCalories()<<endl;
    cout<<"Protein: "<<Meals[i].getProtein()<<endl;
    cout<<"Ratio: "<<Meals[i].getRatio()<<endl;
    cout<<"Goal: "<<Meals[i].getGoal()<<endl;
    cout<<"__________________"<<endl;
    }
}

bool compare( meal a, meal b , int sortType){
    if(sortType==1){
        return a.getCalories() < b.getCalories();
    }
    else if (sortType==2){
        return a.getProtein() < b.getProtein();
    }
    else if(sortType==3){
        return a.getRatio()<b.getRatio();
    }
    else if(sortType==4){
    return tolowerStr(a.getName())< tolowerStr(b .getName());
    }
    else{
        return tolowerStr(a.getGoal())<tolowerStr(b.getGoal());
    }
}


//Merge Sort


void merge(vector<meal>&Meals,int l , int m, int r , int sortType){
    vector<meal> L,R;
    for(int i =l; i<=m;i++){
        L.push_back(Meals[i]);
    }
    for(int i =m+1; i<=r; i++){
        R.push_back(Meals[i]);
    }
    int i =0 , j=0,k=l;
    while(i<L.size() && j<R.size()){
        if(compare(L[i],R[j],sortType)){
            Meals[k++]=L[i++];
        }else{
            Meals[k++]=R[j++];
        }
    }
    while(i<L.size()){
        Meals[k++]=L[i++];
    }
    while(j<R.size()){
        Meals[k++]=R[j++];
    }
}

void mergeSort(vector<meal>&Meals,int l , int r,int sortType){
    if(Meals.empty() || l>=r) return;
        int m =(l+r)/2;
        mergeSort(Meals,l,m,sortType);
        mergeSort(Meals,m+1,r,sortType);
        merge(Meals,l,m,r,sortType);
    
}

//============================= Philo ==============================

class stack{
    private: 
    int top;
    int capacity;
    meal* arr;
    public:
    stack(int size){
        capacity=size;
        arr=new meal[capacity];
        top=-1;
    }
    ~stack(){
        delete[] arr;
    }
    bool isEmpty(){
        return top ==-1;
    }
    bool isFull(){
        return top==capacity -1;
    }
    void push(meal m){
        if(isFull()){
            cout<<"Stack is full!"<<endl;
            return;
        }
        arr[++top]=m;
    }
    void pop(){
        if(isEmpty()){
            cout<<" Stack is empty"<<endl;
            return;
        }
        top--;
    }
    meal peak(){
        if(isEmpty()){
            cout<<"Stack is empty!"<<endl;
            return meal();
        }
        return arr[top];
    }
};
void showRecent(stack& s){
    cout<<endl<<"Recently viewed Meals: "<<endl;
    while(!s.isEmpty()){
        cout<<s.peak().getName()<<endl;
        s.pop();
    }
}
//============================= Marina ============================


// linear search(by name)

void searchByName(vector<meal>&Meals,string name , stack& recentMeals){
    bool found = false;
    for(int i = 0; i < Meals.size(); i++){
        string mealName = tolowerStr(Meals[i].getName());
        // prefix search y3ni bya5od awl name mn el user w ytl3 kol el meals elly feha nfs el name
        if(mealName.find(name) == 0){
            Meals[i].displayMeals();
            recentMeals.push(Meals[i]);
            found = true;
        }
    }
    if(!found){
        cout<<"Meal not found!"<<endl;
    }
}

// liear search ( goal)

void SearchByGoal(vector<meal>& Meals,string goal,stack& recentMeals){
    bool found = false;
    for(int i = 0; i < Meals.size(); i++){
        string mealGoal = tolowerStr(Meals[i].getGoal());
        if(mealGoal == goal){
            Meals[i].displayMeals();
            recentMeals.push(Meals[i]);
            found = true;
        }
    }
    if(!found){
        cout<<"Meal not found"<<endl;
    }
}

//============================= Marten ============================= 
class Node{
public:
    meal mealData;
    Node* left;
    Node* right;
    Node(meal m){
        mealData = m;
        left = nullptr;
        right = nullptr;
    }
};

class BST{
private:
    Node* root;
    // insert
    Node* insert(Node* node, meal m){
        if(node == nullptr){
            return new Node(m);
        }
        if(m.getCalories() < node->mealData.getCalories()){
            node->left = insert(node->left, m);
        }
        else{
            node->right = insert(node->right, m);
        }
        return node;
    }
    // inorder traversal
    void inOrder(Node* node){
        if(node != nullptr){
            inOrder(node->left);
            node->mealData.displayMeals();
            inOrder(node->right);
        }
    }
    // search
    Node* search(Node* node, float calories){
        if(node == nullptr || node->mealData.getCalories() == calories){
            return node;
        }
        if(calories < node->mealData.getCalories()){
            return search(node->left, calories);
        }
        return search(node->right, calories);
    }
    // minimum node
    Node* minValueNode(Node* node){
        Node* current = node;
        while(current && current->left != nullptr){
            current = current->left;
        }
        return current;
    }
    // delete
    Node* deleteNode(Node* node, float calories){
        if(node == nullptr){
            return node;
        }
        if(calories < node->mealData.getCalories()){
            node->left = deleteNode(node->left, calories);
        }
        else if(calories > node->mealData.getCalories()){
            node->right = deleteNode(node->right, calories);
        }
        else{
            // node with one child or no child
            if(node->left == nullptr){
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if(node->right == nullptr){
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // node with two children
            Node* temp = minValueNode(node->right);
            node->mealData = temp->mealData;
            node->right = deleteNode(node->right, temp->mealData.getCalories());
        }
        return node;
    }

public:
    BST(){
        root = nullptr;
    }
    // add meal
    void addMeal(string name, float calories, float protein, string goal){
        meal m(name, calories, protein, goal);
        root = insert(root, m);
    }

    // display meals
    void displayMeals(){
        if(root == nullptr){
            cout << "Tree is empty!" << endl;
            return;
        }
        inOrder(root);
    }

    // search meal
    void searchMeal(float calories){
        Node* result = search(root, calories);
        if(result == nullptr){
            cout << "Meal not found!" << endl;
        }
        else{
            result->mealData.displayMeals();
        }
    }

    // remove meal
    void removeMeal(float calories){
        root = deleteNode(root, calories);
    }
};

//============================= Mego =============================

void displayRecommendedMeals(vector<meal>& selectedMeals,float totalCalories){
    cout<<endl<<"------- Recommended Meals -------"<<endl;
    for(int i=0;i<selectedMeals.size();i++){
        selectedMeals[i].displayMeals();
    }
    cout<<"Total Calories: "<<totalCalories<<endl;
}


void recommendBulk(vector<meal> Meals,float targetCalories){
    if(Meals.empty()){
        cout<<"No meals available!"<<endl;
        return;
    }
    vector<meal> selectedMeals;
    float totalCalories = 0;
    for(int i = 0; i < Meals.size(); i++){
        string goal = tolowerStr(Meals[i].getGoal());
        if(goal == "bulk" || goal=="maintain"){
            if(totalCalories + Meals[i].getCalories() <= targetCalories){
                selectedMeals.push_back(Meals[i]);
                totalCalories += Meals[i].getCalories();
            }
        }
    }
    displayRecommendedMeals(selectedMeals,totalCalories);
}

void recommendCut(vector<meal> Meals,float targetCalories){
    if(Meals.empty()){
        cout<<"No meals available!"<<endl;
        return;
    }
    vector<meal> selectedMeals;
    float totalCalories = 0;
    for(int i = 0; i < Meals.size(); i++){
        string goal = tolowerStr(Meals[i].getGoal());
        if(goal == "cut" || goal=="maintain"){
            if(totalCalories + Meals[i].getCalories() <= targetCalories){
                selectedMeals.push_back(Meals[i]);
                totalCalories += Meals[i].getCalories();
            }
        }
    }
    displayRecommendedMeals(selectedMeals,totalCalories);
}


//============================= philo =============================
void filterByCalories(vector<meal>&Meals,float minCal,float maxCal){
    mergeSort(Meals,0,Meals.size()-1,1);
    cout<<endl<<"Meals in calories range: "<<endl;
    for(int i =0; i<Meals.size();i++){
        if(Meals[i].getCalories()>=minCal && Meals[i].getCalories()<=maxCal){
            Meals[i].displayMeals();
        }
    }
}

void filterByProtein(vector<meal>&Meals,float minPro,float maxPro){
    mergeSort(Meals,0,Meals.size()-1,2);
    cout<<endl<<"Meals in protein range: "<<endl;
    for(int i =0 ;i<Meals.size();i++){
        if(Meals[i].getProtein()>=minPro && Meals[i].getProtein()<=maxPro){
            Meals[i].displayMeals();
        }
    }
}


void showStatistics(vector<meal>& Meals){ 
    if(Meals.empty()){
        cout<<"No meals available!"<<endl;
        return;
    }
    float totalCalories =0;
    meal highestCalories=Meals[0];
    meal highestProtein =Meals[0];
    meal lowestCalories =Meals[0];
    for(int i =0;i< Meals.size();i++){
        totalCalories+=Meals[i].getCalories();
        if(Meals[i].getCalories()>highestCalories.getCalories()){
            highestCalories=Meals[i];
        }
        if(Meals[i].getProtein()>highestProtein.getProtein()){
            highestProtein=Meals[i];
        }
        if(Meals[i].getCalories()<lowestCalories.getCalories()){
            lowestCalories=Meals[i];
        }
    }
    cout<<endl<<"Average calories: "<< totalCalories/Meals.size()<<endl;
    cout<<"Highest calories meal: "<<highestCalories.getName()<<endl;
    cout<<"Highest protein meal:"<<highestProtein.getName()<<endl;
    cout<<"lowest calories meal: "<<lowestCalories.getName()<<endl;
}

//=============================Mego =============================
int main(){
    vector<meal> Meals;
    loadMealsFromCSV(Meals, "meals.csv");
BST tree;
    stack recentMeals(100);
    int choice;
    do{
        cout << endl<<"========== Meal Management =========="<<endl;
        cout << "1. Add meal"<<endl;
        cout << "2. Display meals"<<endl;
        cout << "3. Delete meal"<<endl;
        cout << "4. Update meal"<<endl;
        cout << "5. Sort meals "<<endl;
        cout << "6. Search by Name"<<endl;
        cout << "7. Search by Goal"<<endl;
        cout << "8. Recommend Bulk Meals"<<endl;
        cout << "9. Recommend Cut Meals"<<endl;
        cout << "10. Filter by calories"<<endl;
        cout << "11. Filter by protein"<<endl;
        cout << "12. show statistics"<<endl;
        cout << "13. show recently viewed"<<endl;
        cout << "14. Display by Calories "<<endl;
        cout << "15. search by calories" <<endl; 
        cout << "16. Exit"<<endl;
        cout << "Enter choice: ";
        cin >> choice;
        while(cin.fail()){
            cin.clear();
            cin.ignore(10000,'\n');
            cout<<"Invalid choice, enter again: ";
            cin>>choice;
        }
        while(choice < 1 || choice > 16){
            cout << "Invalid choice, enter again: ";
            cin >> choice;
        }
        switch(choice){
        case 1:
            addMeal(Meals);
            saveMealsToCSV(Meals, "meals.csv");
            break;
        case 2:
            if(Meals.size() == 0){
                cout << "No meals found"<<endl;
            }
            else{
                sortedMeals(Meals);
            }
            break;
        case 3:
            deleteMeal(Meals);
            saveMealsToCSV(Meals, "meals.csv");
            break;
        case 4:
            updateMeal(Meals);
            saveMealsToCSV(Meals, "meals.csv");
            break;
        case 5:{
            int sortType;
            cout << "Sort by:"<<endl;
            cout << "1-Calories"<<endl;
            cout << "2-Protein"<<endl;
            cout << "3-Ratio"<<endl;
            cout << "4-Name"<<endl;
            cout << "5-Goal"<<endl;
            cin >> sortType;
            if(Meals.empty()){
                cout<<"No meals to sort"<<endl;
            }
            else{
                mergeSort(Meals,0,Meals.size()-1,sortType);
                sortedMeals(Meals);
            }
            break;
        }
        case 6:{
            if(Meals.empty()){
                cout<<"No meals found"<<endl;
                break;
            }
            string name;
            cin.ignore();
            cout<<"Enter name to search: ";
            getline(cin,name);
            name=tolowerStr(name);
            searchByName(Meals,name,recentMeals);
            break;
        }
        case 7:{
                if(Meals.empty()){
                cout<<"No meals found"<<endl;
                break;
            }
            string goal;
            cin.ignore();
            cout<<"Enter goal to search: ";
            getline(cin,goal);
            goal=tolowerStr(goal);
            SearchByGoal(Meals,goal,recentMeals);
            break;
        }
        case 8:{
            float targetCalories;
            cout<<"Enter target calories: "<<endl;
            cin>>targetCalories;

            recommendBulk(Meals,targetCalories);
            break;
        }
        case 9:{
            float targetCalories;
            cout<<"Enter target calories: "<<endl;
            cin>>targetCalories;

            recommendCut(Meals,targetCalories);
            break;
        }
        case 10:{
            float minCal;
            float maxCal;
            cout<<"Enter Min Calories:"<<endl;
            cin>> minCal;
            cout<<"Enter Max Calories:"<<endl;
            cin>>maxCal;
            filterByCalories(Meals,minCal,maxCal);
            break;
        }
        case 11:{
            float minPro;
            float maxPro;
            cout<<"Enter Min protein:"<<endl;
            cin>>minPro;
            cout<<"Enter Max Protein:"<<endl;
            cin>>maxPro;
            filterByProtein(Meals,minPro,maxPro);
            break;
        }
        case 12:{
            showStatistics(Meals);
            break;
        }
        case 13:{
            showRecent(recentMeals);
            break;
        }
        case 14:{
        BST tree;
        for(int i = 0; i < Meals.size(); i++){
            tree.addMeal(Meals[i].getName(),Meals[i].getCalories(),Meals[i].getProtein(),Meals[i].getGoal());
        }
        tree.displayMeals();
            break;
    }
        case 15:{
            BST tree;
            for(int i = 0; i < Meals.size(); i++){
                tree.addMeal(
                    Meals[i].getName(),
                    Meals[i].getCalories(),
                    Meals[i].getProtein(),
                    Meals[i].getGoal()
                );
            }
            float CAl;
            cout<<"Enter calories: "<<endl;
            cin>>CAl;
            tree.searchMeal(CAl);
            break;
        }
        case 16:
            cout<<"Exiting program..."<<endl;
            break;
        }
    }while(choice != 16);
    saveMealsToCSV(Meals, "meals.csv");
    return 0;
}
