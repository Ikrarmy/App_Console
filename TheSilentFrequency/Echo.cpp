#include <iostream>
#include <string>
#include "Echo.h"
using namespace std;

Echo::Echo(const string& titre, const string& origine, const string& consequence, bool mortel,
           const string& morale) {
    this->titre = titre;
    this->origine = origine;
    this->consequence = consequence;
    this->mortel = mortel;
    this->morale = morale;
}

bool Echo::estMortel() const { return this->mortel; }
