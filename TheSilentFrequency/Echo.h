#pragma once
#include <iostream>
#include <string>
using namespace std;

class Echo {
    friend class GestionnaireHistoire;

private:
    string titre;
    string origine;
    string consequence;
    bool mortel;
    string morale;

public:
    Echo(const string&, const string&, const string&, bool, const string& = "");
    bool estMortel() const;
};
