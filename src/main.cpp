#include "rle.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

vector<uint8_t> lire_fichier(const string& chemin) {
    ifstream fichier(chemin, ios::binary | ios::ate);
    if (!fichier) {
        throw runtime_error("Impossible d'ouvrir le fichier en lecture : " + chemin);
    }

    streamsize taille = fichier.tellg();
    fichier.seekg(0, ios::beg);

    vector<uint8_t> donnees(static_cast<size_t>(taille));
    // TODO : Exercice 2.1 : lire taille octets dans donnees.data().
    return donnees;
}

void ecrire_fichier(const string& chemin,
                    const vector<uint8_t>& donnees) {
    // TODO : Exercice 2.1 : ouvrir en écriture binaire et écrire donnees.
}

bool executer_tests() {
    bool ok = true;

    const vector<uint8_t> vide;
    ok = ok && rle_encoder(vide).empty();

    ok = ok && rle_decoder({}).empty();

    const vector<uint8_t> simple = {'A', 'A', 'A', 'B', 'C', 'C'};
    const vector<uint8_t> attendu = {3, 'A', 1, 'B', 2, 'C'};
    ok = ok && rle_encoder(simple) == attendu;
    ok = ok && rle_decoder(attendu) == simple;

    vector<uint8_t> trois_cents(300, 'A');
    const auto compresse_long = rle_encoder(trois_cents);
    ok = ok && compresse_long == vector<uint8_t>{255, 'A', 45, 'A'};
    ok = ok && rle_decoder(compresse_long) == trois_cents;

    bool exception_levee = false;
    try {
        rle_decoder({42});
    } catch (const invalid_argument&) {
        exception_levee = true;
    }
    ok = ok && exception_levee;

    return ok;
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        if (!executer_tests()) {
            cout << "Tests unitaires RLE : ECHEC\n";
        } else {
            cout << "Tests unitaires RLE : OK\n";
        }
        cout << "Usage : ./build/rle_tool <c|d> <entree> <sortie>\n";
        cout << "  c : compresser le fichier <entree> et écrire le résultat dans <sortie>\n";
        cout << "  d : décompresser le fichier <entree> et écrire le résultat dans <sortie>\n";
        cout << "  Sans argument : exécuter les tests unitaires\n";

        cout << "Exemples :\n";
        cout << "  ./build/rle_tool c fichier.txt fichier.rle\n";
        cout << "  ./build/rle_tool d fichier.rle fichier.txt\n";
        return executer_tests() ? 0 : 1;
    }

    if (argc != 4) {
        cerr << "Usage : " << argv[0] << " <c|d> <entree> <sortie>\n";
        return 1;
    }

    try {
        const string mode = argv[1];
        const string entree = argv[2];
        const string sortie = argv[3];

        auto octets = lire_fichier(entree);
        vector<uint8_t> resultat;

        // TODO : Exercice 2.2 : appeler rle_encoder pour c ou rle_decoder pour d.

        ecrire_fichier(sortie, resultat);
        return 0;
    } catch (const exception& erreur) {
        cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
