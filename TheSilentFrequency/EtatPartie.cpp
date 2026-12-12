#include <iostream>
#include <string>
#include <vector>
#include "EtatPartie.h"
#include "Console.h"
using namespace std;

EtatPartie::EtatPartie() {
    this->lieuActuel = nullptr;
    this->personnageActuel = "";
}

EtatPartie::~EtatPartie() {
    this->reinitialiser();
}

void EtatPartie::reinitialiser() {
    for (Personnage* p : this->personnages)
        delete p;
    this->personnages.clear();
    this->relations.clear();
    this->inventaire.vider();
    this->historique.vider();
    this->drapeaux.clear();
    this->echos.clear();
    this->lieuxDecouverts.clear();
    this->lieuActuel = nullptr;
    this->personnageActuel = "";
}

void EtatPartie::ajouterPersonnage(Personnage* p) { this->personnages.push_back(p); }

Personnage* EtatPartie::trouverPersonnage(const string& nom) const {
    for (Personnage* p : this->personnages)
        if (p->porteLeNom(nom)) return p;
    return nullptr;
}

PersonnageJouable* EtatPartie::trouverJouable(const string& nom) const {
    Personnage* p = this->trouverPersonnage(nom);
    if (p != nullptr && p->estJouable())
        return static_cast<PersonnageJouable*>(p);
    return nullptr;
}

void EtatPartie::afficherPersonnages() const {
    Console::separateur();
    for (Personnage* p : this->personnages) {
        p->afficherProfil();
        cout << '\n';
    }
    Console::separateur();
}

void EtatPartie::ajouterRelation(const string& a, const string& b, int valeur) {
    this->relations.push_back(Relation(a, b, valeur));
}

int EtatPartie::confianceEntre(const string& a, const string& b) const {
    for (const Relation& r : this->relations)
        if (r.concerne(a, b)) return r.valeur;
    return 0;
}

void EtatPartie::modifierRelation(const string& a, const string& b, int delta) {
    for (Relation& r : this->relations)
        if (r.concerne(a, b)) { r.modifier(delta); return; }
}

void EtatPartie::afficherRelations() const {
    Console::separateur();
    Console::ecrire("RELATIONS");
    for (const Relation& r : this->relations) {
        string signe = (r.valeur > 0) ? "+" : "";
        string ligne = "  " + r.personnageA + " <-> " + r.personnageB + " : "
                       + Relation::niveauPour(r.valeur) + " (" + signe + to_string(r.valeur) + ")";
        if (r.valeur == Relation::MAX) ligne += " — au maximum";
        if (r.valeur == Relation::MIN) ligne += " — au plus bas";
        Console::ecrire(ligne);
    }
    Console::ecrire("  (de -5 = hostile à +5 = confiance totale)");
    Console::separateur();
}

void EtatPartie::ajouterDrapeau(const string& nom) {
    if (!this->aDrapeau(nom)) this->drapeaux.push_back(nom);
}

bool EtatPartie::aDrapeau(const string& nom) const {
    for (const string& d : this->drapeaux)
        if (d == nom) return true;
    return false;
}

void EtatPartie::ajouterIndice(const Indice& indice) {
    Indice trouve = indice;
    string lieu = (this->lieuActuel != nullptr) ? this->lieuActuel->nom : "";
    trouve.marquerTrouve(this->personnageActuel, lieu);
    this->inventaire.ajouter(trouve);
}
bool EtatPartie::possedeIndice(const string& id) const { return this->inventaire.possede(id); }
int EtatPartie::compterIndices() const { return this->inventaire.taille(); }
void EtatPartie::afficherIndices() const { this->inventaire.afficher(); }
void EtatPartie::afficherResumeIndices() const { this->inventaire.afficherResume(); }

void EtatPartie::commencerChapitre(int numero, const string& titre) { this->historique.commencerChapitre(numero, titre); }
void EtatPartie::noterDecision(const string& phrase, const string& etiquette, const string& valeur) {
    this->historique.ajouter(phrase, etiquette, valeur);
}
int EtatPartie::compterDecisions() const { return this->historique.compterDecisions(); }
void EtatPartie::afficherDecisionsDepuis(int debut) const { this->historique.afficherDepuis(debut); }
void EtatPartie::afficherBilanDecisions() const { this->historique.afficher(); }

void EtatPartie::ajouterEcho(const Echo& e) { this->echos.push_back(e); }

vector<PersonnageJouable*> EtatPartie::listerJouables() const {
    vector<PersonnageJouable*> liste;
    for (Personnage* p : this->personnages)
        if (p->estJouable()) liste.push_back(static_cast<PersonnageJouable*>(p));
    return liste;
}

int EtatPartie::compterSecretsRevelees() const {
    int n = 0;
    for (PersonnageJouable* p : this->listerJouables())
        if (p->estSecretRevele()) n++;
    return n;
}

int EtatPartie::compterSurvivants() const {
    int n = 0;
    for (PersonnageJouable* p : this->listerJouables())
        if (p->estVivant()) n++;
    return n;
}

void EtatPartie::afficherRelationsDe(const string& nom) const {
    for (const Relation& r : this->relations) {
        if (r.personnageA != nom && r.personnageB != nom) continue;
        string autre = (r.personnageA == nom) ? r.personnageB : r.personnageA;
        string signe = (r.valeur > 0) ? "+" : "";
        string ligne = "  " + autre + " : " + Relation::niveauPour(r.valeur) + " (" + signe + to_string(r.valeur) + ")";
        if (r.valeur == Relation::MAX) ligne += " — au maximum";
        if (r.valeur == Relation::MIN) ligne += " — au plus bas";
        Console::ecrire(ligne);
    }
}

int EtatPartie::calculerConfianceMoyenne(const string& nom) const {
    int total = 0, nombre = 0;
    for (const Relation& r : this->relations)
        if (r.personnageA == nom || r.personnageB == nom) {
            total += r.valeur;
            nombre++;
        }
    if (nombre == 0) return 0;
    return total / nombre;
}

void EtatPartie::entrerDans(Lieu* l) { this->lieuActuel = l; }
void EtatPartie::quitterLieu() { this->lieuActuel = nullptr; }
bool EtatPartie::estDansLieu(Lieu* l) const { return this->lieuActuel == l; }

bool EtatPartie::aDecouvert(Lieu* l) const {
    for (Lieu* d : this->lieuxDecouverts)
        if (d == l) return true;
    return false;
}

void EtatPartie::ajouterLieuDecouvert(Lieu* l) {
    if (!this->aDecouvert(l)) this->lieuxDecouverts.push_back(l);
}

int EtatPartie::compterLieuxDecouverts() const { return static_cast<int>(this->lieuxDecouverts.size()); }

void EtatPartie::afficherLieux() const {
    Console::separateur();
    if (this->lieuxDecouverts.empty()) {
        Console::ecrire("Aucun lieu découvert pour l'instant.");
        Console::separateur();
        return;
    }
    Console::ecrire("LIEUX DÉCOUVERTS (" + to_string(this->lieuxDecouverts.size()) + ")");
    for (size_t i = 0; i < this->lieuxDecouverts.size(); i++) {
        string ligne = "  " + to_string(i + 1) + ". " + this->lieuxDecouverts[i]->nom;
        if (this->lieuxDecouverts[i] == this->lieuActuel) ligne += "   <- vous êtes ici";
        Console::ecrire(ligne);
    }
    Console::ecrire("  0. Revenir à la question");
    Console::ecrire("Quel plan voulez-vous voir ?");
    int numero = Console::lireEntier(0, static_cast<int>(this->lieuxDecouverts.size()));
    if (numero > 0) this->lieuxDecouverts[numero - 1]->afficherPlan();
    Console::separateur();
}

void EtatPartie::incarner(const string& nom) { this->personnageActuel = nom; }

void EtatPartie::afficherRelationsActuelles() const {
    if (this->personnageActuel.empty()) {
        this->afficherRelations();
        return;
    }
    Console::separateur();
    Console::ecrire("RELATIONS DE " + this->personnageActuel + " (de -5 = hostile à +5 = confiance totale)");
    this->afficherRelationsDe(this->personnageActuel);
    Console::separateur();
}

string EtatPartie::avisDesAutres(const string& nom) const {
    string texte = "";
    for (const Relation& r : this->relations) {
        if (r.personnageA != nom && r.personnageB != nom) continue;
        string autre = (r.personnageA == nom) ? r.personnageB : r.personnageA;
        string signe = (r.valeur > 0) ? "+" : "";
        if (!texte.empty()) texte += ", ";
        texte += autre + " " + signe + to_string(r.valeur);
    }
    return texte;
}
