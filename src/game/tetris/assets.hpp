#ifndef ASSETS_HPP
#define ASSETS_HPP
#include <array>

#define ELEMENT_VERTICAL_WIDTH 2
#define ELEMENT_VERTICAL_HEIGHT 3 
#define ELEMENT_HORIZONTAL_WIDTH 3
#define ELEMENT_HORIZONTAL_HEIGHT 2

// inline const std::array<uint8_t,5> shapes
// {
//     // {1, 1, 0, 1, 0, 1, 1, 0},
//     // {0, 0, 1, 1, 1, 1, 1, 0},
//     // {0, 1, 0, 1, 1, 1, 0, 0},
//     // {0, 1, 0, 1, 0, 1, 1, 0},
//     // {0, 1, 1, 1, 1, 0, 1, 0}
//     0xD6,
//     0x3E,
//     0x5C,
//     0x56,
//     0x7A
// };

inline const std::array<uint16_t,5> shapes
{
    // {1100010001000000}
    // {1100011000000000}
    // {0100111000000000}
    // {1000100010001000}
    // {1100001100000000}
    0xC440,
    0xCC00,
    0x4E00,
    0x8888,
    0xC600
};

#endif // ASSETS_HPP