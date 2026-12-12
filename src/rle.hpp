#ifndef RLE_HPP
#define RLE_HPP

#include <cstdint>
#include <vector>

using namespace std;

constexpr uint8_t MAX_COMPTEUR = 255;

vector<uint8_t> rle_encoder(const vector<uint8_t>& donnees);
vector<uint8_t> rle_decoder(const vector<uint8_t>& compresse);

#endif
