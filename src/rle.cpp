#include "rle.hpp"

#include <stdexcept>

using namespace std;

vector<uint8_t> rle_encoder(const vector<uint8_t>& donnees) {
    vector<uint8_t> sortie;
    if (donnees.empty()) {
        return sortie;
    }

    uint8_t symbole_courant = donnees[0];
    uint8_t compteur = 1;

    for (size_t i = 1; i < donnees.size(); ++i) {
        // TODO : Exercice 1A : incrémenter compteur ou émettre la paire.
    }

    // TODO : Exercice 1A : écrire la dernière paire en fin de flux.
    return sortie;
}

vector<uint8_t> rle_decoder(const vector<uint8_t>& compresse) {
    // TODO : Exercice 1B : vérifier que la taille est paire.

    vector<uint8_t> sortie;
    for (size_t i = 0; i < compresse.size(); i += 2) {
        uint8_t compteur = compresse[i];
        uint8_t symbole = compresse[i + 1];
        // TODO : Exercice 1B : insérer compteur fois symbole dans sortie.
    }
    return sortie;
}
