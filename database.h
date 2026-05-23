// database.h
#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

// load meals from database
void loadMealsFromCSV(vector<meal>& Meals, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return;
    }

    string line;
    // by3ml skip l awl line (header)
    getline(file, line);
    while (getline(file, line)) {
        // by3ml divide lel line into parts
        stringstream ss(line);
        string name, caloriesStr, proteinStr, goal;
        // by3ml read untill coma
        getline(ss, name, ',');
        getline(ss, caloriesStr, ',');
        getline(ss, proteinStr, ',');
        getline(ss, goal, ',');
        name=tolowerStr(name);
        goal =tolowerStr(goal);
        float calories = stof(caloriesStr);
        float protein = stof(proteinStr);
        meal m(name, calories, protein, goal);
        Meals.push_back(m);
    }
    file.close();
    cout << "Meals loaded successfully from CSV!" << endl;
}

// save data to database 
void saveMealsToCSV(vector<meal>& Meals, const string& filename) {
    // open file lel writing
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return;
    }

    // Header
    file << "Name,Calories,Protein,Goal\n";
    // write meals fel csv file
    for (int i = 0; i < Meals.size(); i++) {
        file << Meals[i].getName() << ","
            << Meals[i].getCalories() << ","
            << Meals[i].getProtein() << ","
            << Meals[i].getGoal() << "\n";
    }
    file.close();
    cout << "Meals saved successfully to CSV!" << endl;
}

//header guard bymn3 el code eno ytkrr
#endif