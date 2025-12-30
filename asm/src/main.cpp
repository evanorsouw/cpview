
#include <fstream>
#include <sstream>

#include "parser.h"

using namespace assembler;

int main(int argc, char** argv)
{
    auto filename = std::string("c:/data/projects/digitalsim2/asm/boot.asm");
    std::ifstream file(filename);
    if (!file)
        throw std::runtime_error("cannot open file: " + filename);

    std::stringstream buffer;
    buffer << file.rdbuf();

    Parser parser(buffer.str());

    parser.parse();

    return 0;
}