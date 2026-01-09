
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

#include "assembler.h"

using namespace assembler;

int main(int argc, char** argv)
{
    auto ucode_filename = std::string("../../../../../cpu/ucode.json");
    auto assembly_filename = std::string("../../../../../cpu/test.asm");

    std::ifstream ucode_file(ucode_filename);
    if (!ucode_file)
        std::cerr << "cannot open file: " + ucode_filename << "\n";

    std::ifstream assembly_file(assembly_filename);
    if (!assembly_file)
        std::cerr << "cannot open file: " + assembly_filename << "\n";

    std::stringstream assembly;
    assembly << assembly_file.rdbuf();
    std::stringstream ucode;
    ucode << ucode_file.rdbuf();

    Assembler parser(ucode.str());
    parser.assemble(assembly.str());

    return 0;
}