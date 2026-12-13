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
        // Tant que l'octet est identique et que le compteur reste dans
        // l'intervalle 1-255, on ajoute cet octet à la même suite.
        if (donnees[i] == symbole_courant && compteur < MAX_COMPTEUR) {
            ++compteur;
        } else {
            // Le compteur vaut déjà 255 ou le symbole change : écrire la
            // paire courante avant de démarrer une nouvelle série.
            sortie.push_back(compteur);
            sortie.push_back(symbole_courant);

            symbole_courant = donnees[i];
            compteur = 1;
        }
    }

    // Écrire la dernière suite, qui n'a pas forcément été suivie d'un octet
    // différent déclenchant son écriture dans la boucle.
    sortie.push_back(compteur);
    sortie.push_back(symbole_courant);
    return sortie;
}

vector<uint8_t> rle_decoder(const vector<uint8_t>& compresse) {
    // Chaque paire RLE est composée de (compteur, symbole). Une taille
    // impaire signifie donc qu'un compteur ou un symbole est incomplet.
    if (compresse.size() % 2 != 0) {
        throw invalid_argument("Flux RLE invalide : nombre d'octets impair.");
    }

    vector<uint8_t> sortie;
    for (size_t i = 0; i < compresse.size(); i += 2) {
        uint8_t compteur = compresse[i];
        uint8_t symbole = compresse[i + 1];

        // Un flux valide produit des séries de 1 à 255 octets. Le compteur
        // 0 ne peut pas avoir été produit par l'encodeur.
        if (compteur == 0) {
            throw invalid_argument("Flux RLE invalide : compteur nul.");
        }

        // Insérer le symbole à la fin des données reconstruites x le compteur.
        sortie.insert(sortie.end(), compteur, symbole);
    }
    return sortie;
}