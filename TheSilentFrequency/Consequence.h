#pragma once
#include <iostream>
#include <string>
#include "EtatPartie.h"
using namespace std;

class Consequence {
public:
    virtual ~Consequence();
    virtual void appliquer(EtatPartie&) const = 0;
    virtual string decrire() const = 0;
};
