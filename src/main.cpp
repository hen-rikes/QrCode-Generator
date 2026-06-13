#include <iostream>
#include <bitset>
#include <cmath>
#include <vector>
#include <map>
#include <cassert>
//#include "../include/raylib.h"

    //int width = 1280, height = 720;
    //SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    //InitWindow(width, height, "Matrix");


    //SetTargetFPS(60);
    //while(!WindowShouldClose()) {
    //    width = GetRenderWidth();
    //    height = GetRenderHeight();


    //    BeginDrawing();
    //    ClearBackground(BLACK);

    //    EndDrawing();
    //}

#define PRINT(x) std::cout << x << '\n';
typedef unsigned int u_int;

template<typename T>
void clamp(T& value, T min, T max) {
    value = value < min ? min : value > max ? max : value;
}

struct Term {
    int alpha; 
    int coefficient;
    int x_expo;

    Term (int p_alfa, int p_coefficient, int p_x_expo)
        : alpha(p_alfa), coefficient(p_coefficient), x_expo(p_x_expo) {}

    Term operator/(Term& term) {
        return { 0, this->coefficient / term.coefficient, this->x_expo - term.x_expo };
    }
    // Normal 
    //Term operator*(Term& term) {
    //    return { 0, this->coefficient * term.coefficient, this->x_expo + term.x_expo };
    //}

    // GF
    Term operator*(Term& term) {
        return { (this->alpha + term.alpha) % 255, this->coefficient, this->x_expo };
    }
    Term operator+(Term& term) {
        return { 0, this->coefficient + term.coefficient, this->x_expo };
    }
    Term operator-(Term& term) {
        return { 0, this->coefficient - term.coefficient, this->x_expo };
    }
    Term operator^(Term& term) {
        std::bitset<32> bit_representation = this->coefficient ^ term.coefficient;
        return { this->alpha, (int)bit_representation.to_ulong(), this->x_expo };
    }

    void to_alfa() {
        size_t anti_log_table[256] = {
            0, 1, 25, 2, 50, 26, 198, 3, 223, 
            51, 238, 27, 104, 199, 75, 4, 100,
            224, 14, 52, 141, 239, 129, 28, 193,
            105, 248, 200, 8, 76, 113, 5, 138,
            101, 47, 225, 36, 15, 33, 53, 147, 
            142, 218, 240, 18, 130, 69, 29,
            181, 194, 125, 106, 39, 249, 185, 
            201, 154, 9, 120, 77, 228, 114, 
            166, 6, 191, 139, 98, 102, 221, 
            48, 253, 226, 152, 37, 179, 16, 
            145, 34, 136, 54, 208, 148, 206, 
            143, 150, 219, 189, 241, 210, 19, 
            92, 131, 56, 70, 64, 30, 66, 
            182, 163, 195, 72, 126, 110, 
            107, 58, 40, 84, 250, 133, 
            186, 61, 202, 94, 155, 159, 10, 
            21, 121, 43, 78, 212, 229, 172, 
            115, 243, 167, 87, 7, 112, 192, 
            247, 140, 128, 99, 13, 103, 74,
            222, 237, 49, 197, 254, 24, 227, 
            165, 153, 119, 38, 184, 180, 124, 
            17, 68, 146, 217, 35, 32, 137, 
            46, 55, 63, 209, 91, 149, 188, 
            207, 205, 144, 135, 151, 178, 220, 
            252, 190, 97, 242, 86, 211, 171, 
            20, 42, 93, 158, 132, 60, 57, 
            83, 71, 109, 65, 162, 31, 45, 
            67, 216, 183, 123, 164, 118, 196, 
            23, 73, 236, 127, 12, 111, 246, 
            108, 161, 59, 82, 41, 157, 85, 
            170, 251, 96, 134, 177, 187, 204, 
            62, 90, 203, 89, 95, 176, 156, 
            169, 160, 81, 11, 245, 22, 235, 
            122, 117, 44, 215, 79, 174, 213, 
            233, 230, 231, 173, 232, 116, 214, 
            244, 234, 168, 80, 88, 175
        };
        this->alpha = anti_log_table[this->coefficient - 1]; // NOTE: the anti log table starts at 1. 
    }

    void to_number() {
        size_t log_table[256] = { 
            1, 2, 4, 8, 16, 32, 64, 128, 29, 58, 116, 232, 205, 135, 19, 38, 76, 152, 
            45, 90, 180, 117, 234, 201, 143, 3, 6, 12, 24, 48, 96, 192, 157, 39, 78, 156, 
            37, 74, 148, 53, 106, 212, 181, 119, 238, 193, 159, 35, 70, 140, 5, 10, 20, 40, 80, 
            160, 93, 186, 105, 210, 185, 111, 222, 161, 95, 190, 97, 194, 153, 47, 94, 188, 101, 
            202, 137, 15, 30, 60, 120, 240, 253, 231, 211, 187, 107, 214, 177, 127, 254, 225, 223, 
            163, 91, 182, 113, 226, 217, 175, 67, 134, 17, 34, 68, 136, 13, 26, 52, 104, 208, 189, 103, 
            206, 129, 31, 62, 124, 248, 237, 199, 147, 59, 118, 236, 197, 151, 51, 102, 204, 133, 23, 46, 92, 
            184, 109, 218, 169, 79, 158, 33, 66, 132, 21, 42, 84, 168, 77, 154, 41, 82, 164, 85, 170, 73, 146, 57, 
            114, 228, 213, 183, 115, 230, 209, 191, 99, 198, 145, 63, 126, 252, 229, 215, 179, 123, 246, 241, 255, 227, 
            219, 171, 75, 150, 49, 98, 196, 149, 55, 110, 220, 165, 87, 174, 65, 130, 25, 50, 100, 200, 141, 7, 14, 28, 56, 
            112, 224, 221, 167, 83, 166, 81, 162, 89, 178, 121, 242, 249, 239, 195, 155, 43, 86, 172, 69, 138, 9, 18, 36, 72, 144, 
            61, 122, 244, 245, 247, 243, 251, 235, 203, 139, 11, 22, 44, 88, 176, 125, 250, 233, 207, 131, 27, 54, 108, 216, 173, 71, 142, 1 };
        this->coefficient = log_table[this->alpha];
    }

    void print() {
        printf("a^%d * %dx^%d\n", this->alpha, this->coefficient, this->x_expo);
    }
};

std::vector<Term> long_division(std::vector<Term> divisor, std::vector<Term> dividend) {
    std::vector<Term> result{};
    Term* temp_result = dividend.data();
    
    Term quocient = dividend[0] / divisor[0];
    temp_result[0] = quocient;
    result.emplace_back(quocient);

    const size_t num_of_steps = quocient.x_expo;
    for (size_t step = 0; step < num_of_steps; step++) {
        // Multiply && Subtract
        for (size_t i = 1; i < divisor.size(); i++) {
            Term step1_mul = temp_result[step] * divisor[i];
            Term step2_sub = temp_result[step+i] - step1_mul;
            temp_result[step+i] = step2_sub;
        }

        if (step == num_of_steps) break;
        // Divide
        temp_result[step+1] = temp_result[step+1] / divisor[0];
        result.emplace_back(temp_result[step+1]);
    }

    return result;
}

std::vector<int> long_division_GF(std::vector<Term> divisor, std::vector<Term> dividend, int num_of_EC_words) {
    std::vector<int> result{};

    std::vector<Term> message_polynomial = dividend;
    for (size_t i = 0; i < message_polynomial.size(); i++) message_polynomial[i].x_expo += num_of_EC_words;

    std::vector<Term> generator_polynomial = divisor;
    for (size_t i = 0; i < generator_polynomial.size(); i++) generator_polynomial[i].x_expo += dividend[0].x_expo;

    const size_t num_of_steps = dividend.size();
    for (size_t step = 0; step < num_of_steps; step++) {
        // Multiply
        message_polynomial[0].to_alfa();
        for (size_t i = 0; i < divisor.size(); i++) {
            generator_polynomial[i] = divisor[i] * message_polynomial[0];
            generator_polynomial[i].to_number();

            // NOTE: REMOVE!
            //if (step == num_of_steps-1) printf("%dx^%d + ", generator_polynomial[i].coefficient, generator_polynomial[i].x_expo);
        }

        // XOR
        for (size_t i = 0; i < message_polynomial.size() + (message_polynomial.size() - generator_polynomial.size()); i++) {
            Term blank = { 0, 0, message_polynomial[i].x_expo };

            if (message_polynomial.size() >= divisor.size()) {
                message_polynomial[i] = message_polynomial[i] ^ ((i < generator_polynomial.size()) ? generator_polynomial[i] : blank);
                continue;
            } 

            message_polynomial.emplace_back((message_polynomial[i] ^ ((i < generator_polynomial.size()) ? generator_polynomial[i] : blank)));
        }

        message_polynomial.erase(message_polynomial.begin());
    }

    // NOTE: REMOVE!
    //PRINT("Result!");

    for (size_t i = 0; i < message_polynomial.size(); i++) {
        //message_polynomial[i].print();
        result.emplace_back(message_polynomial[i].coefficient);
    }
    return result;
}

std::vector<int> new_long_division_GF(std::vector<Term> divisor, std::vector<Term> dividend, int num_of_EC_words) {
    std::vector<int> result{};
    std::vector<Term> message_polynomial = dividend;

    // Pad the message polynomial with zero-coefficient terms
    int current_expo = message_polynomial.empty() ? 0 : message_polynomial.back().x_expo - 1;
    for (int i = 0; i < num_of_EC_words; i++) {
        message_polynomial.push_back(Term(0, 0, current_expo - i));
    }

    const size_t num_of_steps = dividend.size();
    for (size_t step = 0; step < num_of_steps; step++) {
        
        // CRITICAL: Prevent array out-of-bounds in to_alfa() by skipping 0
        if (message_polynomial[0].coefficient != 0) {
            message_polynomial[0].to_alfa();

            for (size_t i = 0; i < divisor.size(); i++) {
                // Multiply using the untouched divisor template
                Term multiplied = divisor[i] * message_polynomial[0];
                multiplied.to_number();

                // XOR directly into the existing message array
                message_polynomial[i] = message_polynomial[i] ^ multiplied;
            }
        }
        
        // Shift the polynomial left
        message_polynomial.erase(message_polynomial.begin());
    }

    // Extract the final Reed-Solomon codewords
    for (size_t i = 0; i < (size_t)num_of_EC_words; i++) {
        result.push_back(message_polynomial[i].coefficient);
    }

    return result;
}

int main() {

    size_t qrcodeversion = 29;
    std::string code_map[qrcodeversion] = {
        "111111100            01111111",
        "100000100            01000001",
        "101110101            01011101",
        "101110100            01011101",
        "101110100            01011101",
        "100000100            01000001",
        "11111110101010101010101111111",
        "000000001            00000000",
        "111011111            11000100",
        "      0                      ",
        "      1                      ",
        "      0                      ",
        "      1                      ",
        "      0                      ",
        "      1                      ",
        "      0                      ",
        "      1                      ",
        "      0                      ",
        "      1                      ",
        "      0                      ",
        "      1             11111    ",
        "000000001           10001    ",
        "111111101           10101    ",
        "100000101           10001    ",
        "101110101           11111    ",
        "101110100                    ",
        "101110101                    ",
        "100000101                    ",
        "111111101                    ",
    };
    //std::string code_map[qrcodeversion] = {
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //    "                             ",
    //};

    std::string mode   = "0100"; // Binary

    std::string input  = "subscribe";
    std::string data_string{};

    data_string.insert(0, mode);

    std::bitset<8> ch_count_b = input.size();
    data_string += ch_count_b.to_string();

    for (size_t i = 0; i < input.size(); i++) {
        std::bitset<8> ch_b = input[i];
        data_string += ch_b.to_string();
    }

    size_t padding_size = 440 - data_string.size(); // NOTE: 440 is the max number of bits for version 3.
    clamp<size_t>(padding_size, 0, 4);
    for (size_t i = 0; i < padding_size; i++) {
        data_string += "0";
    }

    std::string padding_string = "1110110000010001"; // NOTE: Default value.
    for (size_t i = 0; data_string.size() < 440; i++) {  // TODO: check if the edge case can really happen.
        data_string += padding_string[i % padding_string.size()];
    }

    // Printing Data String
    PRINT("Data String:")
    for (size_t i = 0; i < data_string.size(); i++) {
        if (i % 8 == 0 && i != 0) printf(" ");
        if (i % 40 == 0 && i != 0) printf("\n");
        printf("%c", data_string[i]);
    }
    printf("\n\n");

    
    PRINT("Code Words + Padding:")
    std::vector<Term> code_words{};
    size_t num_of_codewords = data_string.size()/8;
    for (size_t i = 0; i < data_string.size(); i+=8) { 
        num_of_codewords--;
        std::bitset<8> bits { data_string.substr(i, 8) };
        printf("%d ", (int)bits.to_ulong());
        code_words.emplace_back(Term{0, (int)bits.to_ulong(), (int)(num_of_codewords)});
    }
    printf("\n");

    std::vector<Term> generator_polynomial = { { 0, 1, 15 }, { 8, 1, 14 }, { 183, 1, 13 }, { 61, 1, 12 }, { 91, 1, 11 }, { 202, 1, 10 }, { 37, 1, 9 }, { 51, 1, 8 }, { 58, 1, 7 }, { 58, 1, 6 }, { 237, 1, 5 }, { 140, 1, 4 }, { 124, 1, 3 }, { 5, 1, 2 }, { 99, 1, 1 }, { 105, 1, 0 } };

    std::vector<int> EC_codewords = long_division_GF(generator_polynomial, code_words, 15);
    //std::vector<int> EC_codewords = new_long_division_GF(generator_polynomial, code_words, 15);

    PRINT("\nEC Code Words:")
    std::string ec_codewords_string{};
    for (auto& ec : EC_codewords) {
        std::bitset<8> bit = ec;
        printf("%d ", ec);
        ec_codewords_string += bit.to_string();
    }
    printf("\n");

    data_string += ec_codewords_string;

    for (size_t i = 0; i < 7; i++) { // NOTE: there are 7 bits that need's to be pad.
        data_string += '0';
    }

    PRINT("\n----------------------------------------");
    PRINT("\nEC Code Words:")
    for (size_t i = 0; i < ec_codewords_string.size(); i++) {
        if (i % 8 == 0 && i != 0) printf(" ");
        if (i % 40 == 0 && i != 0) printf("\n");
        printf("%c", ec_codewords_string[i]);
    }
    printf("\n\n");

    int row = 1;
    int col = 1;
    int index = 0;
    int direction = 1;
    int num_of_bits = (int)data_string.size() + 7;
    //int num_of_bits = (int)data_string.size() + std::stoi(argv[1]);
    // NOTE: 15 bytes if for the error correction, we multiply it by 8 bc to obtain the amount of bits
    // NOTE: 7 is the number of bits letf out(remaining), just pad with if zeros.

    // ------
    //for (size_t i = 0; i < (size_t)num_of_bits; i++) {
        //data_string[i] = '1';
    //}
    // ------

    //while (num_of_bits > 0) {

    //int num_of_bits = std::stoi(argv[1]);
    //while (num_of_bits > 0) {
    std::cout << "num_of_bits: " << num_of_bits << '\n';
    //int id = 385;
    int id = 88;
    while (num_of_bits > 0) {
        if (col > (int)qrcodeversion || col < 1) {
            direction *= -1;
            row += 2;
        }
        clamp(col, 1, 29);

        //std::cout << "c: " << col << ", " << "r: " << row << '\n';
        //std::cout << "n_c: " << qrcodeversion-col << ", " << "n_r: " << qrcodeversion-row << '\n';
        //printf("n: %d, c: %d, r: %d, n_c: %d, n_r: %d\n", num_of_bits, col, row, (int)(qrcodeversion)-col, (int)(qrcodeversion)-row);
        char& current_pixel = code_map[qrcodeversion-col][qrcodeversion-row];
        if (current_pixel == ' ') {
            // Mask
            if ((((qrcodeversion-row) + (qrcodeversion-col)) % 2) == 0) {
                int bit_flip = !(data_string[index] - '0');
                current_pixel = (char)(bit_flip + '0');
            } else {
                current_pixel = data_string[index];
            }

            // UnMask
            //current_pixel = data_string[index];

            num_of_bits--;
            if (num_of_bits <= 0) {
                break;
            }
            index++;
        }

        char& next_pixel = code_map[qrcodeversion-col][qrcodeversion - (row + 1)];
        if (next_pixel == ' ') {
            // Mask
            if ((((qrcodeversion-(row+1)) + (qrcodeversion-col)) % 2) == 0) {
                int bit_flip = !(data_string[index] - '0');
                next_pixel = (char)(bit_flip + '0');
            } else {
                next_pixel = data_string[index];
            }

            // UnMask
            //next_pixel = data_string[index];

            num_of_bits--;
            if (num_of_bits <= 0) {
                break;
            }
            index++;
        }

        if (row == 23) row++; // NOTE: idk mate, it's late.
        col += direction;

        id--;
    }

#if 1 
    for (auto& ch : code_map) {
        for (auto& chh : ch) {
            if (chh == '0') {
                printf("\033[1;37;47m%c\033[m", chh);
                //printf("\033[1;37;47m \033[m");
            } else if (chh == '1') {
                printf("\033[1;34;44m%c\033[m", chh);
                //printf("\033[1;34;44m \033[m");
            } else printf("\033[1;37;47m0\033[m");
        }
        printf("\n");
    }
#else
    for (auto& ch : code_map) {
        for (auto& chh : ch) {
            printf("%c", chh);
        }
        printf("\n");
    }
#endif
    return 0;
}


// OLD
//    while (id > 0) {
//        if (col >= (int)qrcodeversion) {
//            direction *= -1;
//            row += 2;
//        }
//        else if (col <= 1 && index > 0) {
//            direction *= -1;
//            row += 2;
//        }
//
//        //std::cout << "c: " << col << ", " << "r: " << row << '\n';
//        //std::cout << "n_c: " << qrcodeversion-col << ", " << "n_r: " << qrcodeversion-row << '\n';
//        //printf("n: %d, c: %d, n_c: %d, r: %d, n_r: %d\n", num_of_bits, col, (int)(qrcodeversion)-col , row, (int)(qrcodeversion)-row);
//        char& current_pixel = code_map[qrcodeversion-col][qrcodeversion-row];
//        if (current_pixel == ' ') {
//            // Mask
//            //if ((((qrcodeversion-row) + (qrcodeversion-col)) % 2) == 0) {
//            //    int bit_flip = !(data_string[index] - '0');
//            //    current_pixel = (char)(bit_flip + '0');
//            //} else {
//            //    current_pixel = data_string[index];
//            //}
//
//            // UnMask
//            current_pixel = data_string[index];
//
//            //current_pixel = '1';
//
//            num_of_bits--;
//            if (num_of_bits <= 0) {
//                break;
//            }
//            index++;
//        }
//
//        char& next_pixel = code_map[qrcodeversion-col][qrcodeversion - (row + 1)];
//        if (next_pixel == ' ') {
//            // Mask
//            //if ((((qrcodeversion-(row+1)) + (qrcodeversion-col)) % 2) == 0) {
//            //    int bit_flip = !(data_string[index] - '0');
//            //    next_pixel = (char)(bit_flip + '0');
//            //} else {
//            //    next_pixel = data_string[index];
//            //}
//
//            // UnMask
//            next_pixel = data_string[index];
//
//            //next_pixel = '1';
//
//            num_of_bits--;
//            if (num_of_bits <= 0) {
//                break;
//            }
//            index++;
//        }
//
//        if (row == 23) row++; // NOTE: idk mate, it's late.
//        col += direction;
//
//        id--;
//    }
