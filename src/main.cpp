#include <iostream>
#include <bitset>
#include <cmath>
#include <vector>
#include <algorithm>
#include <cctype>

template<typename T>
void clamp(T& value, T min, T max) {
    value = value < min ? min : value > max ? max : value;
}

struct Term {
    int alpha; 
    int coefficient;
};

Term operator/(Term& l_term, Term& r_term) {
    return { 0, l_term.coefficient / r_term.coefficient };
}

Term operator*(Term& l_term, Term& r_term) {
    return { (l_term.alpha + r_term.alpha) % 255, l_term.coefficient };
}

Term operator^(Term& l_term, Term& r_term) {
    std::bitset<32> bit_representation = l_term.coefficient ^ r_term.coefficient;
    return { l_term.alpha, (int)bit_representation.to_ulong() };
}

void gf_to_alfa(Term& term) {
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

    term.alpha = anti_log_table[term.coefficient - 1]; // NOTE: the anti log table starts at 1. 
}

void gf_to_number(Term& term) {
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

    term.coefficient = log_table[term.alpha];
}

std::vector<int> long_division_GF(std::vector<Term> divisor, std::vector<Term> dividend) {
    std::vector<int> result{};
    std::vector<Term> message_polynomial = dividend;
    std::vector<Term> generator_polynomial = divisor;

    const size_t num_of_steps = dividend.size();
    for (size_t step = 0; step < num_of_steps; step++) {
        // Multiply
        gf_to_alfa(message_polynomial[0]);

        for (size_t i = 0; i < divisor.size(); i++) {
            generator_polynomial[i] = divisor[i] * message_polynomial[0];
            gf_to_number(generator_polynomial[i]);
        }

        // XOR
        for (size_t i = 0; i < message_polynomial.size() + (message_polynomial.size() - generator_polynomial.size()); i++) {
            Term blank = { 0, 0 };

            if (message_polynomial.size() >= divisor.size()) {
                message_polynomial[i] = message_polynomial[i] ^ ((i < generator_polynomial.size()) ? generator_polynomial[i] : blank);
                continue;
            } 

            message_polynomial.emplace_back((message_polynomial[i] ^ ((i < generator_polynomial.size()) ? generator_polynomial[i] : blank)));
        }

        message_polynomial.erase(message_polynomial.begin());
    }

    for (size_t i = 0; i < message_polynomial.size(); i++) result.emplace_back(message_polynomial[i].coefficient);

    return result;
}

void print_qr_code(std::string *code_map) {
    size_t code_map_size = code_map->size();
    for (size_t i = 0; i < code_map_size+2; i++) {
        for (size_t j = 0; j < code_map_size+2; j++) {
            if (i == 0 || j == 0) {
                printf("\033[1;37;47m \033[m");
            } else if (i == code_map_size+1 || j == code_map_size+1) {
                printf("\033[1;37;47m \033[m");
            } else {
                const char& current_char = code_map[i-1][j-1];
                if (current_char == '0') {
                    printf("\033[1;37;47m \033[m");
                } else if (current_char == '1') {
                    printf("\033[1;34;44m \033[m");
                } else printf("\033[1;37;47m \033[m");
            }
        }
        std::cout << '\n';
    }
}

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

void save_qr_code(std::string *code_map, const size_t& qrcodeversion, std::string file_name) {
    size_t scale = 10;
    size_t width  = qrcodeversion * scale + scale * 2;
    size_t height = qrcodeversion * scale + scale * 2;
    
    // OPTIMIZATION: QR codes only need 1 channel (Grayscale). 
    // This reduces RAM usage from 288,000 bytes to 96,000 bytes.
    size_t channels = 1; 
    size_t total_pixel_data_size = width * height * channels;

    std::vector<uint8_t> pixel_data;
    pixel_data.reserve(total_pixel_data_size);

    for (size_t y = 0; y < height; y++) { 
        for (size_t x = 0; x < width; x++) { 
            size_t qr_col = x / scale;
            size_t qr_row = y / scale;

            // Padding area
            if ((qr_col < 1) || (qr_col > qrcodeversion) || (qr_row < 1) || (qr_row > qrcodeversion)) {
                pixel_data.emplace_back(255); // White
                continue;
            }

            size_t map_x = qr_col - 1;
            size_t map_y = qr_row - 1;
            
            char current_pixel = ' ';
            if (map_x < code_map[map_y].length()) {
                current_pixel = code_map[map_y][map_x];
            }

            // Write 1 single byte per pixel instead of 3
            if ((current_pixel == '0') || (current_pixel == ' ')) {
                pixel_data.emplace_back(255); // White
            } else {
                pixel_data.emplace_back(0);   // Black
            }
        }
    }

    // Pass 0 for stride to let STB calculate it automatically
    int success = stbi_write_png(file_name.c_str(), width, height, channels, pixel_data.data(), 0);

    if (success) {
        printf("[INFO] File \"%s\" saved successfully!\n", file_name.c_str());
    } else {
        printf("[INFO] Failed to save file \"%s\"!\n", file_name.c_str());
    }
}

//void save_qr_code(std::string *code_map, const size_t& qrcodeversion, std::string file_name) {
//    size_t scale = 10;
//    size_t width  = qrcodeversion * scale + scale*2;
//    size_t height = qrcodeversion * scale + scale*2;
//    size_t channels = 3;
//    size_t total_pixel_data_size = width * height;
//
//    std::vector<uint8_t> pixel_data{};
//    pixel_data.reserve(total_pixel_data_size);
//
//    for (size_t y = 0; y < height; y++) { 
//        for (size_t x = 0; x < width + scale; x++) { 
//            uint8_t pixel[3] = {};
//
//            size_t row = x / scale;
//            size_t col = y / scale;
//
//            if ((row < 1) || (row > qrcodeversion) || (col < 1) || (col > qrcodeversion)) {
//                for (size_t i = 0; i < (size_t)channels; i++) {
//                    pixel[i] = 255;
//                    pixel_data.emplace_back(pixel[i]);
//                }
//
//                continue;
//            }
//
//            size_t new_row = row - 1 >= qrcodeversion ? qrcodeversion - 1 : row - 1;
//            size_t new_col = col - 1 >= qrcodeversion ? qrcodeversion - 1 : col - 1;
//            const char& current_pixel = code_map[new_col][new_row];
//
//            if ((current_pixel == '0') || (current_pixel == ' ')) for (size_t i = 0; i < (size_t)channels; i++) pixel[i] = 255;
//            else for (size_t i = 0; i < (size_t)channels; i++) pixel[i] = 0;
//
//            for (size_t i = 0; i < (size_t)channels; i++) pixel_data.emplace_back(pixel[i]);
//        }
//    }
//
//    const char* file_path = file_name.c_str();
//    int success = stbi_write_png(file_path, width, height, channels, pixel_data.data(), (width + scale) * channels);
//
//    if (success) {
//        printf("[INFO] File \"%s\" saved successfully!\n", file_path);
//    } else {
//        printf("[INFO] Failed to save file \"%s\"!\n", file_path);
//    }
//
//}

#define USAGE() { \
    do { \
        std::cout << "Usage: \n"; \
    } while(false); \
}

// TODO: Flags.
//-i input
//-o output
//-format/f img+term
//-ec_level 
//-img_size 
//-custom_color
//-list_colors Maybe add that.

//bool is_file_extension_valid(const) {
//
//}

inline bool is_flag(std::string flag) {
    if (flag == "-i"     ||
        flag == "-o"     ||
        flag == "-f"     ||
        flag == "-e"     ||
        flag == "-isize" ||
        flag == "-color" ||
        flag == "-lscolors") return true;
    return false;
}

#define USAGE_AND_EXIT() do { USAGE(); exit(1); } while(false)

void treat_special_chars(std::string& file_name) {
    if (file_name == "") return;

    std::transform(file_name.begin(), file_name.end(), file_name.begin(), [](unsigned char c){
        if (!std::isalnum(c)) return (unsigned char)'_';
        return (unsigned char)std::tolower(c);
    });
}


int main(int argc, char **argv) {
    if (argc <= 1)         USAGE_AND_EXIT();
    if (!is_flag(argv[1])) USAGE_AND_EXIT();
    if ((argc-1) % 2 != 0) USAGE_AND_EXIT();

    std::string input = "";
    std::string file_name = "";

    bool output_image = false;
    bool output_term  = true;

    size_t flags_index = 1;
    while (flags_index < (size_t)argc) {
        std::string flag = argv[flags_index];
        std::string parameter = argv[flags_index+1];
        if (is_flag(parameter)) { USAGE(); exit(1); };

        if (flag == "-i") { 
            input = parameter;
            if (input.length() > 53) {
                std::cout << "[ERROR] Maximum number of bytes for Version 3 ECL-L exceed! 53 bytes is the maximum allowed.\n";
                exit(1);
            }

            flags_index += 2;
        } else if (flag == "-o") { 
            file_name = parameter;
            if (file_name.find(".png", file_name.size()-4) != std::string::npos) {
                std::string file_name_without_extension = file_name.substr(0, file_name.size()-4);
                file_name = file_name_without_extension;
            }

            treat_special_chars(file_name);
            file_name += ".png";

            flags_index += 2;
        } else if (flag == "-f") { 
            size_t separator_index = parameter.find('+');
            std::string left  = "";
            std::string right = "";

            bool is_separator = separator_index != std::string::npos;
            if (!is_separator) {
                left = parameter;
            } else if (separator_index+1 == parameter.size()) {
                left = parameter.substr(0, separator_index);
            } else {
                left  = parameter.substr(0, separator_index);
                right = parameter.substr(separator_index+1, parameter.size());
            }

            bool is_term = left == "term" || right == "term";
            bool is_img  = left == "img" || right == "img";


            if (is_separator) {
                output_term  = true;
                output_image = true;
            } else {
                if (is_term) {
                    output_term  = true;
                    output_image = false;
                    //break;
                } 
                else if (is_img) {
                    output_image = true;
                    output_term  = false;
                    //break;
                }
            }

            flags_index += 2;
        } else if (flag == "-e") { 
            std::cout << "[TODO] Add flag: 'e_level'\n"; 
            exit(1);
            flags_index += 2;
        } else if (flag == "-isize") { 
            std::cout << "[TODO] Add flag: 'img size'\n"; 
            exit(1);
            flags_index += 2;
        } else if (flag == "-color") { 
            std::cout << "[TODO] Add flag: 'color'\n"; 
            exit(1);
            flags_index += 2;
        } else if (flag == "-lscolors") { 
            std::cout << "[TODO] Add flag: 'lscolors'\n";
            exit(1);
            flags_index += 2;
        }
    }

    if (file_name == "") {
        file_name = input;
        treat_special_chars(file_name);
        file_name += ".png";
    }

    std::string mode = "0100"; // Binary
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

    std::vector<Term> code_words{};
    size_t num_of_codewords = data_string.size()/8;
    for (size_t i = 0; i < data_string.size(); i+=8) { 
        num_of_codewords--;
        std::bitset<8> bits { data_string.substr(i, 8) };
        code_words.emplace_back(Term{0, (int)bits.to_ulong()});
    }

    std::vector<Term> generator_polynomial = { { 0, 1 }, { 8, 1 }, { 183, 1 }, { 61, 1 }, { 91, 1 }, { 202, 1 }, { 37, 1 }, { 51, 1 }, { 58, 1 }, { 58, 1 }, { 237, 1 }, { 140, 1 }, { 124, 1 }, { 5, 1 }, { 99, 1 }, { 105, 1 } };
    std::vector<int> EC_codewords = long_division_GF(generator_polynomial, code_words);

    std::string ec_codewords_string{};
    for (auto& ec : EC_codewords) {
        std::bitset<8> bit = ec;
        ec_codewords_string += bit.to_string();
    }

    data_string += ec_codewords_string;

    // NOTE: there are 7 bits that need's to be pad.
    for (size_t i = 0; i < 7; i++)  data_string += '0';

    int row = 1;
    int col = 1;
    int index = 0;
    int direction = 1;
    int num_of_bits = (int)data_string.size() + 7; // NOTE: 7 is the number of bits letf out(remaining), just pad with with zeros.
    
    while (num_of_bits > 0) {
        if (col > (int)qrcodeversion || col < 1) {
            direction *= -1;
            row += 2;
        }
        clamp(col, 1, 29);

        char& current_pixel = code_map[qrcodeversion-col][qrcodeversion-row];
        if (current_pixel == ' ') {
            // Mask
            if ((((qrcodeversion-row) + (qrcodeversion-col)) % 2) == 0) {
                int bit_flip = !(data_string[index] - '0');
                current_pixel = (char)(bit_flip + '0');
            } else {
                current_pixel = data_string[index];
            }

            // NoMask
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

            // NoMask
            //next_pixel = data_string[index];

            num_of_bits--;
            if (num_of_bits <= 0) {
                break;
            }
            index++;
        }

        if (row == 23) row++; // NOTE: idk mate, it's late.
        col += direction;
    }

    if (output_term)  print_qr_code(code_map);
    if (output_image) save_qr_code(code_map, qrcodeversion, file_name);

    return 0;
}
